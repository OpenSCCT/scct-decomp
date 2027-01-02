// room_online_events.cpp -- what the page of an online match does when it appears, in each frame and for each button
#include "room_online_page.h"
#include "lobby_calls.h"
#include "manage_game_page.h"
#include "room_calls.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../engine/pc_game_options.h"

void appSleep(FLOAT Seconds);                       // 0x3d1a20

// VIEW: part of CPreGameMenuManager, to be joined with menu_manager.h
class CMenuManagerManageGame : public CPreGameMenuManager {
public:
    BYTE unk_member[0x164 - sizeof(CPreGameMenuManager)];
    CManageGamePage *ManageGamePage;                // 0x164
};

// CRoomOnlinePage::PlayerAdded: lists a player who entered this match, the name is invented
void CRoomOnlinePage::PlayerAdded(void *Context, const ANSICHAR *Name, INT InMatch, INT InLobby)
{
    CRoomOnlinePage *Page = (CRoomOnlinePage *)Context;
    if (InMatch == Page->Match && InLobby == Page->Lobby) {
        INT i;
        for (i = 0; i < Page->PlayerList->GetLineCount(); i++) {
            if (!appStrcmp(appFromUnicode(Page->PlayerList->GetCellText(i, 1)), appFromAnsi(Name))) {
                Page->PlayerList->SetCellText(i, 0, appFromAnsi(Name));
                break;
            }
        }
        if (Page->PlayerList->IsEmpty() || Page->PlayerList->GetLineCount() == i) {
            INT Line = Page->PlayerList->AddLine(L"", (magma::Material *)0);
            Page->PlayerList->SetCellText(Line, 0, appFromAnsi(Name));
            Page->PlayerList->SetCellMaterial(Line, 1, 0);
            Page->PlayerList->SetCellMaterial(Line, 2, 0);
        }
    }
}

// CRoomOnlinePage::PlayerRemoved: the player who stays becomes the host, the name is invented
void CRoomOnlinePage::PlayerRemoved(void *Context, const ANSICHAR *Name, INT InMatch, INT InLobby)
{
    CRoomOnlinePage *Page = (CRoomOnlinePage *)Context;
    if (InMatch == Page->Match && InLobby == Page->Lobby) {
        for (INT i = 0; i < Page->PlayerList->GetLineCount(); i++) {
            if (!appStrcmp(appFromUnicode(Page->PlayerList->GetCellText(i, 1)), appFromAnsi(Name))) {
                Page->PlayerList->RemoveLine(i);
                break;
            }
        }
        if (!Page->bWasHost && appStricmp(appFromAnsi(Name), GetAccountName())) {
            Page->bWasHost = IsMatchHost() != 0;
            SetMatchHost(true);
            ANSICHAR Address[129];
            INT Port = 0;
            if (GetNewHostAddress(Address, &Port))
                SetHostAddress(Address, &Port);
            if (IsMatchHost())
                Page->ReadyButton->SetDefaultText(
                    Localize(L"LOBBY", L"SectionSessionHost", L"Localization\\PreGameMenus", 0, 0, 1));
            else
                Page->ReadyButton->SetDefaultText(
                    Localize(L"LOBBY", L"SectionSessionClient", L"Localization\\PreGameMenus", 0, 0, 1));
        } else if (!Page->bWasHost && !appStricmp(appFromAnsi(Name), GetAccountName())) {
            GCoopFramesOff = 1;
            if (Page->Manager->GetEngine() && IsInSession())
                ((UGameEngineSession *)Page->Manager->GetEngine())->EndMultiplayerSession(1, 1);
            if (Page->Match) {
                LeaveOnlineMatch(Page->Match, true);
                Page->Match = 0;
                Page->Lobby = 0;
            }
            AskForMatches();
            Page->ClearText();
            Page->Show(false);
        }
    }
}

