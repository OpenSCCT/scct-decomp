// lobby_matches.cpp -- the matches on the page of the lobby
#include "lobby_page.h"
#include "lobby_calls.h"
#include "map_list.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../math/core_math.h"
#include "../math/app_math.h"

extern "C" double __cdecl floor(double Value);

// A page of the list shows 25 matches.
#define PAGES_PER_MATCH 0.04f

// CLobbyPage::StopSearch: the name is invented
void CLobbyPage::StopSearch()
{
    GMatchSearchWanted = false;
    GMatchSearchRunning = false;
    CancelSearchButton->SetVisible(false);
    SearchArea->SetVisible(false);
    bShowsSearch = true;
    BlinkTime = 0;
}

// CLobbyPage::ListenToFriends: whether the messages of friends come to the screen, the name is invented
void CLobbyPage::ListenToFriends(bool bListen)
{
    bListens = bListen;
    ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Listen(bListen);
}

// CLobbyPage::OnPageDeactivated: empties the chat and stops the lists, the name is invented
bool CLobbyPage::OnPageDeactivated(magma::Page *InPage)
{
    if (!(InPage->GetId() == LobbyPage))
        return false;
    ChatText->LeaveSlider(ChatSliderWidget);
    ChatInput->SetText(L"");
    SetMatchFoundFunction(0, 0);
    SetMatchRemovedFunction(0, 0);
    SetPlayerAddedFunction(0, (PlayerFunction)0);
    SetPlayerRemovedFunction(0, (PlayerFunction)0);
    SetLobbyChatFunction(0, 0);
    if (bEndsSearch && !IsOnlineServiceBusy())
        StopSearch();
    return false;
}

// CLobbyPage::CreateMatch: goes to the page to make a match, the name is invented
void CLobbyPage::CreateMatch()
{
    ListenToFriends(false);
    StopSearch();
    bEndsSearch = false;
    CreationPage->RoomPage = RoomPage;
    CreationPage->Show(true);
}

