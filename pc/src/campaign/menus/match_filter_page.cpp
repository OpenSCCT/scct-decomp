// match_filter_page.cpp -- the page on which the player says what matches he looks for
#include "match_filter_page.h"
#include "lobby_calls.h"
#include "match_settings.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../engine/engine.h"

extern "C" char *__cdecl strncat(char *Dest, const char *Source, unsigned int Count);

extern FString GChatUnavailableText;                // 0x1122da60

// Starts and ends the name in front of a message.
enum { CHAR_NameMark = 2 };

// The first group of the list is the lobby, the second one the friends.
enum { GROUP_Lobby, GROUP_Friends };

// CMatchFilterPage::CMatchFilterPage: the class is named after the widget P_OnlineQuickMatchFilter
CMatchFilterPage::CMatchFilterPage(CMenuManager *InManager)
    : CMenuPage(InManager), CConnectedPage(InManager), ChatInput(0), ChatWidget(0), SendButton(0), ChatText(0),
      ChatSliderWidget(0), ChatSlider(0), CatchAll(0), GroupButton(0), GroupWidget(0), GroupList(0), PlayerList(0),
      bChatEnabled(true), Lobby(0), bSearchAtOnce(true), bFilterChosen(false),
      OptionList(new CMatchOptionList(InManager))
{
}

// CMatchFilterPage::~CMatchFilterPage: the class is named after the widget P_OnlineQuickMatchFilter
CMatchFilterPage::~CMatchFilterPage()
{
    Close();
    delete OptionList;
}

// CMatchFilterPage::Close: the name is invented
bool CMatchFilterPage::Close()
{
    if (bOpened)
        CMenuPage::Close();
    return true;
}

// CMatchFilterPage::SetTexts: the keys are those of the localization files, the name is invented
void CMatchFilterPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"FilterMenu", L"FilterTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "A_pressbutton", L"FilterMenu", L"QuickMatchFilter", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Filter1", L"FilterMenu", L"FilterTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Search", L"FilterMenu", L"UseCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "Filter", L"FilterMenu", L"FilterTitle", L"Localization\\PreGame_PC", true);
    GChatUnavailableText = Localize(L"Chat", L"ChatUnavailable", L"Localization\\PreGame_PC", 0, 0, 1);
    GChatUnavailableText += L"\n";
}

// CMatchFilterPage::OnSetFocus: the text box takes all keys, the name is invented
bool CMatchFilterPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == FilterChatBox) {
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 0;
        return true;
    }
    return false;
}

// CMatchFilterPage::OnKillFocus: gives the keys back, the name is invented
bool CMatchFilterPage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == FilterChatBox) {
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CMatchFilterPage::OnPagePushed: closes the list of groups, the name is invented
bool CMatchFilterPage::OnPagePushed(magma::Page *InPage, magma::Page *Pushed)
{
    if (InPage->GetId() == Page->GetId()) {
        CatchAll->SetVisible(false);
        GroupWidget->SetVisible(false);
        return CMenuPage::OnPagePushed(InPage, Pushed);
    }
    return false;
}

// CMatchFilterPage::OnEscape: closes the list of groups, the name is invented
bool CMatchFilterPage::OnEscape(magma::Widget &Widget)
{
    CatchAll->SetVisible(false);
    GroupWidget->SetVisible(false);
    return CConnectedPage::OnEscape(Widget);
}

// CMatchFilterPage::Open: fills the menus of the players, the name is invented
bool CMatchFilterPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CMenuPage::Open(InPackage))
        return false;
    GroupWidget->SetVisible(false);
    CatchAll->SetVisible(false);
    AddMenuText(PlayerMenuTexts,
                FString(Localize(L"FriendsManagement", L"AddToFriend", L"Localization\\PreGame_PC", 0, 0, 1)));
    AddMenuText(PlayerMenuTexts,
                FString(Localize(L"FriendsManagement", L"AddToIgnore", L"Localization\\PreGame_PC", 0, 0, 1)));
    AddMenuText(FriendMenuTexts,
                FString(Localize(L"FriendsManagement", L"AddToIgnore", L"Localization\\PreGame_PC", 0, 0, 1)));
    AddMenuText(FriendMenuTexts,
                FString(Localize(L"FriendsManagement", L"RemoveFromFriend", L"Localization\\PreGame_PC", 0, 0, 1)));
    AddMenuText(FriendMenuTexts,
                FString(Localize(L"FRIENDSLIST", L"ActionSendMessage", L"Localization\\PreGameMenus", 0, 0, 1)));
    ChatText->hasLinks = true;
    ChatText->SetObserver(&NameStyle);
    OptionList->bOffersAll = true;
    bOpened = true;
    return bOpened;
}

