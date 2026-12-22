// versus_object_static_load.cpp -- loading an object by its path text

#include "versus_object_loading.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
extern TCHAR PathSeparator[];           // "."
extern TCHAR PathNone[];                // "None"

// appStrcat
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }

// UObject::GetPathName
inline const TCHAR *UObject::GetPathName(UObject *StopOuter, TCHAR *Buffer) const
{
    TCHAR *Result = Buffer ? Buffer : PathResult;
    if (this != StopOuter) {
        *Result = 0;
        if (Outer != StopOuter) {
            Outer->GetPathName(StopOuter, Result);
            appStrcat(Result, PathSeparator);
        }
        appStrcat(Result, GetName());
    } else
        appSprintf(Result, PathNone);
    return Result;
}

// UObject::StaticLoadObject
UObject *UObject::StaticLoadObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName,
                                   const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox)
{
    UObject *Result = 0;
    TCHAR ObjectName[256];
    ++GObjBeginLoadCount;
    try {
        ULinkerLoad *Linker = 0;
        ResolveName(InOuter, InName, ObjectName, 1, 1);

        UObject *TopOuter = InOuter;
        while (TopOuter && TopOuter->GetOuter())
            TopOuter = TopOuter->GetOuter();

        if (!(LoadFlags & LOAD_NoFile))
            Linker = GetPackageLinker(TopOuter, Filename,
                                      LoadFlags | LOAD_Throw | LOAD_AllowMissing, Sandbox, 0, 0, 0);
        if (Linker) {
            FName Name(ObjectName, FNAME_Add);
            INT Index = Linker->FindExportIndex(ObjectClass->GetFName(),
                                                ObjectClass->GetOuter()->GetFName(), Name, -1);
            if (Index != -1) {
                if (LoadFlags & LOAD_Verify)
                    Result = (UObject *)-1;
                else
                    Result = Linker->CreateExport(Index);
            } else
                Result = 0;
        }
        if (!Result) {
            Result = StaticFindObject(ObjectClass, InOuter, ObjectName, 0);
            if (!Result)
                appThrowf(L"Failed to find object '%s %s.%s'", ObjectClass->GetName(),
                          InOuter ? InOuter->GetPathName(0, 0) : L"None", ObjectName);
        }
        EndLoad();
    } catch (const TCHAR *Error) {
        EndLoad();
        SafeLoadError(LoadFlags, Error, L"Failed to load '%s %s.%s': %s", ObjectClass->GetName(),
                      InOuter ? InOuter->GetPathName(0, 0) : L"None", InName, Error);
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_StaticLoadObject(UClass *C, UObject *O, const TCHAR *A, const TCHAR *F, UPackageMap *S)
{
    Escape(UObject::StaticLoadObject(C, O, A, F, 0, S));
    Escape(UObject::StaticLoadObject(UClass::StaticClass(), 0, A, 0, 2, 0));
}
