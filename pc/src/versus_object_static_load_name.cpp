// versus_object_static_load_name.cpp -- loading an object by its package, group and object names

#include "versus_object_loading.h"
#include "versus_object_path_inline.h"

// UObject::ResolveName, by registered names
inline UBOOL UObject::ResolveName(UObject *&InPackage, FName PackageName, FName GroupName, UBOOL Create,
                           UBOOL Throw)
{
    if (PackageName != NAME_None) {
        if (Create) {
            InPackage = CreatePackage(InPackage, NAME_None, NAME_None, PackageName);
            if (GroupName != NAME_None)
                InPackage = CreatePackage(InPackage, NAME_None, NAME_None, GroupName);
        } else {
            UObject *Found = FindObject<UPackage>(InPackage, NAME_None, NAME_None, PackageName);
            if (!Found) {
                Found = FindObject<UObject>(InPackage, NAME_None, NAME_None, PackageName);
                if (!Found)
                    return 0;
            }
            InPackage = Found;
            if (GroupName != NAME_None) {
                Found = FindObject<UPackage>(Found, NAME_None, NAME_None, GroupName);
                if (!Found) {
                    Found = FindObject<UObject>(InPackage, NAME_None, NAME_None, GroupName);
                    if (!Found)
                        return 0;
                }
            }
            InPackage = Found;
        }
    }
    return 1;
}

// UObject::StaticLoadObject
UObject *UObject::StaticLoadObject(UClass *ObjectClass, UObject *InOuter, FName PackageName,
                                   FName GroupName, FName ObjectName, const TCHAR *Filename,
                                   DWORD LoadFlags, UPackageMap *Sandbox)
{
    UObject *Result = 0;
    ++GObjBeginLoadCount;
    try {
        ULinkerLoad *Linker = 0;
        ResolveName(InOuter, PackageName, GroupName, 1, 1);

        UObject *TopOuter = InOuter;
        while (TopOuter && TopOuter->GetOuter())
            TopOuter = TopOuter->GetOuter();

        if (!(LoadFlags & LOAD_NoFile))
            Linker = GetPackageLinker(TopOuter, Filename,
                                      LoadFlags | LOAD_Throw | LOAD_AllowMissing, Sandbox, 0, 0, 0);
        if (Linker) {
            INT Index = Linker->FindExportIndex(ObjectClass->GetFName(),
                                                ObjectClass->GetOuter()->GetFName(), ObjectName, -1);
            if (Index != -1) {
                if (LoadFlags & LOAD_Verify)
                    Result = (UObject *)-1;
                else
                    Result = Linker->CreateExport(Index);
            } else
                Result = 0;
        }
        if (!Result) {
            Result = StaticFindObject(ObjectClass, InOuter, NAME_None, NAME_None, ObjectName, 0);
            if (!Result)
                appThrowf(L"Failed to find object '%s %s.%s.%s')", ObjectClass->GetName(),
                          InOuter ? InOuter->GetPathName(0, 0) : L"None", *PackageName, *ObjectName);
        }
        EndLoad();
    } catch (const TCHAR *Error) {
        EndLoad();
        SafeLoadError(LoadFlags, Error, L"Failed to load '%s %s.%s': %s", ObjectClass->GetName(),
                      InOuter ? InOuter->GetPathName(0, 0) : L"None", *ObjectName, Error);
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_StaticLoadObject(UClass *C, UObject *O, FName A, FName B, FName N, const TCHAR *F,
                             UPackageMap *S)
{
    Escape(UObject::StaticLoadObject(C, O, A, B, N, F, 0, S));
    Escape(UObject::StaticLoadObject(UClass::StaticClass(), 0, A, B, N, 0, 2, 0));
}