// CRoomOnlinePage::OnActivate: the buttons of the host and of the other player, the name is invented
bool CRoomOnlinePage::OnActivate(magma::Widget &Widget)
{
    if (CChatPage::OnActivate(Widget))
        return true;
    if (Widget.GetId() == RoomOnlineReadyButton) {
        if (Match) {
            if (IsMatchHost()) {
                TArray<FSessionPlayer> Players;
                GetSessionPlayers(Players);
                if (PlayerCount < 2 || Players.Num() < 2) {
                    Manager->ShowMessage(
                        MESSAGE_CannotLaunch,
                        Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"LOBBY", L"WaitOtherPlayers", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1, 0,
                        L"", L"", 0, 0, 0);
                    return true;
                }
                for (INT i = 0; i < Players.Num(); i++) {
                    if (!Players(i).bReady && !Players(i).bHost) {
                        Manager->ShowMessage(
                            MESSAGE_CannotLaunch,
                            Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                            Localize(L"LOBBY", L"AllPlayersNotReady", L"Localization\\PreGame_PC", 0, 0, 1), 2, 1, 0,
                            L"", L"", 0, 0, 0);
                        return true;
                    }
                }
                SetPlayerReady(true, 1);
                CloseMatch();
                ((CMenuManagerSession *)Manager)->StartSession(true, 1, 0);
            } else {
                bool bReady = false;
                if (IsCoopSessionRunning() && !IsMatchHost()) {
                    FSessionPlayer Player;
                    GetLocalPlayer(&Player);
                    bReady = !Player.bReady;
                    SetPlayerReady(bReady, 1);
                }
                // The button is none that can be checked. Its method in this place of the table does nothing.
                ((magma::CheckButton *)ReadyButton)->SetChecked(bReady);
            }
        }
    } else if (RoomOnlineManageButton == Widget.GetId()) {
        if (IsMatchHost()) {
            ((CMenuManagerManageGame *)Manager)->ManageGamePage->bOnline = true;
            ((CMenuManagerManageGame *)Manager)->ManageGamePage->Show(true);
        }
    } else if (RoomOnlineKickButton == Widget.GetId()) {
        if (IsMatchHost()) {
            TArray<FSessionPlayer> Players;
            GetSessionPlayers(Players);
            if (PlayerCount >= 2 && Players.Num() >= 2)
                Manager->ShowMessage(MESSAGE_Kick,
                                     Localize(L"RECENTPLAYERS", L"ConfirmKickPlayerFromSessionTitle",
                                              L"Localization\\PreGameMenus", 0, 0, 1),
                                     Localize(L"RECENTPLAYERS", L"ConfirmKickPlayerFromSessionText",
                                              L"Localization\\PreGameMenus", 0, 0, 1),
                                     4, 1, this, L"", L"", 0, 0, 0);
            else
                Manager->ShowMessage(
                    MESSAGE_CannotLaunch,
                    Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                    Localize(L"LOBBY", L"ErrorNoPlayerToKick", L"Localization\\PreGame_PC", 0, 0, 1), 2, 1, 0, L"",
                    L"", 0, 0, 0);
        }
    }
    Manager->bKeyHandled = true;
    return true;
}

// CRoomOnlinePage::OnMessageAccepted: leaves the match or sends the other player away, the name is invented
void CRoomOnlinePage::OnMessageAccepted(INT Message)
{
    CConnectedPage::OnMessageAccepted(Message);
    if (Message == MESSAGE_Quit || Message == MESSAGE_ServiceFailed) {
        if (Manager->GetEngine() && IsInSession())
            ((UGameEngineSession *)Manager->GetEngine())->EndMultiplayerSession(0, 1);
        if (Match)
            LeaveOnlineMatch(Match, false);
        AskForMatches();
        Match = 0;
        ClearText();
        Show(false);
    } else if (Message == MESSAGE_Kick) {
        TArray<FSessionPlayer> Players;
        GetSessionPlayers(Players);
        for (INT i = 0; i < Players.Num(); i++) {
            FSessionPlayer Player = Players(i);
            if (!Player.bHost)
                KickPlayer(Player.Name);
        }
    }
}

