// room_lan_match.cpp -- how the page of a match in the local network follows its players and starts the map
#include "room_lan_page.h"
#include "room_calls.h"
#include "session_calls.h"
#include "session_listener.h"
#include "voice_subsystem_views.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/output_device.h"

// CRoomLanPage::LaunchMatch: opens the map that the host chose, the name is invented
bool CRoomLanPage::LaunchMatch()
{
    if (!IsCoopSessionRunning())
        return false;
    FMatchSettings Settings;
    GetMatchSettings(&Settings);
    if (!StartSessionClock(Settings.GetUnk450(), 60000, 0, 0))
        return false;
    if (Manager->GetEngine()) {
        Manager->GetEngine()->bMultiplayer = 1;
        Manager->GetEngine()->bOnline = 1;
        if (!((UGameEngineSession *)Manager->GetEngine())->InitMultiplayerSession())
            return false;
        ClearSessionObjects();
        SynchronizeSession();
        FSessionPlayer Player;
        GetLocalPlayer(&Player);
        if (Manager->GetEngine()->Audio)
            ((UVoiceSubsystem *)Manager->GetEngine()->Audio)->EnableVoice(Player.bHasVoice, 0);
        CMapInfo *Map = GMapList.Find(Settings.MapId);
        if (!Map)
            return false;
        GCoopFramesOff = 1;
        FString Url = FString::Printf(L"OPEN %s", ((CMapInfoText *)Map)->GetMapName());
        Url += *FString::Printf(L"?MISSIONMODE=%i", Settings.Mode);
        Url += *FString::Printf(L"?MISSIONDIFF=%i", Settings.Difficulty);
        Url += *FString::Printf(L"?FFIRE=%i", Settings.FriendlyFire);
        Manager->GetEngine()->Exec(*Url, *GLog);
        bLaunched = true;
    }
    return true;
}

// CRoomLanPage::UpdatePlayers: fills the list of the players again twice in a second, the name is invented
void CRoomLanPage::UpdatePlayers(FLOAT Seconds)
{
    if (IsCoopSessionRunning() && IsInSession()) {
        PlayersTime += Seconds;
        if (0.5f < PlayersTime) {
            PlayerList->Clear();
            if (!bHostButtons && IsMatchHost()) {
                SetWidgetText(Page, RoomLanReadyButton, L"Match", L"MatchLaunchCaption", L"Localization\\PreGame_PC",
                              true);
                bHostButtons = true;
                ManageButton->SetEnabled(true);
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
            PlayersTime = 0;
        }
    } else {
        bDisconnected = true;
        Manager->ShowMessage(MESSAGE_Quit,
                             Localize(L"COMMON", L"MainTitleCooperative", L"Localization\\PreGameMenus", 0, 0, 1),
                             Localize(L"COMMON", L"SessionDisconnectMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2,
                             2, this, L"", L"", 0, 0, 0);
    }
}

// CRoomLanPage::UpdateSettings: shows what the host changed, the name is invented
void CRoomLanPage::UpdateSettings(FLOAT Seconds)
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

// CRoomLanPage::LaunchAsHost: starts the map once every player is ready, the name is invented
bool CRoomLanPage::LaunchAsHost()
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
            ((CMenuManagerSession *)Manager)->StartSession(false, 1, 1);
            bLaunchFailed = !LaunchMatch();
            if (bLaunchFailed) {
                bLaunchFailed = false;
                ((CMenuManagerSession *)Manager)->StartSession(false, 0, 0);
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

// CRoomLanPage::LaunchAsClient: starts the map once the host is on his way, the name is invented
bool CRoomLanPage::LaunchAsClient()
{
    if (!IsCoopSessionRunning())
        return false;
    TArray<FSessionPlayer> Players;
    GetSessionPlayers(Players);
    for (INT i = 0; i < Players.Num(); i++) {
        FSessionPlayer Player = Players(i);
        if (Player.bHost && Player.bReady) {
            if (!Player.bStarted) {
                ((CMenuManagerSession *)Manager)->StartSession(false, 1, 0);
            } else {
                bLaunchFailed = !LaunchMatch();
                if (bLaunchFailed) {
                    bLaunchFailed = false;
                    ((CMenuManagerSession *)Manager)->StartSession(false, 0, 0);
                    Manager->ShowMessage(
                        MESSAGE_LaunchFailed,
                        Localize(L"COMMON", L"MainTitleCooperative", L"Localization\\PreGameMenus", 0, 0, 1),
                        Localize(L"LOBBY", L"LaunchGameError", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1, this,
                        L"", L"", 0, 0, 0);
                }
            }
        }
    }
    return true;
}
