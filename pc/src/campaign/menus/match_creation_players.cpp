// match_creation_players.cpp -- the players, the chat and the match on the page of a new match
#include "match_creation_page.h"
#include "lobby_calls.h"
#include "match_calls.h"
#include "room_calls.h"
#include "session_calls.h"
#include "session_listener.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

extern "C" char *__cdecl strncat(char *Dest, const char *Source, unsigned int Count);

UBOOL HostSession(const FMatchSettings *Settings);              // 0x60af0
void SetSessionOpen(BYTE bOpen);                                // 0x5b9a0, a guess
bool CreateOnlineMatch(const TCHAR *Name, const TCHAR *Password, const FMatchSettings *Settings);   // 0x1a44f0
extern INT GCreateDelay;                            // 0x111c2324
extern bool GUseSessionSwitches;

// Starts and ends the name in front of a message.
enum { CHAR_NameMark = 2 };

// The first group of the list is the lobby, the second one the friends.
enum { GROUP_Lobby, GROUP_Friends };

// CMatchCreationPage::ListenToFriends: whether the messages of friends come to the screen, the name is invented
void CMatchCreationPage::ListenToFriends(bool bListen)
{
    bListens = bListen;
    ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Listen(bListen);
}

// CMatchCreationPage::OnMouseUp: opens the menu of the player under the mouse, the name is invented
bool CMatchCreationPage::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Event.button == 2) {
        if (Widget.GetId() == CreateOnlinePlayerList) {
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

// CMatchCreationPage::AddPlayer: the name is invented
void CMatchCreationPage::AddPlayer(void *Context, const ANSICHAR *Name, INT InLobby)
{
    CMatchCreationPage *Page = (CMatchCreationPage *)Context;
    if (InLobby && InLobby == Page->Lobby) {
        INT Line = Page->PlayerList->AddLine(appFromAnsi(Name), (magma::Material *)0);
        if (!appStricmp(appFromAnsi(Name), GetAccountName()))
            Page->PlayerList->DisableLine(Line);
    }
}

// CMatchCreationPage::RemovePlayer: the name is invented
void CMatchCreationPage::RemovePlayer(void *Context, const ANSICHAR *Name, INT InLobby)
{
    CMatchCreationPage *Page = (CMatchCreationPage *)Context;
    if (InLobby && InLobby == Page->Lobby) {
        for (INT i = 0; i < Page->PlayerList->GetLineCount(); i++) {
            if (!appStrcmp(appFromUnicode(Page->PlayerList->GetLineText(i)), appFromAnsi(Name))) {
                Page->PlayerList->RemoveLine(i);
                return;
            }
        }
    }
}

// CMatchCreationPage::SetFriendState: adds the friend when the list does not have him yet, the name is invented
void CMatchCreationPage::SetFriendState(void *Context, const ANSICHAR *Name, INT State)
{
    CMatchCreationPage *Page = (CMatchCreationPage *)Context;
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

// CMatchCreationPage::AddChatText: adds a message below the others, the name is invented
void CMatchCreationPage::AddChatText(const TCHAR *Message)
{
    magma::WideString Text = ChatText->text.c_str();
    Text += Message;
    ChatText->SetText(Text.c_str());
}

// CMatchCreationPage::ReceiveChat: shows a message of another player, the name is invented
void CMatchCreationPage::ReceiveChat(void *Context, const ANSICHAR *Name, const ANSICHAR *Text)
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
    ((CMatchCreationPage *)Context)->AddChatText(*Message);
}

// CMatchCreationPage::ShowGroup: the name is invented
void CMatchCreationPage::ShowGroup(bool bLobby)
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

// CMatchCreationPage::OnPageActivated: the program may be started to make a match at once, the name is invented
bool CMatchCreationPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == CreateOnlinePage) {
        INT unk_2;
        INT unk_3;
        ANSICHAR LobbyName[32];
        GetLobby(&Lobby, &unk_2, &unk_3, LobbyName);
        if (CConnectedPage::OnPageActivated(InPage))
            return true;
        ChatText->SetSlider(ChatSliderWidget);
        ChatText->hasLinks = true;
        ChatText->SetObserver(&NameStyle);
        ChatSlider->SetWholeValue(ChatSlider->rangeMax);
        ShowGroup(true);
        SetLobbyChatFunction(this, ReceiveChat);
        if (((CPreGameMenuManager *)Manager)->IsHostRequested()) {
            Manager->GetEngine()->netRole = NETROLE_Host;
            ((CMenuManagerSession *)Manager)->StartSession(true, 0, 0);
            FString Text = Localize(L"MatchOperation", L"CreatingMsg", L"Localization\\PreGame_PC", 0, 0, 1);
            ((CMenuManagerProgress *)Manager)->ShowProgress(true, *Text, 0);
            Delay = GCreateDelay;
            FMatchSettings Defaults;
            appStrcpy(Defaults.Name, GetAccountName());
            OptionList->Load(&Defaults);
            OptionList->Store(&Settings);
            Match = 0;
            GUseSessionSwitches = false;
        } else {
            ((CPreGameMenuManager *)Manager)->IsConnectRequested(0);
        }
    }
    return false;
}