// CRoomOnlinePage::OnPageActivated: the name is invented
bool CRoomOnlinePage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        if (CConnectedPage::OnPageActivated(InPage))
            return true;
        if (IsSessionRequested()) {
            if (Manager->GetEngine()->netRole == NETROLE_Host)
                ((CMenuManagerSession *)Manager)->StartSession(true, 0, 0);
            HoldChat();
            ForgetSession();
        }
        if (CChatPage::OnPageActivated(InPage))
            return true;
        if (IsMatchHost()) {
            SetWidgetText(Page, RoomOnlineReadyButton, L"Match", L"MatchLaunchCaption", L"Localization\\PreGame_PC",
                          true);
            bHostButtons = true;
            KickButton->SetVisible(true);
            ManageButton->SetVisible(true);
        } else {
            SetWidgetText(Page, RoomOnlineReadyButton, L"Match", L"MatchReadyCaption", L"Localization\\PreGame_PC",
                          true);
            bHostButtons = false;
            KickButton->SetVisible(false);
            ManageButton->SetVisible(false);
        }
        Match = 0;
        ANSICHAR MatchName[33] = { 0 };
        ANSICHAR *Name = MatchName;
        FMatchSettings Settings;
        GetJoinedMatch(&Match, &Lobby, &PlayerCount, &Name, &Settings);
        if (IsMatchHost()) {
            INT OwnLobby;
            INT JoinedLobby;
            INT unk_3;
            ANSICHAR LobbyName[33] = { 0 };
            GetLobby(&OwnLobby, &JoinedLobby, &unk_3, LobbyName);
            SetHostMatch(Lobby, OwnLobby, Match);
        }
        SetPlayerAddedFunction(this, PlayerAdded);
        SetPlayerRemovedFunction(this, PlayerRemoved);
        SetMatchFoundFunction(this, MatchFound);
        bWasHost = IsMatchHost() != 0;
        if (IsMatchHost()) {
            OpenMatch();
            FMatchSettings HostSettings;
            if (GetMatchSettings(&HostSettings))
                PublishMatchSettings(&HostSettings);
        }
        SetPlayerVoice(GPCGameOptions->UseVoiceChat && ((UGameEngine *)Manager->GetEngine())->VirtualSlot70(0), 1);
    }
    return false;
}

// CRoomOnlinePage::OnPageTick: the name is invented
bool CRoomOnlinePage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (CConnectedPage::OnPageTick(InPage, Seconds))
        return true;
    FOnlineError Error;
    if (GetOnlineError(&Error)) {
        TCHAR Text[256] = { 0 };
        GetOnlineErrorText(Error.Source, Error.Number, Text);
        Manager->ShowMessage(MESSAGE_ServiceFailed,
                             Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1), Text,
                             2, 0, this, L"", L"", 0, 0, 0);
        ClearOnlineError();
        return false;
    }
    ANSICHAR MatchName[33] = { 0 };
    ANSICHAR *Name = MatchName;
    FMatchSettings Settings;
    if (!Match) {
        GetJoinedMatch(&Match, &Lobby, &PlayerCount, &Name, &Settings);
    } else {
        UpdatePlayers(Seconds);
        UpdateSettings(Seconds);
        if (IsMatchHost())
            CheckPlayers(Seconds);
        if (IsCoopSessionRunning()) {
            if (IsMatchHost() && !bLaunchFailed && !bCounting)
                LaunchAsHost();
            else if (!bLaunchFailed && !bCounting)
                LaunchAsClient();
        }
    }
    INT JoinedLobby;
    INT unk_3;
    INT OwnLobby;
    INT HostLobby;
    INT HostMatch;
    ANSICHAR LobbyName[33] = { 0 };
    static bool bShowsProgress = true;
    static bool bLobbyAsked;
    static bool bMatchAsked;
    if (!IsMatchHost() && !Match) {
        GetHostMatch(&JoinedLobby, &HostLobby, &HostMatch);
        if (bShowsProgress) {
            ((CMenuManagerProgress *)Manager)
                ->ShowProgress(true, Localize(L"COMMON", L"JoiningMsg", L"Localization\\PreGameMenus", 0, 0, 1), 0);
            bShowsProgress = false;
        }
        if (!GetLobby(&OwnLobby, &JoinedLobby, &unk_3, LobbyName) && !bLobbyAsked && GetLobbyCount() >= 1) {
            bLobbyAsked = JoinLobby(HostLobby);
        } else if (GetLobby(&OwnLobby, &JoinedLobby, &unk_3, LobbyName) && !bMatchAsked) {
            bMatchAsked = JoinOnlineMatch(HostMatch, "");
            ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
        }
        appSleep(0.05f);
    }
    return CChatPage::OnPageTick(InPage, Seconds);
}
