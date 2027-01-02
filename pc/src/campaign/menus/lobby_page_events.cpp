// lobby_page_events.cpp -- what the page of the lobby does when it appears and in each frame
#include "lobby_page.h"
#include "lobby_calls.h"
#include "map_list.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// CLobbyPage::ListenToFriends: whether the messages of friends come to the screen, the name is invented
inline void CLobbyPage::ListenToFriends(bool bListen)
{
    bListens = bListen;
    ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Listen(bListen);
}

// CLobbyPage::OnPageActivated: goes on with what the program was started for, or asks for the matches of the lobby,
// the name is invented
bool CLobbyPage::OnPageActivated(magma::Page *InPage)
{
    if (!(InPage->GetId() == LobbyPage))
        return false;
    if (CConnectedPage::OnPageActivated(InPage))
        return true;
    switch (GSessionRequest) {
    case REQUEST_Banned:
        Manager->ShowMessage(MESSAGE_Failed,
                             Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                             Localize(L"LOBBY", L"LobbyPlayerBanned", L"Localization\\PreGame_PC", 0, 0, 1), 2, 1, this,
                             L"", L"", 0, 0, 0);
        GSessionRequest = 0;
        break;
    }
    if (bAsksPassword && PasswordMatch) {
        if (PasswordPage->bCanceled) {
            bAsksPassword = false;
            PasswordMatch = 0;
            PasswordPage->bCanceled = false;
        } else {
            ((CMenuManagerProgress *)Manager)
                ->ShowProgress(true, Localize(L"COMMON", L"JoiningMsg", L"Localization\\PreGameMenus", 0, 0, 1), 0);
            ListenToFriends(false);
            bProgressShown = true;
            bTriesAgain = false;
            bFailed = false;
            StopSearch();
            ANSICHAR Password[16];
            appMemzero(Password, sizeof(Password));
            PasswordPage->GetPassword(Password);
            JoinOnlineMatch(PasswordMatch, Password);
            bAsksPassword = false;
            PasswordMatch = 0;
            return true;
        }
    }
    if (bEndsSearch) {
        INT unk_3;
        ANSICHAR LobbyName[32];
        GetLobby(&Lobby, &MatchLobby, &unk_3, LobbyName);
        if (bCreatesMatch) {
            CreateMatch();
            bCreatesMatch = false;
            return false;
        }
        if (IsSessionRequested()) {
            if (!((CPreGameMenuManager *)Manager)->IsConnectRequested(0)) {
                INT Request = GetSessionRequest();
                if (Request == REQUEST_HostLan || Request == REQUEST_HostOnline)
                    Manager->GetEngine()->netRole = NETROLE_Host;
                bEndsSearch = false;
                RoomPage->Show(true);
                return false;
            }
            GUseSessionSwitches = false;
            if (GetSessionRequest() == REQUEST_JoinOnline) {
                ((CMenuManagerProgress *)Manager)
                    ->ShowProgress(true, Localize(L"COMMON", L"JoiningMsg", L"Localization\\PreGameMenus", 0, 0, 1), 0);
                Manager->GetEngine()->netRole = NETROLE_Client;
                FMatchSettings Settings;
                Settings = *GetRequestedSettings();
                JoinMatch(Settings);
            }
        }
    }
    EnableChat(IsInLobby());
    SearchDelay = 1;
    ChatText->SetSlider(ChatSliderWidget);
    ChatSlider->SetWholeValue(ChatSlider->rangeMax);
    MatchList->Clear();
    PlayerList->Clear();
    MatchList->Select(-1, false, false);
    PlayerList->Select(-1, false, false);
    FirstMatch = 0;
    UpdatePageText();
    GroupList->Select(0, false, false);
    ShowGroup(true);
    bEndsSearch = true;
    bProgressShown = false;
    bTriesAgain = false;
    bFailed = false;
    if (0 >= SearchDelay || GMatchSearchRunning) {
        SearchDelay = 0;
        SetMatchFoundFunction(this, MatchFound);
        SetMatchRemovedFunction(this, MatchRemoved);
    }
    SetLobbyChatFunction(this, ReceiveChat);
    CancelSearchButton->SetVisible(GMatchSearchWanted || GMatchSearchRunning);
    SearchArea->SetVisible(GMatchSearchWanted || GMatchSearchRunning);
    BlinkTime = 2;
    ListenToFriends(false);
    return false;
}