// CMatchCreationPage::OnActivate: the name is invented
bool CMatchCreationPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (CreateOnlineButton == Widget.GetId()) {
        Manager->GetEngine()->netRole = NETROLE_Host;
        ((CMenuManagerSession *)Manager)->StartSession(true, 0, 0);
        FString Text = Localize(L"MatchOperation", L"CreatingMsg", L"Localization\\PreGame_PC", 0, 0, 1);
        ((CMenuManagerProgress *)Manager)->ShowProgress(true, *Text, 0);
        Delay = GCreateDelay;
        OptionList->Store(&Settings);
        Match = 0;
        bHandled = true;
    } else if (CreateOnlineSendButton == Widget.GetId() || CreateOnlineChatBox == Widget.GetId()) {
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
    } else if (CreateOnlineGroupButton == Widget.GetId()) {
        GroupWidget->SetVisible(!GroupWidget->visible);
        CatchAll->SetVisible(!CatchAll->visible);
    } else if (CreateOnlineGroupList == Widget.GetId()) {
        GroupWidget->SetVisible(false);
        CatchAll->SetVisible(false);
        ShowGroup(false);
    } else if (CreateOnlineCatchAllButton == Widget.GetId()) {
        CatchAll->SetVisible(false);
        GroupWidget->SetVisible(false);
    } else {
        bHandled = OptionList->OnActivate(Widget);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CMatchCreationPage::OnPageTick: makes the match and goes to the room, the name is invented
bool CMatchCreationPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (CConnectedPage::OnPageTick(InPage, Seconds))
        return true;
    if (bChatEnabled && !IsInLobby())
        EnableChat(false);
    else if (!bChatEnabled && IsInLobby())
        EnableChat(true);
    if (!bListens)
        ListenToFriends(true);
    FOnlineError Error;
    if (GetOnlineError(&Error)) {
        if (IsInSession())
            ((UGameEngineSession *)Manager->GetEngine())->EndMultiplayerSession(0, 1);
        INT Message = MESSAGE_Failed;
        if (Error.Source == ERRORSOURCE_Service && Error.Number == ERROR_Disconnected) {
            DisconnectOnlineService();
            GOnlineServiceLost = true;
            Message = MESSAGE_ServiceLost;
        }
        TCHAR Text[256] = { 0 };
        GetOnlineErrorText(Error.Source, Error.Number, Text);
        Manager->ShowMessage(Message,
                             Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1), Text,
                             2, 0, this, L"", L"", 0, 0, 0);
        ClearOnlineError();
        return false;
    }
    if (OptionList->bStored == 1) {
        if (Delay > 0) {
            Delay--;
            return false;
        }
        Settings.bOnline = 1;
        if (HostSession(&Settings)) {
            SetSessionOpen(true);
            ((UGameEngineSession *)Manager->GetEngine())->InitMultiplayerSession();
            ANSICHAR Address[129];
            INT Port = 0;
            if (GetNewHostAddress(Address, &Port))
                SetHostAddress(Address, &Port);
            GetMatchSettings(&Settings);
            CreateOnlineMatch(Settings.Name, Settings.Password, &Settings);
        } else {
            Manager->ShowMessage(
                MESSAGE_CreateFailed,
                Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                Localize(L"CREATEMATCH", L"CreateFailedMsg", L"Localization\\PreGameMenus", 0, 0, 1), 2, 0, this,
                L"", L"", 0, 0, 0);
        }
        OptionList->bStored = 0;
        return false;
    }
    ANSICHAR MatchName[33] = { 0 };
    ANSICHAR *Name = MatchName;
    INT PlayerCount = 0;
    FMatchSettings Joined;
    INT MatchLobby = 0;
    if (!Match && GetJoinedMatch(&Match, &MatchLobby, &PlayerCount, &Name, &Joined)) {
        ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
        Show(false);
        RoomPage->Show(true);
    }
    return false;
}
