// map_list_loading.cpp -- CMapList: which maps the game has, and which one is played
#include "map_info_views.h"
#include "../core/allocation_kind.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
// The next two show bodies of FString functions. The compiler then knows that they keep no pointer.
#include "../core/fstring_inline.h"
#include "../core/fstring_split_into.h"
#include "../core/file_manager.h"
#include "../core/platform_windows.h"
#include "../magma/interface/file_managers.h"

void appGetWindowsProfileFolder(TCHAR *Path);               // 0x3d2320, name invented
FString GetDefaultMapExtension();                           // 0x1d2090, name invented: ".unr"
FConfigCache *CreateConfigCacheIni();                       // 0x24610, name invented

// CMapList::SetCurrent -- makes the map of this name the current one. What stands behind a point or
// a question mark is no part of the name. The name is invented.
UBOOL CMapList::SetCurrent(const TCHAR *Name)
{
    TCHAR Text[256];
    const TCHAR *End;
    const TCHAR *Map;
    UBOOL bFound = 0;

    Current = 0;
    if ((End = appStrchr(Name, '.')) != 0) {
        appStrncpy(Text, Name, appStrlen(Name) - appStrlen(End) + 1);
        Map = Text;
    } else if ((End = appStrchr(Name, '?')) != 0) {
        appStrncpy(Text, Name, appStrlen(Name) - appStrlen(End) + 1);
        Map = Text;
    } else {
        Map = Name;
    }
    for (INT i = 0; i < Maps.Num(); i++) {
        if (Maps(i)->StartMap == Map) {
            Current = i;
            bFound = 1;
            break;
        }
    }
    return bFound;
}

// CMapList::FindIndex -- where the map of this name stands in the list, or 0. The name is invented.
INT CMapList::FindIndex(const TCHAR *Name) const
{
    TCHAR Text[256];
    const TCHAR *End = appStrchr(Name, '.');
    const TCHAR *Map;

    if (End) {
        appStrncpy(Text, Name, appStrlen(Name) - appStrlen(End) + 1);
        Map = Text;
    } else {
        Map = Name;
    }
    for (INT i = 0; i < Maps.Num(); i++) {
        if (Maps(i)->StartMap == Map) {
            return i;
        }
    }
    return 0;
}

// CMapList::Init -- reads the ini files of all maps and the names of the videos. The name is
// invented.
// BUG: the name of a map goes to Printf as an object. Its first member is the text, so it works.
UBOOL CMapList::Init()
{
    if (!GFileManager) {
        return 0;
    }
    UBOOL bSecond = GUsesSecondFileManager && GSecondFileManager;
    TCHAR Wildcard[256];
    appSprintf(Wildcard, L"..\\%sMaps\\*%s", appDataFolder(), *GetDefaultMapExtension());
    TArray<FString> Files =
        (bSecond ? GSecondFileManager : GFileManager)->FindFiles(Wildcard, 1, 0);

    TCHAR Folder[260] = L"";
    appGetWindowsProfileFolder(Folder);
    FString SettingsFile = FString::Printf(L"%s\\%s", Folder, L"splintercell3.ini");
    FConfigCache *Config = CreateConfigCacheIni();
    if (!Config) {
        return 0;
    }
    Config->GetString(L"General", L"LogosVideo", LogosVideo, *SettingsFile);
    Config->GetString(L"General", L"SplashScreen", SplashScreen, *SettingsFile);
    Config->GetString(L"General", L"SplashVideo", SplashVideo, *SettingsFile);
    Config->GetString(L"General", L"IntroVideo", IntroVideo, *SettingsFile);
    Config->GetString(L"General", L"ESRBVideo", ESRBVideo, *SettingsFile);
    Config->GetString(L"General", L"FinalVideo", FinalVideo, *SettingsFile);
    Config->GetString(L"General", L"CreditsVideo", CreditsVideo, *SettingsFile);

    FString MapFolder(L"..\\Maps");
    INT i = 0;
    if (Files.Num() > 0) {
        for (; i < Files.Num(); i++) {
            FString Name = Files(i).Left(Files(i).Len() - 4);
            FString IniFile = *FString::Printf(L"..\\%sMaps\\%s.ini", appDataFolder(), Name);
            INT Error;
            if (bSecond || GFileManager->FileExists(*IniFile, (INT)&Error)) {
                CMapInfo *Map = new(L"FStartMap") CMapInfo;
                if (Map) {
                    Map->Load(Config, IniFile);
                    Maps.AddItem(Map);
                }
            }
        }
    }
    if (Maps.Num() == 0) {
        CMapInfo *Map = new CMapInfo;
        Map->MapName = L"NoMaps!";
        Map->StartMap = L"NoMaps!";
        Maps.AddItem(Map);
    }
    MapCount = Maps.Num();
    i = 0;
    if (Maps.Num() > 0) {
        for (; i < Maps.Num(); i++) {
            CMapInfo *Map = Maps(i);
            if (Map->bMultiplayer) {
                CoopMaps.AddItem(Map);
            } else {
                SingleMaps.AddItem(Map);
            }
        }
    }
    MapCount = Maps.Num();
    delete Config;
    return 1;
}