// CMatchFilterPage::OnMouseUp: opens the menu of the player under the mouse, the name is invented
bool CMatchFilterPage::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Event.button == 2) {
        if (Widget.GetId() == FilterPlayerList) {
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

// CMatchFilterPage::AddPlayer: the name is invented
void CMatchFilterPage::AddPlayer(void *Context, const ANSICHAR *Name, INT InLobby)
{
    CMatchFilterPage *Page = (CMatchFilterPage *)Context;
    if (InLobby && InLobby == Page->Lobby) {
        INT Line = Page->PlayerList->AddLine(appFromAnsi(Name), (magma::Material *)0);
        if (!appStricmp(appFromAnsi(Name), GetAccountName()))
            Page->PlayerList->DisableLine(Line);
    }
}

// CMatchFilterPage::RemovePlayer: the name is invented
void CMatchFilterPage::RemovePlayer(void *Context, const ANSICHAR *Name, INT InLobby)
{
    CMatchFilterPage *Page = (CMatchFilterPage *)Context;
    if (InLobby && InLobby == Page->Lobby) {
        for (INT i = 0; i < Page->PlayerList->GetLineCount(); i++) {
            if (!appStrcmp(appFromUnicode(Page->PlayerList->GetLineText(i)), appFromAnsi(Name))) {
                Page->PlayerList->RemoveLine(i);
                return;
            }
        }
    }
}

// CMatchFilterPage::SetFriendState: adds the friend when the list does not have him yet, the name is invented
void CMatchFilterPage::SetFriendState(void *Context, const ANSICHAR *Name, INT State)
{
    CMatchFilterPage *Page = (CMatchFilterPage *)Context;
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

// CMatchFilterPage::OnPageDeactivated: empties the chat and stops the lists, the name is invented
bool CMatchFilterPage::OnPageDeactivated(magma::Page *InPage)
{
    ChatText->LeaveSlider(ChatSliderWidget);
    ChatInput->SetText(L"");
    SetPlayerAddedFunction(0, (PlayerFunction)0);
    SetPlayerRemovedFunction(0, (PlayerFunction)0);
    SetLobbyChatFunction(0, 0);
    return false;
}

// CMatchFilterPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CMatchFilterPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, FilterPage);
    if (!Page)
        return false;
    GroupButton = (magma::ButtonInst *)FindChild(Page, FilterGroupButton)->content;
    if (!GroupButton)
        return false;
    GroupWidget = FindChild(Page, FilterGroupList);
    if (!GroupWidget)
        return false;
    GroupList = (magma::List *)GroupWidget->content;
    if (!GroupList)
        return false;
    GroupList->AddLine(Localize(L"CoopCommon", L"PlayersCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                       (magma::Material *)GROUP_Lobby);
    GroupList->AddLine(Localize(L"CoopCommon", L"FriendsCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                       (magma::Material *)GROUP_Friends);
    PlayerList = (magma::List *)FindChild(Page, FilterPlayerList)->content;
    if (!PlayerList)
        return false;
    PlayerList->selectsFirst = false;
    ChatWidget = (magma::Widget *)FindChild(Page, FilterChatBox);
    if (!ChatWidget)
        return false;
    ChatInput = (CEditText *)ChatWidget->content;
    if (!ChatInput)
        return false;
    SendButton = (magma::Widget *)FindChild(Page, FilterSendButton);
    if (!SendButton)
        return false;
    magma::Area *ChatArea = FindArea(Package, FilterChatArea);
    if (!ChatArea)
        return false;
    magma::Child *ChatDisplay = FindChild(ChatArea, FilterChatBox);
    if (!ChatDisplay)
        return false;
    ChatText = (magma::Text *)ChatDisplay->content;
    if (!ChatText)
        return false;
    ChatText->SetText(L"");
    ChatSliderWidget = FindChild(Page, FilterChatSlider);
    if (!ChatSliderWidget)
        return false;
    ChatSlider = (magma::Slider *)ChatSliderWidget->content;
    if (!ChatSlider)
        return false;
    CatchAll = FindChild(Page, FilterCatchAllButton);
    if (!CatchAll)
        return false;
    return OptionList->FindWidgets(Page);
}

// CMatchFilterPage::AddChatText: adds a message below the others, the name is invented
void CMatchFilterPage::AddChatText(const TCHAR *Message)
{
    magma::WideString Text = ChatText->text.c_str();
    Text += Message;
    ChatText->SetText(Text.c_str());
}

// CMatchFilterPage::ShowGroup: the name is invented
void CMatchFilterPage::ShowGroup(bool bLobby)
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

// CMatchFilterPage::OnActivate: the name is invented
bool CMatchFilterPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (FilterSearchButton == Widget.GetId()) {
        FMatchSettings Settings;
        if (OptionList->Store(&Settings))
            SaveSearchFilter(Settings.Voice, Settings.Difficulty, Settings.MapId, Settings.Mode, Settings.Name);
        if (bSearchAtOnce)
            GMatchSearchWanted = true;
        else
            bFilterChosen = true;
        bHandled = true;
        Show(false);
    } else if (FilterSendButton == Widget.GetId() || FilterChatBox == Widget.GetId()) {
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
    } else if (FilterGroupButton == Widget.GetId()) {
        GroupWidget->SetVisible(!GroupWidget->visible);
        CatchAll->SetVisible(!CatchAll->visible);
    } else if (FilterGroupList == Widget.GetId()) {
        GroupWidget->SetVisible(false);
        CatchAll->SetVisible(false);
        ShowGroup(false);
    } else if (FilterCatchAllButton == Widget.GetId()) {
        CatchAll->SetVisible(false);
        GroupWidget->SetVisible(false);
    } else {
        bHandled = OptionList->OnActivate(Widget);
    }
    return bHandled;
}

// CMatchFilterPage::ReceiveChat: shows a message of another player, the name is invented
void CMatchFilterPage::ReceiveChat(void *Context, const ANSICHAR *Name, const ANSICHAR *Text)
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
    ((CMatchFilterPage *)Context)->AddChatText(*Message);
}

// CMatchFilterPage::OnPageTick: enables the chat while the player is in a lobby, the name is invented
bool CMatchFilterPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (CConnectedPage::OnPageTick(InPage, Seconds))
        return true;
    if (bChatEnabled && !IsInLobby())
        EnableChat(false);
    else if (!bChatEnabled && IsInLobby())
        EnableChat(true);
    return false;
}

// CMatchFilterPage::OnPageActivated: shows the last filter, the name is invented
bool CMatchFilterPage::OnPageActivated(magma::Page *InPage)
{
    if (!(Page->GetId() == InPage->GetId()))
        return false;
    if (bSearchAtOnce)
        SetWidgetText(Page, "Filter", L"FilterMenu", L"QuickMatchFilter", L"Localization\\PreGame_PC", true);
    else
        SetWidgetText(Page, "Filter", L"FilterMenu", L"FilterTitle", L"Localization\\PreGame_PC", true);
    INT unk_2;
    INT unk_3;
    ANSICHAR LobbyName[32];
    GetLobby(&Lobby, &unk_2, &unk_3, LobbyName);
    SetLobbyChatFunction(this, ReceiveChat);
    ChatText->SetSlider(ChatSliderWidget);
    ChatSlider->SetWholeValue(ChatSlider->rangeMax);
    ShowGroup(true);
    if (CConnectedPage::OnPageActivated(InPage))
        return true;
    FMatchSettings Settings;
    TCHAR *Name = Settings.Name;
    LoadSearchFilter(&Settings.Voice, &Settings.Difficulty, &Settings.MapId, &Settings.Mode, &Name);
    OptionList->Load(&Settings);
    return false;
}
