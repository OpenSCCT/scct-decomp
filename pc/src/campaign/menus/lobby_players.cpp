// lobby_players.cpp -- the players and the chat on the page of the lobby
#include "lobby_page.h"
#include "lobby_calls.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../math/core_math.h"

extern "C" char *__cdecl strncat(char *Dest, const char *Source, unsigned int Count);

// Starts and ends the name in front of a message.
enum { CHAR_NameMark = 2 };

// The first group of the list is the lobby, the second one the friends.
enum { GROUP_Lobby, GROUP_Friends };

// CLobbyPage::OnMouseUp: opens the menu of the player under the mouse, the name is invented
bool CLobbyPage::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Event.button == 2) {
        if (Widget.GetId() == LobbyPlayerList) {
            INT Line = PlayerList->selected;
            INT Hovered = PlayerList->FindPart(Event.position);
            if (Hovered >= 0 && Line != Hovered) {
                if (PlayerList->IsLineDisabled(Hovered))
                    return true;
                Line = Hovered;
            }
            if (Line == -1)
                return true;
            if (GetLineNumber(GroupList, GroupList->selected) == GROUP_Lobby) {
                DWORD EnabledLines =
                    ((CMenuManagerPlayers *)Manager)->GetFriends()->HasFriend(PlayerList->GetLineText(Line))
                        ? CPlayerMenu::LINES_Ignore
                        : CPlayerMenu::LINES_All;
                PlayerMenu.List = PlayerList;
                PlayerMenu.Manager = Manager;
                ((CMenuManagerPlayers *)Manager)->OpenMenu(PlayerMenuTexts, &PlayerMenu, 0, EnabledLines);
            } else {
                DWORD EnabledLines = 0;
                switch (GetLineNumber(PlayerList, Line)) {
                case FRIEND_Offline:
                    EnabledLines = CFriendMenu::LINES_All;
                    break;
                case FRIEND_Online:
                    EnabledLines = CFriendMenu::LINES_NoMessage;
                    break;
                case FRIEND_Playing:
                    EnabledLines = CFriendMenu::LINES_NoMessage;
                    break;
                }
                FriendMenu.List = PlayerList;
                FriendMenu.Manager = Manager;
                ((CMenuManagerPlayers *)Manager)->OpenMenu(FriendMenuTexts, &FriendMenu, 0, EnabledLines);
            }
            return true;
        }
    }
    return false;
}

// CLobbyPage::AddPlayer: the name is invented
void CLobbyPage::AddPlayer(void *Context, const ANSICHAR *Name, INT InLobby)
{
    CLobbyPage *Page = (CLobbyPage *)Context;
    if (InLobby && InLobby == Page->Lobby) {
        INT Line = Page->PlayerList->AddLine(appFromAnsi(Name), (magma::Material *)0);
        if (!appStricmp(appFromAnsi(Name), GetAccountName()))
            Page->PlayerList->DisableLine(Line);
    }
}

// CLobbyPage::RemovePlayer: the name is invented
void CLobbyPage::RemovePlayer(void *Context, const ANSICHAR *Name, INT InLobby)
{
    CLobbyPage *Page = (CLobbyPage *)Context;
    if (InLobby && InLobby == Page->Lobby) {
        for (INT i = 0; i < Page->PlayerList->GetLineCount(); i++) {
            if (!appStrcmp(appFromUnicode(Page->PlayerList->GetLineText(i)), appFromAnsi(Name))) {
                Page->PlayerList->RemoveLine(i);
                return;
            }
        }
    }
}

// CLobbyPage::SetFriendState: adds the friend when the list does not have him yet, the name is invented
void CLobbyPage::SetFriendState(void *Context, const ANSICHAR *Name, INT State)
{
    CLobbyPage *Page = (CLobbyPage *)Context;
    INT Line = -1;
    INT Count = Page->PlayerList->GetLineCount();
    for (INT i = 0; Count > i; i++) {
        if (!appStrcmp(Page->PlayerList->GetLineText(i), appFromAnsi(Name))) {
            Line = i;
            break;
        }
    }
    if (Line == -1)
        Line = Page->PlayerList->AddLine(appFromAnsi(Name), (magma::Material *)0);
    switch (State) {
    case FRIEND_Offline:
        Page->PlayerList->SetLineTimeOffset(Line, 0);
        break;
    case FRIEND_Online:
        Page->PlayerList->SetLineTimeOffset(Line, 5);
        break;
    case FRIEND_Playing:
        Page->PlayerList->SetLineTimeOffset(Line, 10);
        break;
    }
    SetLineNumber(Page->PlayerList, Line, State);
}

// CLobbyPage::AddChatText: adds a message below the others, the name is invented
void CLobbyPage::AddChatText(const TCHAR *Message)
{
    magma::WideString Text = ChatText->text.c_str();
    Text += Message;
    ChatText->SetText(Text.c_str());
}

