// versus_package_file_search.cpp -- finding a package's file on the search paths
//
// The strings the function builds and the settings it reads show what it does. The names of its
// helpers and locals are invented.
#include "versus_array_storage.h"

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

extern const TCHAR EmptyText[];         // L"", the text of a string without characters
extern const TCHAR NoPlatformName[];    // L"", a separate copy
extern const TCHAR NoFolder[];          // L"", a separate copy

template <class T> class TArray : public FArray {
public:
    TArray() {}
    // FAKEMATCH: the original is a plain inline destructor. Retail expands it at all three places
    // that need it here; without the keyword this build calls it.
    __forceinline ~TArray() { Remove(0, ArrayNum); }
    TArray &operator=(const TArray &Other);
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT Num() const { return ArrayNum; }
    UBOOL IsValidIndex(INT Index) const { return Index >= 0 && Index < ArrayNum; }
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

class FString : public TArray<TCHAR> {
public:
    ~FString()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    const TCHAR *operator*() const
    {
        return Num() ? static_cast<const TCHAR *>(Data) : EmptyText;
    }
};

extern const TCHAR GuidFormat[];    // L"%08X%08X%08X%08X"

struct FGuid {
    TCHAR *String(TCHAR *Buffer) const
    {
        appSprintf(Buffer, GuidFormat, A, B, C, D);
        return Buffer;
    }

    DWORD A, B, C, D;
};

class FOutputDevice;
extern FOutputDevice *GNull;

class FArchive {
public:
    virtual ~FArchive() = 0;
};

class FFileManager {
public:
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error,
        DWORD unk_4) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error,
        DWORD unk_4) = 0;
    virtual INT FileSize(const TCHAR *Filename) = 0;
    virtual void Virtual5() = 0;
    virtual void Virtual6() = 0;
    virtual void Virtual7() = 0;
    virtual void Virtual8() = 0;
    virtual void Virtual9() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual TArray<FString> FindFiles(const TCHAR *Pattern, UBOOL bFiles, UBOOL bDirectories) = 0;
};
extern FFileManager *GFileManager;

// The part of the engine's settings that says where packages live.
struct FPlatformInfo_46cc {
    INT unk_0[16];
    FString CachePath;
    FString CacheExt;
    INT unk_58;
    TArray<FString> Paths;
    INT Platform;           // guess: which console's packages are wanted
};
extern FPlatformInfo_46cc *GPlatformInfo;

extern TCHAR UserPath[];                // the user's own folder, or empty
extern TCHAR LocalizeDefaultLanguage[];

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
    switch (GPlatformInfo->Platform) {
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
        appStrcpy(PlatformName, NoPlatformName);
        break;
    }

    TCHAR Folder[12];
    appStrcpy(Folder, NoFolder);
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
        for (INT i = j; i < GPlatformInfo->Paths.Num() + NumCaches; i++) {
            for (INT k = 0; k < bInternational + 1; k++) {
                Path[0] = 0;
                if (j) {
                    appStrcat(Path, UserPath);
                    appStrcat(Path, L"System");
                    appStrcat(Path, L"\\");
                }
                const TCHAR *Ext;
                if (i < GPlatformInfo->Paths.Num()) {
                    appStrcat(Path, *GPlatformInfo->Paths(i));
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
                    appStrcat(Path, *GPlatformInfo->CachePath);
                    appStrcat(Path, L"\\");
                    Ext = *GPlatformInfo->CacheExt;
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
                    if (i == GPlatformInfo->Paths.Num())
                        TouchFile(Out);
                    return 1;
                }
            }
        }
    }

    // Then the files that are really there, whatever the case of their names.
    for (j = 0; j < (UserPath[0] != 0) + 1; j++) {
        NumCaches = Guid != 0;
        for (INT i = 0; i < GPlatformInfo->Paths.Num() + NumCaches; i++) {
            Path[0] = 0;
            if (j) {
                appStrcat(Path, UserPath);
                appStrcat(Path, L"System");
                appStrcat(Path, L"\\");
            }
            const TCHAR *Ext;
            if (i < GPlatformInfo->Paths.Num()) {
                appStrcat(Path, *GPlatformInfo->Paths(i));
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
                appStrcat(Path, *GPlatformInfo->CachePath);
                appStrcat(Path, L"\\");
                Ext = *GPlatformInfo->CacheExt;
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
                if (i == GPlatformInfo->Paths.Num())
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
