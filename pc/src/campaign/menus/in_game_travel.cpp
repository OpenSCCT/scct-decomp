// in_game_travel.cpp -- how the menus of a running game start the next map, the same map again or the main menu
#include "string_cleanup.h"
#include "in_game_menus.h"
#include "in_game_session.h"
#include "map_list.h"
#include "../core/app_memory.h"
#include "session_calls.h"
#include "../actor/level_infos.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/random_source.h"
#include "../engine/game_flow_screens.h"
#include "../engine/map_names.h"
#include "../level/level.h"

extern const TCHAR *GRevisitOption;                 // 0x111b2038: "REVISIT="

// VIEW: part of CMapInfo, to be joined with map_list.h
class CMapInfoView : public CMapInfo {
public:
    enum {
        MAP_Training = 2,
        MAP_Items = 0x40
    };
    DWORD GetFlags() const { return *(const DWORD *)(unk_64 + sizeof(unk_64)); }
};

// VIEW: part of CMapList, to be joined with map_list.h
class CMapListView : public CMapList {
public:
    UBOOL SetCurrent(const TCHAR *FileName);        // 0x1e7cc0
    void SetCurrent(INT Id);                        // 0x1e7db0
};

FString GetRevisitSwitch();                         // 0x222940

// CInGameMenusManager::HostNextMap -- asks the session for the map that comes now. The name is invented.
void CInGameMenusManager::HostNextMap()
{
    FMatchSettings Next;
    if (IsCoopSessionRunning()) {
        RemoveSessionListener(this);
        appMemcpy(&Next, &Settings, sizeof(Next));
        RequestSession(&Next, GetEngine()->netRole == 1 ? 101 : 102);
    } else {
        CMapInfo *Map = GMapList.GetCurrent();
        if (!Map)
            return;
        Next.MapId = Map->GetId();
        Next.Mode = GetEngine()->GLevel->GetLevelInfo()->m_eMissionMode;
        Next.Difficulty = GetEngine()->GLevel->GetLevelInfo()->m_eMissionDifficulty;
        Next.FriendlyFire = GetEngine()->GLevel->GetLevelInfo()->m_bFriendlyFire;
        RequestSession(&Next, 101);
    }
    GetEngine();
    GetSlots()->Travel(&Next);
}

// The switch for a map that is played again. The name is invented.
FString GetRevisitSwitch()
{
    return FString(L"?") + FString(GRevisitOption) + L"TRUE";
}

// CInGameMenusManager::Travel -- opens the map of the menus
bool CInGameMenusManager::Travel(const FMatchSettings *Next)
{
    if (GetSessionRequest() != 101 && GetSessionRequest() != 102)
        RequestSession(Next, 103);
    FString Command;
    Command = *FString::Printf(L"TRAVEL MAPNAME=%s?MENUPAGE=%i", L"menu", GetInteraction()->m_eMenuPage);
    GetInteraction()->GetViewport()->Exec(*Command, *GLog);
    State = 1;
    return true;
}

// CInGameMenusManager::RestartCurrentMap -- starts the map again with the same settings. The name is invented.
void CInGameMenusManager::RestartCurrentMap()
{
    CMapInfo *Map = GMapList.GetCurrent();
    if (!Map)
        return;
    FString Name(*Map->FileName);
    INT Mode = GetEngine()->GLevel->GetLevelInfo()->m_eMissionMode;
    INT Difficulty = GetEngine()->GLevel->GetLevelInfo()->m_eMissionDifficulty;
    INT FriendlyFire = GetEngine()->GLevel->GetLevelInfo()->m_bFriendlyFire;
    FString Command;
    if (!GetEngine()->bMultiplayer) {
        Command = *FString::Printf(L"TRAVEL MAPNAME=%s?MENUPAGE=%i", *Name, GetInteraction()->m_eMenuPage);
        Command += *FString::Printf(L"?MISSIONMODE=%i?MISSIONDIFF=%i?FFIRE=%i", Mode, Difficulty, FriendlyFire);
    } else {
        Command = *FString::Printf(L"TRAVEL MAPNAME=%s?MENUPAGE=%i", *Name, GetInteraction()->m_eMenuPage);
        if (GetEngine()->IsSplitScreen())
            Command += L"?-SPLITSCREEN";
        Command += *FString::Printf(L"?MISSIONMODE=%i?MISSIONDIFF=%i?FFIRE=%i", Mode, Difficulty, FriendlyFire);
    }
    GetInteraction()->GetViewport()->Exec(*Command, *GLog);
    State = 1;
}