// CLobbyPage::ShowGroup: the name is invented
void CLobbyPage::ShowGroup(bool bLobby)
{
    INT Line = GroupList->selected;
    GroupButton->SetDefaultText(GroupList->GetLineText(Line));
    PlayerList->Clear();
    PlayerList->Select(-1, false, false);
    if (GetLineNumber(GroupList, Line) != GROUP_Lobby && !bLobby) {
        SetPlayerAddedFunction(0, (PlayerFunction)0);
        SetPlayerRemovedFunction(0, (PlayerFunction)0);
        ((CMenuManagerPlayers *)Manager)->GetFriends()->SetFriendFunction(this, SetFriendState);
    } else {
        ((CMenuManagerPlayers *)Manager)->GetFriends()->SetFriendFunction(0, 0);
        SetPlayerAddedFunction(this, AddPlayer);
        SetPlayerRemovedFunction(this, RemovePlayer);
        RequestPlayers();
    }
}

// CLobbyPage::OnActivate: the name is invented
bool CLobbyPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (LobbyCreateButton == Widget.GetId()) {
        CreateMatch();
        bHandled = true;
    } else if (LobbyJoinButton == Widget.GetId()) {
        JoinSelected();
        bHandled = true;
    } else if (LobbyFilterButton == Widget.GetId()) {
        ListenToFriends(false);
        FilterPage->bSearchAtOnce = false;
        FilterPage->Show(true);
    } else if (LobbyRefreshButton == Widget.GetId()) {
        MatchList->Clear();
        SearchDelay = 0;
        RefreshDelay = 3;
        RefreshButton->SetEnabled(false);
        Matches.ArrayNum = 0;
        SetMatchFoundFunction(0, 0);
        SetMatchRemovedFunction(0, 0);
        SetMatchFoundFunction(this, MatchFound);
        SetMatchRemovedFunction(this, MatchRemoved);
        bHandled = true;
    } else if (LobbyBackwardButton == Widget.GetId()) {
        ShowMatches(Max(0, FirstMatch - MATCHES_PerPage));
        bHandled = true;
    } else if (LobbyForwardButton == Widget.GetId()) {
        ShowMatches(Matches.Num() < FirstMatch + MATCHES_PerPage ? FirstMatch : FirstMatch + MATCHES_PerPage);
        bHandled = true;
    } else if (LobbySendButton == Widget.GetId() || LobbyChatBox == Widget.GetId()) {
        if (IsInLobby() && appStrlen(ChatInput->GetText().c_str()) > 0) {
            ANSICHAR Line[36];
            appMemzero(Line, sizeof(Line));
            Line[0] = CHAR_NameMark;
            strncat(Line + 1, appToAnsi(GetAccountName()), 32);
            strncat(Line + 1, ":", 1);
            INT Length = appStrlen(GetAccountName());
            if (Length > 32)
                Length = 32;
            Line[Length + 2] = CHAR_NameMark;
            FString Message(L"");
            Message += appFromAnsi(Line);
            Message += ChatInput->GetText().c_str();
            Message += L"\n";
            if (appStrlen(*Message) > 0) {
                AddChatText(*Message);
                SendLobbyChat(appToAnsi(ChatInput->GetText().c_str()));
                ChatInput->SetText(L"");
                Page->SetFocused(ChatWidget);
            }
        }
        bHandled = true;
    } else if (LobbyCancelSearchButton == Widget.GetId()) {
        StopSearch();
        bHandled = true;
    } else if (LobbyGroupButton == Widget.GetId()) {
        GroupWidget->SetVisible(!GroupWidget->visible);
        CatchAll->SetVisible(!CatchAll->visible);
    } else if (LobbyGroupList == Widget.GetId()) {
        GroupWidget->SetVisible(false);
        CatchAll->SetVisible(false);
        ShowGroup(false);
    } else if (LobbyCatchAllButton == Widget.GetId()) {
        CatchAll->SetVisible(false);
        GroupWidget->SetVisible(false);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CLobbyPage::ReceiveChat: shows a message of another player, the name is invented
void CLobbyPage::ReceiveChat(void *Context, const ANSICHAR *Name, const ANSICHAR *Text)
{
    ANSICHAR Line[36];
    appMemzero(Line, sizeof(Line));
    Line[0] = CHAR_NameMark;
    strncat(Line + 1, Name, 32);
    strncat(Line + 1, ":", 1);
    INT Length = strlen(Name);
    if (Length > 32)
        Length = 32;
    Line[Length + 2] = CHAR_NameMark;
    FString Message(L"");
    Message += appFromAnsi(Line);
    Message += appFromAnsi(Text);
    Message += L"\n";
    ((CLobbyPage *)Context)->AddChatText(*Message);
}