// CLobbyPage::JoinMatch: joins a match whose settings are known, the name is invented
bool CLobbyPage::JoinMatch(FMatchSettings Settings)
{
    if (IsMatchHost())
        return true;
    if (IsInSession())
        ((UGameEngineSession *)Manager->GetEngine())->EndMultiplayerSession(1, 1);
    Manager->GetEngine()->netRole = NETROLE_Client;
    Settings.bOnline = 1;
    ((CMenuManagerSession *)Manager)->StartSession(true, 0, 0);
    SetSessionListener(this);
    if (!JoinSession(&Settings)) {
        Manager->ShowMessage(0, L"", Localize(L"COMMON", L"JoinFailedMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1, 0,
                             L"", L"", 0, 0, 0);
        return false;
    }
    return true;
}

// CLobbyPage::JoinFoundMatch: joins the match that the online service let the player into, the name is invented
bool CLobbyPage::JoinFoundMatch()
{
    if (!Match)
        return false;
    FMatchSettings Settings;
    ANSICHAR Name[33] = { 0 };
    ANSICHAR *NameText = Name;
    INT unk_2 = 0;
    INT unk_3 = 0;
    if (!GetJoinedMatch(&Match, &unk_2, &unk_3, &NameText, &Settings))
        return false;
    if (IsMatchHost())
        return true;
    if (IsInSession())
        ((UGameEngineSession *)Manager->GetEngine())->EndMultiplayerSession(1, 1);
    Manager->GetEngine()->netRole = NETROLE_Client;
    SetSessionPassword(Settings.Password);
    ((CMenuManagerSession *)Manager)->StartSession(true, 0, 0);
    if (bTriesAgain) {
        ANSICHAR Address[129];
        ANSICHAR LocalAddress[129];
        if (GetMatchAddresses(Match, Address, LocalAddress)) {
            if (appStrcmp(appFromAnsi(Address), Settings.Address)) {
                FString Url = FString::Printf(L"prudp:/address=%s;port=%d", appFromAnsi(Address), Settings.Port);
                appStrncpy(Settings.GetUrl(), *Url, 512);
                appStrncpy(Settings.Address, appFromAnsi(Address), ARRAY_COUNT(Settings.Address));
            } else if (strlen(LocalAddress) > 0) {
                FString Url = FString::Printf(L"prudp:/address=%s;port=%d", appFromAnsi(LocalAddress), Settings.Port);
                appStrncpy(Settings.GetUrl(), *Url, 512);
                appStrncpy(Settings.Address, appFromAnsi(LocalAddress), ARRAY_COUNT(Settings.Address));
            }
        }
    }
    SetSessionListener(this);
    if (!JoinSession(&Settings)) {
        Manager->ShowMessage(0, L"", Localize(L"COMMON", L"JoinFailedMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1, 0,
                             L"", L"", 0, 0, 0);
        return false;
    }
    return true;
}

// CLobbyPage::OnSessionEvent: shows the page of the match, or tries once more to join it, the name is invented
void CLobbyPage::OnSessionEvent(INT Event)
{
    if (Event == SESSION_Joined) {
        RemoveSessionListener(this);
        if (IsInSession()) {
            bTriesAgain = false;
            ((UGameEngineSession *)Manager->GetEngine())->InitMultiplayerSession();
            ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
            bEndsSearch = false;
            RoomPage->Show(true);
        } else {
            ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
            if (bFailed) {
                if (Match)
                    LeaveOnlineMatch(Match, true);
            } else if (bTriesAgain) {
                if (Match)
                    LeaveOnlineMatch(Match, false);
                Manager->ShowMessage(0, L"",
                                     Localize(L"COMMON", L"JoinFailedMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2, 1,
                                     0, L"", L"", 0, 0, 0);
                bTriesAgain = false;
            } else {
                bTriesAgain = true;
                bProgressShown = true;
            }
        }
    }
}

// CLobbyPage::JoinSelected: joins the match that the player selected, the name is invented
void CLobbyPage::JoinSelected()
{
    INT Line = MatchList->selected;
    if (Line >= 0) {
        bTriesAgain = false;
        FFoundMatch *Found = Matches(Line);
        if (Found && Found->bPassword) {
            bEndsSearch = false;
            bAsksPassword = true;
            PasswordMatch = GetLineNumber(MatchList, Line);
            PasswordPage->Show(true);
        } else {
            ((CMenuManagerProgress *)Manager)
                ->ShowProgress(true, Localize(L"COMMON", L"JoiningMsg", L"Localization\\PreGameMenus", 0, 0, 1), 0);
            ListenToFriends(false);
            StopSearch();
            bProgressShown = true;
            JoinOnlineMatch(GetLineNumber(MatchList, Line), appToAnsi(L""));
        }
    }
}

// CLobbyPage::MatchRemoved: nobody can choose the match any more, the name is invented
void CLobbyPage::MatchRemoved(void *Context, INT InMatch)
{
    CLobbyPage *Page = (CLobbyPage *)Context;
    INT Count = Page->MatchList->GetLineCount();
    for (INT i = 0; Count > i; i++) {
        if (InMatch == GetLineNumber(Page->MatchList, i)) {
            if (Page->MatchList->selected == i)
                Page->MatchList->Select(-1, true, false);
            Page->MatchList->DisableLine(i);
            return;
        }
    }
}

// CLobbyPage::OnMouseDblClick: joins the match under the mouse, the name is invented
bool CLobbyPage::OnMouseDblClick(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (LobbyMatchList == Widget.GetId()) {
        JoinSelected();
        return true;
    }
    return false;
}

// CLobbyPage::UpdatePageText: tells which part of the matches the list shows, the name is invented
void CLobbyPage::UpdatePageText()
{
    FString Text;
    INT Index = (INT)floor(FirstMatch * PAGES_PER_MATCH) + 1;
    INT Count = appCeil(Matches.Num() * PAGES_PER_MATCH);
    if (Index < 1)
        Index = 1;
    if (Count < 1)
        Count = 1;
    Text = FString::Printf(L"%d / %d", Index, Count);
    PageText->SetText(*Text);
}

// CLobbyPage::ShowMatches: lists the matches from a given one on, the name is invented
void CLobbyPage::ShowMatches(INT First)
{
    if (First != FirstMatch) {
        FirstMatch = First;
        MatchList->Clear();
        INT End = Matches.Num() > First + MATCHES_PerPage ? First + MATCHES_PerPage : Matches.Num();
        for (INT i = First; End > i; i++) {
            INT Line = MatchList->AddLine(L"", (magma::Material *)0);
            FFoundMatch *Found = Matches(i);
            MatchList->SetCellMaterial(Line, 0, Found->bPassword ? KeyIcon : 0);
            MatchList->SetCellText(Line, 1, *Found->Name);
            MatchList->SetCellText(Line, 2, *GetModeName(Found->Mode, 0));
            MatchList->SetCellText(Line, 3, *GetMapTitle(Found->MapId, 0));
            if (Found->Ping < 124)
                MatchList->SetCellMaterial(Line, 4, GoodPing);
            else if (Found->Ping < 200)
                MatchList->SetCellMaterial(Line, 4, MediumPing);
            else
                MatchList->SetCellMaterial(Line, 4, BadPing);
            SetLineNumber(MatchList, Line, Found->Match);
            if (Found->State)
                MatchList->DisableLine(Line);
        }
        UpdatePageText();
    }
}
