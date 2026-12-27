// package.cpp -- finding a package's file on the search paths
//
// The strings the function builds and the settings it reads show what it does. The names of its
// helpers and locals are invented.

#include "../core/array_storage.h"
#include "../core/guid_text.h"
#include "../core/archive.h"
#include "../core/localize_globals.h"
#include "../core/file_manager.h"
#include "../classes/object_globals.h"
#include "../core/containers.h"
#include "../core/array_remove.h"
#include "../core/string_free.h"
#include "../core/string_empty.h"
#include "system_object.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Source, unsigned int Count);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Source) { return wcscpy(Dest, Source); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Source) { return wcscat(Dest, Source); }
inline TCHAR *appStrchr(const TCHAR *Text, INT Find) { return wcschr(Text, (TCHAR)Find); }
inline TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

// appStrncpy: the last character of the buffer is always the terminating zero.
inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Source, INT MaxLen)
{
    wcsncpy(Dest, Source, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}

template<class T> inline TArray<T>::~TArray() { Remove(0, ArrayNum); }

inline UBOOL FileExists(const TCHAR *Filename)
{
    return GFileManager->FileSize(Filename) >= 0;
}

// guess: opens a cached package without replacing it and closes it again, which renews its date.
inline void TouchFile(const TCHAR *Filename)
{
    FArchive *Writer = GFileManager->CreateFileWriter(Filename, 0x10, GNull, 0);
    delete Writer;
}

// appFindPackageFile
// Writes the path of package In to Out and returns whether there is such a file. In may end in the
// name of another platform's folder, "[XBOX]". Guid names a copy in the package cache.
UBOOL appFindPackageFile(const TCHAR *In, const FGuid *Guid, TCHAR *Out)
{
    TCHAR Name[200];
    appStrncpy(Name, In, 200);
    if (appStrlen(Name) > appStrlen(L".dll")
        && appStricmp(Name + appStrlen(Name) - appStrlen(L".dll"), L".dll") == 0)
        return 0;

    TCHAR PlatformName[10];
    switch (GSys->Platform) {
    case 1:
        appStrcpy(PlatformName, L"PSX2");
        break;
    case 2:
        appStrcpy(PlatformName, L"XBOX");
        break;
    case 3:
        appStrcpy(PlatformName, L"XBOX");
        break;
    default:
        appStrcpy(PlatformName, L"");
        break;
    }

    TCHAR Folder[12];
    appStrcpy(Folder, L"");
    TCHAR *Bracket = appStrchr(Name, '[');
    if (Bracket) {
        appStrncpy(Folder, Bracket + 1, appStrlen(Bracket) - 1);
        *Bracket = 0;
    }
    UBOOL bOtherPlatform = appStrlen(Folder) > 0 && appStrcmp(Folder, PlatformName) != 0;
    INT bInternational = appStricmp(LocalizeDefaultLanguage, L"int") != 0;

    appStrcpy(Out, Name);
    if (GFileManager->FileSize(Out) >= 0)
        return 1;

    TCHAR Path[256];
    TCHAR GuidText[40];
    INT NumCaches;      // 1 when the cache is searched after the listed paths
    INT j;
    // First the names as they are and with the extensions of the paths, translated or not.
    for (j = 0; j < (UserPath[0] != 0) + 1; j++) {
        NumCaches = Guid != 0;
        for (INT i = j; i < GSys->Paths.Num() + NumCaches; i++) {
            for (INT k = 0; k < bInternational + 1; k++) {
                Path[0] = 0;
                if (j) {
                    appStrcat(Path, UserPath);
                    appStrcat(Path, L"System");
                    appStrcat(Path, L"\\");
                }
                const TCHAR *Ext;
                if (i < GSys->Paths.Num()) {
                    appStrcat(Path, *GSys->Paths(i));
                    TCHAR *Star = appStrstr(Path, L"*");
                    if (Star)
                        *Star++ = 0;
                    Ext = Star;
                    if (bOtherPlatform) {
                        TCHAR *Found = appStrstr(Path, PlatformName);
                        if (Found) {
                            appStrncpy(Out, Path, Found - Path + 1);
                            appStrcat(Out, Folder);
                            appStrcat(Out, Found + appStrlen(PlatformName));
                        } else {
                            appStrncpy(Out, Path, appStrlen(Path));
                            appStrcat(Out, Folder);
                            appStrcat(Out, L"\\");
                        }
                    } else
                        appStrcpy(Out, Path);
                    appStrcpy(Path, Out);
                    appStrcat(Out, Name);
                } else {
                    appStrcat(Path, *GSys->CachePath);
                    appStrcat(Path, L"\\");
                    Ext = *GSys->CacheExt;
                    appStrcpy(Out, Path);
                    appStrcat(Out, Guid->String(GuidText));
                }
                UBOOL bFound = FileExists(Out);
                if (!bFound && Ext) {
                    appStrcat(Out, L".");
                    if (bInternational - k) {
                        appStrcat(Out, LocalizeDefaultLanguage);
                        appStrcat(Out, L"_");
                    }
                    appStrcat(Out, Ext + 1);
                    bFound = FileExists(Out);
                }
                if (bFound) {
                    if (i == GSys->Paths.Num())
                        TouchFile(Out);
                    return 1;
                }
            }
        }
    }

    // Then the files that are really there, whatever the case of their names.
    for (j = 0; j < (UserPath[0] != 0) + 1; j++) {
        NumCaches = Guid != 0;
        for (INT i = 0; i < GSys->Paths.Num() + NumCaches; i++) {
            Path[0] = 0;
            if (j) {
                appStrcat(Path, UserPath);
                appStrcat(Path, L"System");
                appStrcat(Path, L"\\");
            }
            const TCHAR *Ext;
            if (i < GSys->Paths.Num()) {
                appStrcat(Path, *GSys->Paths(i));
                TCHAR *Star = appStrstr(Path, L"*");
                if (Star)
                    *Star++ = 0;
                Ext = Star;
                if (bOtherPlatform) {
                    TCHAR *Found = appStrstr(Path, PlatformName);
                    if (Found) {
                        appStrncpy(Out, Path, Found - Path + 1);
                        appStrcat(Out, Folder);
                        appStrcat(Out, Found + appStrlen(PlatformName));
                    } else {
                        appStrncpy(Out, Path, appStrlen(Path));
                        appStrcat(Out, Folder);
                        appStrcat(Out, L"\\");
                    }
                } else
                    appStrcpy(Out, Path);
                appStrcpy(Path, Out);
                appStrcat(Out, Name);
            } else {
                appStrcat(Path, *GSys->CachePath);
                appStrcat(Path, L"\\");
                Ext = *GSys->CacheExt;
                appStrcpy(Out, Path);
                appStrcat(Out, Guid->String(GuidText));
            }

            TCHAR Pattern[256];
            Pattern[0] = 0;
            TArray<FString> Files;
            appStrcpy(Pattern, Path);
            appStrcat(Pattern, L"*");
            if (Ext)
                appStrcat(Pattern, Ext);
            Files = GFileManager->FindFiles(Pattern, 1, 0);
            UBOOL bFound = 0;
            TCHAR FullName[256];
            FullName[0] = 0;
            if (Ext) {
                appStrcpy(FullName, Name);
                appStrcat(FullName, Ext);
            }
            for (INT k = 0; Files.IsValidIndex(k); k++) {
                if (appStricmp(*Files(k), Name) == 0 || appStricmp(*Files(k), FullName) == 0) {
                    appStrcpy(Out, Path);
                    appStrcat(Out, *Files(k));
                    bFound = FileExists(Out);
                }
            }
            if (bFound) {
                if (i == GSys->Paths.Num())
                    TouchFile(Out);
                return 1;
            }
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_FindPackageFile(const TCHAR *In, const FGuid *Guid, TCHAR *Out)
{
    if (appFindPackageFile(In, 0, Out))
        return 1;
    return appFindPackageFile(Out, Guid, Out + 1);
}

// The linker gave the assignment its convention: the target in eax and the source in edi. noinline
// stands for the callers this link does not have. Frozen: the unit of
// object/package.cpp depends on this file.

// The link reads the functions below as context. Other sources record them.

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.Data) + Index * Size;
}

void __cdecl appMemcpy(void *Dest, const void *Source, INT Count);

// FString::FString(const FString &)
__declspec(noinline) FString::FString(const FString &Other)
{
    ArrayMax = ArrayNum = Other.ArrayNum;
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"Farray::protectedcstor");
    if (ArrayNum)
        appMemcpy(Data, Other.Data, ArrayNum * sizeof(TCHAR));
}

// TArray<FString>::Empty
template <> __declspec(noinline) void TArray<FString>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        static_cast<FString *>(Data)[i].~FString();
    FArray::Empty(sizeof(FString), Slack);
}

// TArray<FString>::operator=
template <> __declspec(noinline)
TArray<FString> &TArray<FString>::operator=(const TArray<FString> &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) FString(Other(i));
    }
    return *this;
}
