// versus_package_map.cpp -- numbering packages, names and replicated fields for the network
#include "versus_package_map.h"
#include "versus_core_name_table.h"
#include "versus_core_class_flags.h"

const DWORD PKG_ServerSideOnly = 0x00000004;

// UPackageMap::SerializeName: sends a name as its shared number, or one past the last number.
UBOOL UPackageMap::SerializeName(FArchive &Ar, FName &Name)
{
    DWORD Index = Name.GetIndex() < NameIndices.Num() ? NameIndices(Name.GetIndex()) : MaxNameIndex;
    Ar.SerializeInt(Index, MaxNameIndex + 1);
    if (Ar.IsLoading()) {
        Name = NAME_None;
        if (Index < MaxNameIndex && !Ar.ArIsError) {
            for (INT i = 0; i < List.Num(); i++) {
                FPackageInfo &Info = List(i);
                if (Index < (DWORD)Info.NameCount) {
                    Name = Info.Linker->NameMap(Index);
                    break;
                }
                Index -= Info.NameCount;
            }
        }
        return 1;
    }
    return Index != MaxNameIndex;
}

// UPackageMap::GetClassNetCache: the numbered fields of a class, made on first use.
FClassNetCache *UPackageMap::GetClassNetCache(UClass *Class)
{
    FClassNetCache *Result = ClassFieldIndices.FindRef(Class);
    if (!Result && ObjectToIndex(Class) != INDEX_NONE) {
        Result = ClassFieldIndices.Set(Class, new(L"new") FClassNetCache(Class));
        Result->Super = 0;
        Result->FieldsBase = 0;
        if (Class->GetSuperClass()) {
            Result->Super = GetClassNetCache(Class->GetSuperClass());
            Result->FieldsBase = Result->Super->GetMaxIndex();
        }
        TItemArray<FFieldNetCache> &Fields = Result->Fields;
        Fields.Empty(Class->NetFields.Num());
        for (INT i = 0; i < Class->NetFields.Num(); i++) {
            UField *Field = Class->NetFields(i);
            if (ObjectToIndex(Field) != INDEX_NONE) {
                INT ThisIndex = Result->GetMaxIndex();
                new(Fields) FFieldNetCache(Field, ThisIndex);
            }
        }
        Fields.Shrink();
        for (INT j = 0; j < Fields.Num(); j++)
            Result->FieldMap.Set(Fields(j).Field, &Fields(j));
        Result->FieldMap.Shrink();
        for (INT k = 0; k < Fields.Num(); k++) {
            UField *Field = Fields(k).Field;
            if (Field && (Field->GetClass()->ClassFlags & CLASS_IsAUProperty))
                Field->VirtualSlot25();
        }
    }
    return Result;
}

// UPackageMap::AddLinker: adds a package and every loaded package it imports.
INT UPackageMap::AddLinker(ULinkerLoad *Linker)
{
    if (Linker->Summary.PackageFlags & PKG_ServerSideOnly)
        return INDEX_NONE;
    INT Index = List.Num();
    for (INT i = 0; i < List.Num(); i++)
        if (List(i).Parent == Linker->LinkerRoot)
            return i;
    new(List) FPackageInfo(Linker);
    for (INT j = 0; j < Linker->ImportMap.Num(); j++) {
        FObjectImport &Import = Linker->ImportMap(j);
        if (Import.ClassName == NAME_Package && Import.PackageIndex == 0)
            for (INT k = 0; k < UObject::GObjLoaders.Num(); k++)
                if (UObject::GObjLoaders(k)->LinkerRoot->GetFName() == Import.ObjectName)
                    AddLinker(UObject::GObjLoaders(k));
    }
    return Index;
}

// UPackageMap::Compute: numbers every object and name of the listed packages.
void UPackageMap::Compute()
{
    INT i = 0;
    NameIndices.Empty(FName::Names.Num());
    NameIndices.Add(FName::Names.Num());
    for (; i < NameIndices.Num(); i++)
        NameIndices(i) = -1;
    LinkerMap.Empty();
    MaxObjectIndex = 0;
    MaxNameIndex = 0;
    for (i = 0; i < List.Num(); i++) {
        FPackageInfo &Info = List(i);
        Info.ObjectBase = MaxObjectIndex;
        Info.NameBase = MaxNameIndex;
        Info.ObjectCount = Info.Linker->ExportMap.Num();
        Info.NameCount = Info.Linker->NameMap.Num();
        Info.LocalGeneration = Info.Linker->Summary.Generations.Num();
        if (Info.RemoteGeneration == 0)
            Info.RemoteGeneration = Info.LocalGeneration;
        if (Info.RemoteGeneration < Info.LocalGeneration) {
            Info.ObjectCount = Min(Info.ObjectCount,
                Info.Linker->Summary.Generations(Info.RemoteGeneration - 1).ExportCount);
            Info.NameCount = Min(Info.NameCount,
                Info.Linker->Summary.Generations(Info.RemoteGeneration - 1).NameCount);
        }
        MaxObjectIndex += Info.ObjectCount;
        MaxNameIndex += Info.NameCount;
        for (INT j = 0; j < Min(Info.Linker->NameMap.Num(), Info.NameCount); j++)
            if (NameIndices(Info.Linker->NameMap(j).GetIndex()) == -1)
                NameIndices(Info.Linker->NameMap(j).GetIndex()) = Info.NameBase + j;
        LinkerMap.Set(Info.Linker, i);
    }
}

// UPackageMap::SupportsPackage
UBOOL UPackageMap::SupportsPackage(UObject *InOuter)
{
    for (INT i = 0; i < List.Num(); i++)
        if (List(i).Parent == InOuter)
            return 1;
    return 0;
}

// UPackageMap::IndexToObject: loads the object when asked to.
UObject *UPackageMap::IndexToObject(INT Index, UBOOL Load)
{
    if (Index >= 0) {
        for (INT i = 0; i < List.Num(); i++) {
            FPackageInfo &Info = List(i);
            if (Index < Info.ObjectCount) {
                UObject *Result = Info.Linker->ExportMap(Index).Object;
                if (!Result && Load) {
                    BeginLoad();
                    Result = Info.Linker->CreateExport(Index);
                    EndLoad();
                }
                return Result;
            }
            Index -= Info.ObjectCount;
        }
    }
    return 0;
}

// UPackageMap::Serialize
void UPackageMap::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << List << LinkerMap << ClassFieldIndices;
}

// UPackageMap::Destroy
void UPackageMap::Destroy()
{
    UObject::Destroy();
    for (TMap<UObject *, FClassNetCache *>::TIterator It(ClassFieldIndices); It; ++It)
        delete It.Value();
}

// Scaffolding for the link, not part of the unit.
void Driver_PackageMap(void *Memory)
{
    new(Memory) UPackageMap;
}
void Driver_PackageMapAssign(UPackageMap *A, UPackageMap *B)
{
    A->List = B->List;
    A->LinkerMap.Pairs = B->LinkerMap.Pairs;
    A->LinkerMap.HashCount = B->LinkerMap.HashCount;
    A->LinkerMap.Rehash();
}
