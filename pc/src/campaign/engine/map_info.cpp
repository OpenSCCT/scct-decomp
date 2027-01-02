// map_info.cpp -- CMapInfo, the files of a map and what its ini file says
#include "map_info_views.h"
#include "../core/app_text.h"
// The next two show bodies of FString functions. The compiler then knows that they keep no pointer.
#include "../core/fstring_inline.h"
#include "../core/fstring_split_into.h"
#include "../core/file_manager.h"
#include "../core/platform_windows.h"
#include "map_names.h"

// CMapInfo::GetFolder -- the folder of the game's data or the map's own one. The name is invented.
FString CMapInfo::GetFolder() const
{
    return bAdded ? Folder
                  : JoinStrings(FString(appBaseDir()),
                                FString::Printf(L"..\\%s\\", appDataFolder()));
}

// CMapInfo::GetLinearFolder -- where the packed files of the map lie. The name is invented.
FString CMapInfo::GetLinearFolder() const
{
    return FString::Printf(L"%s%s%s\\", *GetFolder(), L"LMaps\\", *MapName);
}

// CMapInfo::GetLinearFile -- the packed file of the map. The name is invented.
FString CMapInfo::GetLinearFile(UBOOL bFullPath) const
{
    return FString::Printf(L"%s%s.lin", bFullPath ? *GetLinearFolder() : L"", *MapName);
}

// CMapInfo::GetCommonLinearFile -- the packed file that all maps share. A map that was added may
// have its own one. The name is invented.
FString CMapInfo::GetCommonLinearFile(UBOOL bFullPath) const
{
    if (bFullPath && bAdded) {
        FString Name = FString::Printf(
            L"%scommon.lin",
            bFullPath ? *(GetFolder() + FString(L"LMaps\\") + MapName + L"\\") : L"");
        INT Error;
        if (GFileManager->FileExists(*Name, (INT)&Error)) {
            return Name;
        }
        return FString::Printf(
            L"%scommon.lin", bFullPath ? *(FString(appBaseDir()) + FString(L"LMaps\\")) : L"");
    }
    return FString::Printf(L"%scommon.lin",
                           bFullPath ? *JoinStrings(GetFolder(), FString(L"LMaps\\")) : L"");
}

// CMapInfo::GetMapFile -- the map itself. The name is invented.
FString CMapInfo::GetMapFile(UBOOL bFullPath) const
{
    return FString::Printf(L"%s%s.unr", bFullPath ? *(GetFolder() + L"Maps\\") : L"", *MapName);
}

// CMapInfo::GetScreenPath -- the folder of the screens behind the map's folder. The name is
// invented.
// BUG: the folder goes to Printf as an object. Its first member is the text, so it works.
FString CMapInfo::GetScreenPath() const
{
    return FString::Printf(L"%s%s", *GetFolder(), GetScreenFolder(0));
}

// CMapInfo::GetVideoPath -- the folder of the videos behind the map's folder. The name is invented.
// BUG: as in GetScreenPath.
FString CMapInfo::GetVideoPath() const
{
    return FString::Printf(L"%s%s", *GetFolder(), GetVideoFolder(0));
}

// CMapInfo::GetLocalizationName -- the file with the texts of the map. The name is invented.
FString CMapInfo::GetLocalizationName()
{
    FString Name = GetFolder();
    Name = L"";
    return JoinStrings(Name, LocalizationFile);
}

// CMapInfo::GetLoadingScreen -- the picture behind the loading bar. The name is invented.
FString CMapInfo::GetLoadingScreen(UBOOL) const
{
    return MapName + L"_loading";
}

// CMapInfo::GetVideo -- one of the videos of the map. The name is invented.
FString CMapInfo::GetVideo(UBOOL bFullPath, const TCHAR *Suffix) const
{
    return FString::Printf(L"%s%s%s", bFullPath ? *GetVideoPath() : L"", *MapName, Suffix);
}

// CMapInfo::GetLoadingVideo -- the video while the map loads. The name is invented.
FString CMapInfo::GetLoadingVideo(UBOOL bFullPath) const
{
    return GetVideo(bFullPath, L"_loading.bik");
}

// CMapInfo::GetPrebriefingVideo -- the video before the briefing. The name is invented.
FString CMapInfo::GetPrebriefingVideo(UBOOL bFullPath) const
{
    return GetVideo(bFullPath, L"_prebriefing.bik");
}

