// versus_linker_archives.cpp -- the archive halves of the package linkers
#include "versus_linker_tables.h"

const DWORD RF_NeedLoadData = 0x00000200;
const DWORD RF_Unk800 = 0x00000800;
const DWORD RF_Unk8000 = 0x00008000;
const INT VER_NameNumber = 0xa2;

// ULinkerLoad::operator<<: a name is stored as its index in the package's name table.
FArchive &ULinkerLoad::operator<<(FName &Name)
{
    INT NameIndex;
    *Loader << CompactIndex(NameIndex);
    FName Temporary = NameMap(NameIndex);
    appMemcpy(&Name, &Temporary, sizeof(FName));
    if (ArVer >= VER_NameNumber)
        *Loader << CompactIndex(NameIndex);
    return *this;
}

// ULinkerLoad::Preload: reads an object's data when it is still missing.
void ULinkerLoad::Preload(UObject *Object)
{
    if (Object->GetLinker() == this) {
        if (Object->GetFlags() & RF_NeedLoadData) {
            if (GIsLoadingGameMap && Object->GetClass() != UClass::StaticClass())
                Object->SetFlags(RF_Unk800);
            UStruct *Struct = Cast<UStruct>(Object);
            if (Struct && Struct->SuperField)
                Preload(Struct->SuperField);
            FObjectExport &Export = ExportMap(Object->LinkerIndex);
            INT SavedPos = Loader->Tell();
            Loader->Seek(Export.SerialOffset);
            Loader->Precache(Export.SerialSize);
            Object->ClearFlags(RF_NeedLoadData);
            Object->SetFlags(RF_Unk8000);
            Object->Serialize(*this);
            Object->ClearFlags(RF_Unk8000);
            Tell();
            Loader->Seek(SavedPos);
        }
    } else if (Object->GetLinker())
        Object->GetLinker()->Preload(Object);
}

// ULinkerLoad::DetachLazyLoader
void ULinkerLoad::DetachLazyLoader(FLazyLoader *LazyLoader)
{
    LazyLoaders.RemoveItem(LazyLoader);
    LazyLoader->SavedAr = 0;
    LazyLoader->SavedPos = 0;
}

// UObject::SetLinker, as retail inlines it into ULinkerLoad::Destroy
inline void UObject::SetLinker(ULinkerLoad *InLinker, INT InLinkerIndex)
{
    if (Linker)
        Linker->ExportMap(LinkerIndex).Object = 0;
    Linker = InLinker;
    LinkerIndex = InLinkerIndex;
}

// ULinkerLoad::Destroy: every object that came from the package forgets its linker.
void ULinkerLoad::Destroy()
{
    DetachAllLazyLoaders(0);
    for (INT i = 0; i < ExportMap.Num(); i++)
        if (ExportMap(i).Object)
            ExportMap(i).Object->SetLinker(0, INDEX_NONE);
    for (INT j = 0; j < GObjLoaders.Num(); j++)
        if (GObjLoaders(j) == this)
            GObjLoaders.Remove(j--);
    if (Loader)
        delete Loader;
    Loader = 0;
    ULinker::Destroy();
}

// ULinkerSave::operator<<
FArchive &ULinkerSave::operator<<(FName &Name)
{
    INT Save = MapName(&Name);
    *this << CompactIndex(Save);
    if (ArVer >= VER_NameNumber) {
        Save = Name.GetIndex();
        *this << CompactIndex(Save);
    }
    return *this;
}

// ULinkerSave::Destroy
void ULinkerSave::Destroy()
{
    if (Saver)
        delete Saver;
    Saver = 0;
    ULinker::Destroy();
}

// ULinkerSave::MapObject
INT ULinkerSave::MapObject(UObject *Object)
{
    return Object ? ObjectIndices(Object->GetIndex()) : 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LinkerArchives(ULinkerLoad *Load, ULinkerSave *Save)
{
    Escape(new((void *)Load) ULinkerLoad(0, 0, 0));
    Escape(new((void *)Save) ULinkerSave(0, 0, 0));
}
