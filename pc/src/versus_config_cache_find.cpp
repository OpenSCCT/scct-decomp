// versus_config_cache_find.cpp -- finding a configuration file in the cache, or loading it
#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
}
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Src) { return wcscat(Dest, Src); }
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }

// Literals that retail keeps in writable data, one copy for each use.
extern const TCHAR IniExtensionText[];      // ".ini"
extern const TCHAR UserIniText[];           // "User.ini"
extern const TCHAR SystemIniText[];         // "System.ini"
extern const TCHAR PS2FolderText[];         // "PSX2\\"
extern const TCHAR XboxFolderText[];        // "XBOX\\"
extern const TCHAR PCFolderText[];          // "_PC_\\"

class FFileManager {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual void VirtualSlot2() = 0;
    virtual void VirtualSlot3() = 0;
    virtual INT FileSize(const TCHAR *Filename) = 0;
};
extern FFileManager *GFileManager;

// The engine's settings object. Platform picks the folder of the platform's own files.
class USystem {
public:
    INT unk_0[26];
    INT Platform;
};
extern USystem *GSys;
enum { PLATFORM_PS2 = 1, PLATFORM_Xbox = 2, PLATFORM_PC = 3 };

class FString {
public:
    FString(const TCHAR *In);
    ~FString();
    INT Num() const { return ArrayNum; }
    const TCHAR *operator*() const { return Num() ? Data : L""; }

    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// The map of a file's sections, and the map of all files; their members are units of their own.
class FConfigSectionMap {
public:
    FConfigSectionMap();
    ~FConfigSectionMap();

    void *Pairs;
    INT PairsNum;
    INT PairsMax;
    INT *Hash;
    INT HashCount;
};

class FConfigFile : public FConfigSectionMap {
public:
    FConfigFile() : Dirty(0), NoSave(0), Quotes(0) {}
    void Read(const TCHAR *Filename);

    UBOOL Dirty;
    UBOOL NoSave;
    UBOOL Quotes;
};

class TMapFConfigFile {
public:
    FConfigFile *Find(const FString &Key);
    FConfigFile &Set(const TCHAR *Key, const FConfigFile &Value);

    void *Pairs;
    INT PairsNum;
    INT PairsMax;
    INT *Hash;
    INT HashCount;
};

class FConfigCache {
public:
    virtual void VirtualSlot0() = 0;
};

class FConfigCacheIni : public FConfigCache, public TMapFConfigFile {
public:
    FConfigFile *Find(const TCHAR *InFilename, UBOOL CreateIfNotFound);

    FString SystemIni;
    FString UserIni;
};

// FConfigCacheIni::Find: finishes the name, prefers the platform's copy of the file and reads
// the file when the cache does not hold it yet.
FConfigFile *FConfigCacheIni::Find(const TCHAR *InFilename, UBOOL CreateIfNotFound)
{
    TCHAR Filename[256];
    appStrcpy(Filename, InFilename ? InFilename : *SystemIni);
    INT Length = appStrlen(Filename);
    if (Length < 5 || (Filename[Length - 4] != '.' && Filename[Length - 5] != '.'))
        appStrcat(Filename, IniExtensionText);

    if (appStricmp(Filename, UserIniText) == 0)
        appStrcpy(Filename, *UserIni);
    else if (appStricmp(Filename, SystemIniText) == 0)
        appStrcpy(Filename, *SystemIni);

    if (GSys) {
        TCHAR PlatformFilename[256];
        switch (GSys->Platform) {
        case PLATFORM_PS2:
            appStrcpy(PlatformFilename, PS2FolderText);
            break;
        case PLATFORM_Xbox:
            appStrcpy(PlatformFilename, XboxFolderText);
            break;
        case PLATFORM_PC:
            appStrcpy(PlatformFilename, PCFolderText);
            break;
        default:
            appStrcpy(PlatformFilename, L"");
            break;
        }
        appStrcat(PlatformFilename, Filename);
        if (GFileManager->FileSize(PlatformFilename) >= 0)
            appStrcpy(Filename, PlatformFilename);
    }

    FConfigFile *Result = TMapFConfigFile::Find(Filename);
    if (!Result && (CreateIfNotFound || GFileManager->FileSize(Filename) >= 0)) {
        Result = &Set(Filename, FConfigFile());
        Result->Read(Filename);
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
FConfigCacheIni *GetCache();
const TCHAR *GetName();
FConfigFile *Driver_10540() { return GetCache()->Find(GetName(), 1); }