// CMapInfo::GetIntroVideo -- the video before the map. The name is invented.
FString CMapInfo::GetIntroVideo(UBOOL bFullPath) const
{
    return GetVideo(bFullPath, L"_intro.bik");
}

// CMapInfo::GetOutroVideo -- the video behind the map. The name is invented.
FString CMapInfo::GetOutroVideo(UBOOL bFullPath) const
{
    return GetVideo(bFullPath, L"_outro.bik");
}

// CMapInfo::CMapInfo -- a map without a name
CMapInfo::CMapInfo()
    : Identity(-1), bMultiplayer(0), bAdded(0), LocalizationFile(L""), MapIcon(L""), MapImage(L""),
      bUseCustomEquipment(0), bUseCustomPerso(0)
{
    PushBufferByteSize = 0x200000;
    NumDynamicVertexBuffers = 15;
    bMasterMap = 0;
    unk_78 = 0;
}

// CMapInfo::GetIniFile -- the file that Load reads. The name is invented.
FString CMapInfo::GetIniFile() const
{
    if (bAdded) {
        return *FString::Printf(L"%sMaps\\%s.ini", *GetFolder(), *RemoveMapExtension(MapName));
    }
    return *FString::Printf(L"..\\%sMaps\\%s.ini", appDataFolder(), *RemoveMapExtension(MapName));
}

// CMapInfo::GetCacheFiles -- the files with the textures and the static meshes of the map. The
// strings show what they hold, the name is invented.
void CMapInfo::GetCacheFiles(FString &Textures, FString &StaticMeshes, UBOOL bFullPath) const
{
    Textures = FString::Printf(L"%s%s_tex.bin", bFullPath ? *GetLinearFolder() : L"",
                               *RemoveMapExtension(MapName));
    StaticMeshes = FString::Printf(L"%s%s_sm.bin", bFullPath ? *GetLinearFolder() : L"",
                                   *RemoveMapExtension(MapName));
}

// CMapInfo::Load -- reads the members from the ini file of the map. The name is invented.
UBOOL CMapInfo::Load(FConfigCache *Config, const FString &IniFile)
{
    Config->GetString(L"General", L"MapName", MapName, *IniFile);
    Config->GetString(L"General", L"StartMap", StartMap, *IniFile);
    Config->GetString(L"General", L"SamMesh", SamMesh, *IniFile);
    Config->GetBool(L"General", L"MasterMap", bMasterMap, *IniFile);
    Config->GetInt(L"General", L"PushBufferByteSize", PushBufferByteSize, *IniFile);
    Config->GetInt(L"General", L"NumDynamicVertexBuffers", NumDynamicVertexBuffers, *IniFile);
    Config->GetInt(L"General", L"Identity", Identity, *IniFile);
    Config->GetBool(L"General", L"Multiplayer", bMultiplayer, *IniFile);
    Config->GetBool(L"General", L"UseCustomEquipment", bUseCustomEquipment, *IniFile);
    Config->GetBool(L"General", L"UseCustomPerso", bUseCustomPerso, *IniFile);
    Config->GetString(L"General", L"LocalizationFile", LocalizationFile, *IniFile);
    Config->GetString(L"General", L"MapIcon", MapIcon, *IniFile);
    Config->GetString(L"BRIEFING", L"MapImage", MapImage, *IniFile);

    Flags = 0;
    FString Flag;
    Config->GetString(L"General", L"Flag", Flag, *IniFile);
    if (Flag.Num()) {
        TArray<FString> Words;
        Flag.SplitInto(L"|", &Words);
        if (Words.Num() > 0) {
            for (INT i = 0; i < Words.Num(); i++) {
                if (Words(i) == L"Menu") {
                    Flags |= MAPF_Menu;
                } else if (Words(i) == L"Training") {
                    Flags |= MAPF_Training;
                } else if (Words(i) == L"HasTraining") {
                    Flags |= MAPF_HasTraining;
                } else if (Words(i) == L"FirstMap") {
                    Flags |= MAPF_FirstMap;
                } else if (Words(i) == L"LastMap") {
                    Flags |= MAPF_LastMap;
                } else if (Words(i) == L"NoBriefing") {
                    Flags |= MAPF_NoBriefing;
                } else if (Words(i) == L"TravelItemsToNextMap") {
                    Flags |= MAPF_TravelItemsToNextMap;
                }
            }
        }
    }
    return 1;
}
