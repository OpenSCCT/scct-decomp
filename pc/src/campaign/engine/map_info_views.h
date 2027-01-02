// map_info_views.h -- what the ini file of a map says about it, and the files of the map
//
// VIEW: part of CMapInfo and CMapList, to be joined with menus/map_list.h. The strings of Load name
// the members. The names of the classes and functions are invented.
#ifndef CAMPAIGN_ENGINE_MAP_INFO_VIEWS_H
#define CAMPAIGN_ENGINE_MAP_INFO_VIEWS_H

#include "../core/config_cache.h"
#include "../core/containers.h"

// The flags of a map, by the words in "Flag" of its ini file.
enum EMapFlags {
    MAPF_Menu = 0x01,
    MAPF_Training = 0x02,
    MAPF_FirstMap = 0x04,
    MAPF_LastMap = 0x08,
    MAPF_NoBriefing = 0x10,
    MAPF_HasTraining = 0x20,
    MAPF_TravelItemsToNextMap = 0x40
};

// A map of the game or one that was added later.
class CMapInfo {
public:
    CMapInfo();
    virtual ~CMapInfo() {}
    virtual UBOOL Load(FConfigCache *Config, const FString &IniFile);

    FString GetFolder() const;
    FString GetLinearFolder() const;
    FString GetLinearFile(UBOOL bFullPath) const;
    FString GetCommonLinearFile(UBOOL bFullPath) const;
    FString GetMapFile(UBOOL bFullPath) const;
    FString GetScreenPath() const;
    FString GetVideoPath() const;
    FString GetLocalizationName();
    FString GetLoadingScreen(UBOOL bFullPath) const;
    FString GetVideo(UBOOL bFullPath, const TCHAR *Suffix) const;
    FString GetLoadingVideo(UBOOL bFullPath) const;
    FString GetPrebriefingVideo(UBOOL bFullPath) const;
    FString GetIntroVideo(UBOOL bFullPath) const;
    FString GetOutroVideo(UBOOL bFullPath) const;
    FString GetIniFile() const;
    void GetCacheFiles(FString &Textures, FString &StaticMeshes, UBOOL bFullPath) const;

    FString MapName;                                // 0x04
    FString StartMap;                               // 0x10
    FString SamMesh;                                // 0x1c
    INT PushBufferByteSize;                         // 0x28
    INT NumDynamicVertexBuffers;                    // 0x2c
    UBOOL bMasterMap;                               // 0x30
    INT Identity;                                   // 0x34
    UBOOL bMultiplayer;                             // 0x38
    UBOOL bAdded;                                   // 0x3c, in a folder of its own
    FString Folder;                                 // 0x40
    FString LocalizationFile;                       // 0x4c
    FString MapIcon;                                // 0x58
    FString MapImage;                               // 0x64
    UBOOL bUseCustomEquipment;                      // 0x70
    UBOOL bUseCustomPerso;                          // 0x74
    INT unk_78;
    BYTE Flags;                                     // 0x7c
};

// The maps and the videos of the game.
class CMapList {
public:
    virtual UBOOL Init();
    UBOOL SetCurrent(const TCHAR *Name);
    INT FindIndex(const TCHAR *Name) const;

    FString LogosVideo;                             // 0x04
    FString SplashScreen;                           // 0x10
    FString SplashVideo;                            // 0x1c
    FString IntroVideo;                             // 0x28
    FString ESRBVideo;                              // 0x34
    FString FinalVideo;                             // 0x40
    FString CreditsVideo;                           // 0x4c
    BYTE unk_58[0x70 - 0x58];
    TArray<CMapInfo *> Maps;                        // 0x70
    TArray<CMapInfo *> SingleMaps;                  // 0x7c
    TArray<CMapInfo *> CoopMaps;                    // 0x88
    INT Current;                                    // 0x94, an index into Maps
    INT MapCount;                                   // 0x98
};

// JoinStrings -- both strings in one.
// VIEW: FString::operator+(const FString &), which the compiler expanded at these places.
// core/containers.h only declares it.
inline FString JoinStrings(const FString &First, const FString &Second)
{
    return First + *Second;
}

// Where the screens and the videos lie.
// VIEW: part of game_flow_screens.h, which includes menus/map_list.h.
FString GetScreenFolder(UBOOL bFullPath);                   // 0x175cf0
FString GetVideoFolder(UBOOL bFullPath);                    // 0x175d30

#endif // CAMPAIGN_ENGINE_MAP_INFO_VIEWS_H
