// room_online_match.cpp -- how the page of an online match follows its players and starts the map
#include "room_online_page.h"
#include "room_calls.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/output_device.h"

// CRoomOnlinePage::LaunchMatch: opens the map that the host chose, the name is invented
bool CRoomOnlinePage::LaunchMatch()
{
    ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Listen(false);
    if (IsCoopSessionRunning()) {
        FMatchSettings Settings;
        GetMatchSettings(&Settings);
        if (StartSessionClock(Settings.GetUnk450(), 60000, 0, 0) && Manager->GetEngine()) {
            Manager->GetEngine()->bMultiplayer = 1;
            Manager->GetEngine()->bOnline = 1;
            ((UGameEngineSession *)Manager->GetEngine())->InitMultiplayerSession();
            ClearSessionObjects();
            SynchronizeSession();
            CMapInfo *Map = GMapList.Find(Settings.MapId);
            if (Map) {
                Manager->GetController()->bBlockInput = 0;
                GCoopFramesOff = 1;
                FString Url = FString::Printf(L"OPEN %s", *Map->FileName);
                Url += *FString::Printf(L"?MISSIONMODE=%i", Settings.Mode);
                Url += *FString::Printf(L"?MISSIONDIFF=%i", Settings.Difficulty);
                Url += *FString::Printf(L"?FFIRE=%i", Settings.FriendlyFire);
                Manager->GetEngine()->Exec(*Url, *GLog);
            }
        }
    }
    return true;
}

// CRoomOnlinePage::CheckPlayers: gives the service the proof of each player twice in a second, the name is
// invented
void CRoomOnlinePage::CheckPlayers(FLOAT Seconds)
{
    CheckTime += Seconds;
    if (0.5f < CheckTime) {
        if (IsCoopSessionRunning() && IsInSession()) {
            TArray<FSessionPlayer> Players;
            GetSessionPlayers(Players);
            for (INT i = 0; i < Players.Num(); i++) {
                FSessionPlayer Player = Players(i);
                FPlayerProof Proof;
                GetPlayerProof(Player.Number, &Proof);
                CheckPlayerProof(&Proof);
            }
        }
        CheckTime = 0;
    }
}

// CRoomOnlinePage::UpdatePlayers: fills the list of the players again, the name is invented
void CRoomOnlinePage::UpdatePlayers(FLOAT Seconds)
{
    PlayersTime += Seconds;
    if (0.5f < PlayersTime) {
        PlayerList->Clear();
        if (IsCoopSessionRunning() && IsInSession()) {
            if (!bHostButtons && IsMatchHost()) {
                SetWidgetText(Page, RoomOnlineReadyButton, L"Match", L"MatchLaunchCaption",
                              L"Localization\\PreGame_PC", true);
                bHostButtons = true;
                KickButton->SetVisible(true);
                ManageButton->SetVisible(true);
            }
            TArray<FSessionPlayer> Players;
            GetSessionPlayers(Players);
            for (INT i = 0; i < Players.Num(); i++) {
                FSessionPlayer Player = Players(i);
                INT Line = PlayerList->AddLine(L"", (magma::Material *)0);
                PlayerList->SetCellText(Line, 0, Player.Name);
                PlayerList->SetCellMaterial(Line, 1, Player.bReady ? ReadyIcon : 0);
                PlayerList->SetCellMaterial(Line, 2, Player.bHasVoice ? VoiceIcon : 0);
            }
        }
        PlayersTime = 0;
    }
}

// CRoomOnlinePage::UpdateSettings: shows what the host changed, the name is invented
void CRoomOnlinePage::UpdateSettings(FLOAT Seconds)
{
    SettingsTime += Seconds;
    if (0.5f < SettingsTime) {
        if (IsCoopSessionRunning() && IsInSession()) {
            FMatchSettings Settings;
            GetMatchSettings(&Settings);
            NameText->SetText(Settings.Name);
            MapText->SetText(*GetMapTitle(Settings.MapId, 0));
            DifficultyText->SetText(*GetDifficultyName(Settings.Difficulty, 0));
            {
                FString Briefing(L"");
                CMapInfo *Map = GMapList.Find(Settings.MapId);
                if (Map)
                    Briefing = Localize(L"GENERAL", L"Briefing_LAMBERT",
                                        *((CMapInfoText *)Map)->GetLocalizationName(), 0, 0, 1);
                BriefingText->SetText(*Briefing);
            }
        }
        SettingsTime = 0;
    }
}

// CRoomOnlinePage::LaunchAsHost: starts the map once every player is ready, the name is invented
bool CRoomOnlinePage::LaunchAsHost()
{
    if (IsCoopSessionRunning()) {
        TArray<FSessionPlayer> Players;
        GetSessionPlayers(Players);
        UBOOL bReady = 1;
        for (INT i = 0; i < Players.Num(); i++) {
            FSessionPlayer Player = Players(i);
            bReady &= Player.bReady != 0;
        }
        if (bReady && Players.Num() >= 2) {
            ((CMenuManagerSession *)Manager)->StartSession(true, 1, 1);
            bLaunchFailed = !LaunchMatch();
            if (bLaunchFailed) {
                bLaunchFailed = false;
                ((CMenuManagerSession *)Manager)->StartSession(true, 0, 0);
                Manager->ShowMessage(
                    MESSAGE_LaunchFailed,
                    Localize(L"COMMON", L"MainTitleCooperative", L"Localization\\PreGameMenus", 0, 0, 1),
                    Localize(L"LOBBY", L"LaunchGameError", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1, this, L"",
                    L"", 0, 0, 0);
            }
            return true;
        }
    }
    return false;
}

// CRoomOnlinePage::LaunchAsClient: starts the map once the host is on his way, the name is invented
bool CRoomOnlinePage::LaunchAsClient()
{
    if (!IsCoopSessionRunning())
        return false;
    TArray<FSessionPlayer> Players;
    GetSessionPlayers(Players);
    for (INT i = 0; i < Players.Num(); i++) {
        FSessionPlayer Player = Players(i);
        if (Player.bHost && Player.bReady) {
            if (!Player.bStarted) {
                ((CMenuManagerSession *)Manager)->StartSession(true, 1, 0);
            } else {
                bLaunchFailed = !LaunchMatch();
                if (bLaunchFailed) {
                    bLaunchFailed = false;
                    ((CMenuManagerSession *)Manager)->StartSession(true, 0, 0);
                    Manager->ShowMessage(
                        MESSAGE_LaunchFailed,
                        Localize(L"COMMON", L"MainTitleCooperative", L"Localization\\PreGameMenus", 0, 0, 1),
                        Localize(L"LOBBY", L"LaunchGameError", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1, this,
                        L"", L"", 0, 0, 0);
                    ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Listen(true);
                }
            }
        }
    }
    return true;
}