// CLobbyPage::OnPageTick: joins the match that the online service let the player into, the name is invented
bool CLobbyPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (CConnectedPage::OnPageTick(InPage, Seconds))
        return true;
    if (!bListens)
        ListenToFriends(true);
    if (bChatEnabled && !IsInLobby())
        EnableChat(false);
    else if (!bChatEnabled && IsInLobby())
        EnableChat(true);
    if (LobbyPage == InPage->GetId()) {
        FOnlineError Error;
        if (GetOnlineError(&Error)) {
            TCHAR Text[256] = { 0 };
            GetOnlineErrorText(Error.Source, Error.Number, Text);
            ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
            ClearOnlineError();
            if (Search) {
                switch (Search) {
                case SEARCH_Wanted:
                    GMatchSearchWanted = true;
                    break;
                case SEARCH_Running:
                    GMatchSearchRunning = true;
                    break;
                }
                CancelSearchButton->SetVisible(GMatchSearchWanted || GMatchSearchRunning);
                SearchArea->SetVisible(GMatchSearchWanted || GMatchSearchRunning);
                BlinkTime = 2;
                if (Error.Number == ERROR_MatchGone) {
                    INT Line = MatchList->selected;
                    if (Line != -1) {
                        FFoundMatch *Found = Matches(Line);
                        if (Found)
                            Found->State = FFoundMatch::STATE_Failed;
                    }
                }
                ListenToFriends(true);
                bProgressShown = false;
                Search = SEARCH_None;
                return true;
            }
            INT Message = MESSAGE_Failed;
            if (Error.Source == ERRORSOURCE_Service && Error.Number == ERROR_Disconnected) {
                DisconnectOnlineService();
                GOnlineServiceLost = true;
                Message = MESSAGE_ServiceLost;
            }
            Manager->ShowMessage(Message,
                                 Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                                 Text, 2, 0, this, L"", L"", 0, 0, 0);
            bProgressShown = false;
            bFailed = true;
            return true;
        }
        if (GMatchSearchWanted || GMatchSearchRunning) {
            BlinkTime -= Seconds;
            if (0 >= BlinkTime) {
                bShowsSearch = !bShowsSearch;
                BlinkTime = 2;
            }
            if (bShowsSearch)
                ((magma::ButtonInst *)CancelSearchButton->content)->SetDefaultText(*GSearchText);
            else
                ((magma::ButtonInst *)CancelSearchButton->content)->SetDefaultText(*GSearchCancelText);
        }
        FMatchSettings Settings;
        ANSICHAR Name[33] = { 0 };
        ANSICHAR *NameText = Name;
        INT unk_2 = 0;
        INT unk_3 = 0;
        if (!bFailed && bProgressShown && GetJoinedMatch(&Match, &unk_2, &unk_3, &NameText, &Settings)) {
            bEndsSearch = false;
            bProgressShown = false;
            Search = SEARCH_None;
            JoinFoundMatch();
        }
        if (0 < SearchDelay) {
            SearchDelay -= Seconds;
            if (0 >= SearchDelay) {
                SetMatchFoundFunction(this, MatchFound);
                SetMatchRemovedFunction(this, MatchRemoved);
            }
        }
        if (0 < RefreshDelay) {
            RefreshDelay -= Seconds;
            if (0 >= RefreshDelay) {
                RefreshDelay = 0;
                RefreshButton->SetEnabled(true);
            }
        }
    }
    return false;
}
