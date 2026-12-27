// object_package_linker.cpp -- finding or creating the linker of a package

#include "object_loading.h"
#include "system_object.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
extern "C" __declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);

enum { PKG_NoLinker = 0x00010000 };     // guess: a package that is never loaded from a file

UBOOL appFindPackageFile(const TCHAR *Name, const FGuid *Guid, TCHAR *Filename);
const TCHAR *GetLocalizedPackageName(FName Package);

inline ULinkerLoad *GetLoader(INT Index) { return UObject::GObjLoaders(Index); }

// The engine's names for the C runtime's string functions, inline in retail.
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT Count)
{
    return wcsncpy(Dest, Src, Count);
}
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }
inline TCHAR *appStrupr(TCHAR *Text) { return _wcsupr(Text); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

// UObject::GetPackageLinker
ULinkerLoad *UObject::GetPackageLinker(UObject *InOuter, const TCHAR *InFilename, DWORD LoadFlags,
                                       UPackageMap *Sandbox, FGuid *CompatibleGuid,
                                       UBOOL *VersionMismatch, const TCHAR *Referencer)
{
    if (VersionMismatch)
        *VersionMismatch = 0;
    if (InOuter && (((UPackage *)InOuter)->PackageFlags & PKG_NoLinker))
        return 0;

    // See whether the package has a linker already.
    ULinkerLoad *Result = 0;
    if (InOuter)
        for (INT i = 0; i < GObjLoaders.Num() && !Result; i++)
            if (GetLoader(i)->LinkerRoot == InOuter)
                Result = GetLoader(i);

    try {
        TCHAR NewFilename[256] = L"";
        if (Result) {
            appStrcpy(NewFilename, L"");
        } else if (!InFilename) {
            // Find the package's file from its name.
            if (!InOuter)
                appThrowf(L"Can't resolve package name");
            const TCHAR *PackageName = GetLocalizedPackageName(InOuter->GetFName());
            if (!appFindPackageFile(PackageName, CompatibleGuid, NewFilename)) {
                if (LoadFlags & LOAD_AllowMissing)
                    return 0;
                appThrowf(L"Can't find file for package '%s'",
                          GetLocalizedPackageName(InOuter->GetFName()));
            }
        } else {
            if (!appFindPackageFile(InFilename, CompatibleGuid, NewFilename))
                appThrowf(L"Can't find file '%s'", InFilename);

            // Name the package after the file, without its folder and extension.
            TCHAR Temp[256];
            TCHAR *Name = Temp;
            appStrncpy(Temp, InFilename, 256);
            Temp[255] = 0;
            for (;;) {
                if (appStrstr(Name, L"\\"))
                    Name = appStrstr(Name, L"\\") + appStrlen(L"\\");
                else if (appStrstr(Name, L"/"))
                    Name = appStrstr(Name, L"/") + 1;
                else if (appStrstr(Name, L":"))
                    Name = appStrstr(Name, L":") + 1;
                else
                    break;
            }
            if (appStrstr(Name, L"."))
                *appStrstr(Name, L".") = 0;

            // A console's packages get a suffix of their own.
            TCHAR Upper[256];
            TCHAR Suffix[10];
            appStrcpy(Upper, Temp);
            appStrupr(Upper);
            if (GSys->Platform != 1
                && (appStrstr(Upper, L"PSX2\\") || appStrstr(Upper, L"PSX2/")))
                appStrcpy(Suffix, L"[PSX2]");
            else if (GSys->Platform != 3 && GSys->Platform != 2
                     && (appStrstr(Upper, L"XBOX\\") || appStrstr(Upper, L"XBOX/")))
                appStrcpy(Suffix, L"[XBOX]");
            else
                appStrcpy(Suffix, L"");
            if (appStrlen(Suffix) > 0 && !appStrstr(Name, Suffix))
                appStrcat(Name, Suffix);
            if (appStricmp(Name, L"lobby") != 0 && appStricmp(Name, L"entry") != 0)
                appAtoi(Name + 3);        // the result is not used

            UObject *FilenamePackage = CreatePackage(0, Name);
            if (!InOuter) {
                if (!FilenamePackage)
                    appThrowf(L"Can't convert filename '%s' to package name", InFilename);
                InOuter = FilenamePackage;
                for (INT i = 0; i < GObjLoaders.Num() && !Result; i++)
                    if (GetLoader(i)->LinkerRoot == InOuter)
                        Result = GetLoader(i);
            } else if (InOuter != FilenamePackage)
                ResetLoaders(InOuter, 0, 1);
        }

        if (Sandbox && !Sandbox->SupportsPackage(InOuter))
            appThrowf(L"Package '%s' is not accessible in this sandbox", InOuter->GetName());
        if (!Result)
            Result = new(UObject::GObjTransientPkg) ULinkerLoad(InOuter, NewFilename, LoadFlags);

        if (CompatibleGuid && Result->Guid != *CompatibleGuid) {
            if (VersionMismatch)
                *VersionMismatch = 1;
            appThrowf(L"Package '%s' version mismatch", InOuter->GetName());
        }
    } catch (const TCHAR *Error) {
        SafeLoadError(LoadFlags, Error, L"Failed to load '%s': %s referenced in %s",
                      InFilename ? InFilename : InOuter ? InOuter->GetName() : L"NULL", Error,
                      Referencer ? Referencer : L"(unknown)");
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_GetPackageLinker(UObject *Outer, const TCHAR *Filename, UPackageMap *Sandbox,
                             FGuid *Guid, UBOOL *Mismatch)
{
    Escape(UObject::GetPackageLinker(Outer, Filename, 0, Sandbox, Guid, Mismatch, Filename));
    Escape(&UObject::GetPackageLinker);
}

// Never a unit of its own: it gives the caller the constructor's link-time convention, the file
// name in ecx and everything else on the stack.

// The link reads the functions below as context. Other sources record them.

void __stdcall LinkerBaseConstruct(ULinkerLoad *Linker, UObject *InOuter, const TCHAR *Name);
void LinkerLoadTables(ULinkerLoad *Linker, INT Index, INT Count);

// ULinkerLoad::ULinkerLoad
// FAKEMATCH: the original is the constructor at 0x583f0, recorded from
// object/linker_load_constructor.cpp. This stand-in only uses the arguments in the same order.
ULinkerLoad::ULinkerLoad(UObject *InOuter, const TCHAR *InFilename, DWORD InLoadFlags)
{
    LinkerBaseConstruct(this, InOuter, InFilename);
    INT *Table = (INT *)unk_90;
    Table[0] = InLoadFlags;
    for (INT i = 0; i < 16; i++)
        for (INT j = 0; j < 4; j++)
            LinkerLoadTables(this, Table[i] + j, InFilename[i]);
}