// CInGameMenusManager::QuitGame -- goes back to the main menu. The name is invented.
void CInGameMenusManager::QuitGame()
{
    GetSlots()->LeaveSession();
    appClearRandomSource();
    if (unk_18 != 1)
        GetSlots()->EndSession(4);
    else
        GetSlots()->EndSession(3);
    FString Command(*FString::Printf(L"TRAVEL MAPNAME=%s?MENUPAGE=%i", L"menu", GetInteraction()->m_eMenuPage));
    ForgetSession();
    GetInteraction()->GetViewport()->Exec(*Command, *GLog);
    State = 1;
}

// CInGameMenusManager::RestartMap -- plays on from the last saved game or starts again. The name is invented.
void CInGameMenusManager::RestartMap(UBOOL bFromSave)
{
    if (!bFromSave) {
        if (unk_a20)
            GetInteraction()->GetViewport()->Exec(*FString::Printf(L"LOADGAME FILENAME=AUTO"), *GLog);
        else {
            CMapInfo *Map = GMapList.GetCurrent();
            if (Map && !appStricmp(*Map->FileName, L"09_SeoulTwo"))
                ((CMapListView &)GMapList).SetCurrent(L"08_SeoulOne");
            RestartCurrentMap();
        }
    } else {
        if (GetEngine()->SavegameName.Len() > 0)
            GetInteraction()->GetViewport()->Exec(
                *FString::Printf(L"LOADGAME COOPFRIENDLY=1 FILENAME=\"%s\"", *GetEngine()->SavegameName), *GLog);
        else {
            CMapInfo *Map = GMapList.GetCurrent();
            if (Map && !appStricmp(*Map->FileName, L"09_SeoulTwo"))
                ((CMapListView &)GMapList).SetCurrent(L"08_SeoulOne");
            RestartCurrentMap();
        }
    }
}

// CInGameMenusManager::GetMapName -- the file name of the map that runs. The name is invented.
FString CInGameMenusManager::GetMapName()
{
    return RemoveMapExtension(GetController()->GetLevel()->URL.Map);
}

// CInGameMenusManager::StartMap -- starts a map that the player has chosen. The name is invented.
void CInGameMenusManager::StartMap(INT MapId)
{
    CMapInfoView *Map = (CMapInfoView *)GMapList.Find(MapId);
    if (!Map)
        return;
    if (GetEngine()->bMultiplayer) {
        if (GetEngine()->IsOnlineGame()) {
            MapId = Map->GetId();
            SendCoopMessage(COOP_StartMap, &MapId);
        } else {
            ((CMapListView &)GMapList).SetCurrent(Map->GetId());
            HostNextMap();
        }
        return;
    }
    FString Switches;
    if (GGameFlow->bExited && (Map->GetFlags() & CMapInfoView::MAP_Training))
        Switches = GetRevisitSwitch();
    FString Command;
    Command = *FString::Printf(L"TRAVEL MAPNAME=%s%s?MENUPAGE=%i", *Map->FileName, *Switches,
                              GetInteraction()->m_eMenuPage);
    Command += *FString::Printf(L"?MISSIONMODE=%i?MISSIONDIFF=%i",
                               GetEngine()->GLevel->GetLevelInfo()->m_eMissionMode,
                               GetEngine()->GLevel->GetLevelInfo()->m_eMissionDifficulty);
    CMapInfoView *Current;
    {
        FString Name(RemoveMapExtension(GetController()->GetLevel()->URL.Map));
        Current = (CMapInfoView *)GMapList.Find(*Name);
    }
    if (Current && (Current->GetFlags() & CMapInfoView::MAP_Items))
        Command += L" ITEMS=1";
    GetInteraction()->GetViewport()->Exec(*Command, *GLog);
}
