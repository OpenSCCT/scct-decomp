// friends_page.cpp -- the page with the lists of players, friends and ignored players
#include "friends_page.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"

const TCHAR *GetPlayerName();                       // 0x1a42a0

// CFriendsPage::CFriendsPage: the class is named after the widget P_FriendsManagement
CFriendsPage::CFriendsPage(CMenuManager *InManager)
    : CMenuPage(InManager), CConnectedPage(InManager), PlayerList(0), IgnoredList(0), FriendList(0),
      IgnoreButton(0), AddButton(0), RemoveButton(0), StopButton(0)
{
}

// CFriendsPage::~CFriendsPage: the class is named after the widget P_FriendsManagement
CFriendsPage::~CFriendsPage()
{
    Close();
}

// CFriendsPage::Open: fills the menus of the players, the name is invented
bool CFriendsPage::Open(magma::Package *InPackage)
{
    if (!bOpened) {
        if (!CMenuPage::Open(InPackage))
            return false;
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
        AddMenuText(IgnoredMenuTexts,
                    FString(Localize(L"FriendsManagement", L"RemoveFromIgnore", L"Localization\\PreGame_PC", 0, 0, 1)));
        bOpened = true;
    }
    return true;
}

// CFriendsPage::Close: the name is invented
bool CFriendsPage::Close()
{
    if (bOpened)
        CMenuPage::Close();
    return true;
}

// CFriendsPage::SetTexts: the keys are those of the localization files, the name is invented
void CFriendsPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"FriendsManagement", L"FriendsManagementTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Black", L"FriendsManagement", L"HeaderIgnore", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Players", L"FriendsManagement", L"HeaderPlayers", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Friends", L"FriendsManagement", L"HeaderFriends", L"Localization\\PreGame_PC", true);
}

// CFriendsPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CFriendsPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, FriendsPage);
    if (!Page)
        return false;
    PlayerList = (magma::List *)FindChild(Page, FriendsPagePlayerList)->content;
    if (!PlayerList)
        return false;
    IgnoredList = (magma::List *)FindChild(Page, FriendsPageIgnoredList)->content;
    if (!IgnoredList)
        return false;
    FriendList = (magma::List *)FindChild(Page, FriendsPageFriendList)->content;
    if (!FriendList)
        return false;
    IgnoreButton = (magma::Widget *)FindChild(Page, IgnorePlayerButton);
    if (!IgnoreButton)
        return false;
    AddButton = (magma::Widget *)FindChild(Page, AddFriendButton);
    if (!AddButton)
        return false;
    RemoveButton = (magma::Widget *)FindChild(Page, RemoveFriendButton);
    if (!RemoveButton)
        return false;
    StopButton = (magma::Widget *)FindChild(Page, StopIgnoringButton);
    if (!StopButton)
        return false;
    return true;
}

// CFriendsPage::EnableButtons: the name is invented
void CFriendsPage::EnableButtons(INT PlayerList)
{
    switch (PlayerList) {
    case LIST_Players:
        IgnoreButton->SetEnabled(true);
        AddButton->SetEnabled(true);
        RemoveButton->SetEnabled(false);
        StopButton->SetEnabled(false);
        break;
    case LIST_Friends:
        IgnoreButton->SetEnabled(false);
        AddButton->SetEnabled(false);
        RemoveButton->SetEnabled(true);
        StopButton->SetEnabled(false);
        break;
    case LIST_Ignored:
        IgnoreButton->SetEnabled(false);
        AddButton->SetEnabled(false);
        RemoveButton->SetEnabled(false);
        StopButton->SetEnabled(true);
        break;
    }
}

// CFriendsPage::AddPlayer: the name is invented
void CFriendsPage::AddPlayer(void *Context, const ANSICHAR *Name)
{
    CFriendsPage *Page = (CFriendsPage *)Context;
    INT Count = Page->PlayerList->GetLineCount();
    for (INT i = 0; i < Count; i++) {
        if (!appStricmp(appFromAnsi(Name), Page->PlayerList->GetLineText(i)))
            return;
    }
    INT Line = Page->PlayerList->AddLine(appFromAnsi(Name), (magma::Material *)0);
    if (!appStricmp(appFromAnsi(Name), GetPlayerName()))
        Page->PlayerList->DisableLine(Line);
}

// CFriendsPage::RemovePlayer: the name is invented
void CFriendsPage::RemovePlayer(void *Context, const ANSICHAR *Name)
{
    CFriendsPage *Page = (CFriendsPage *)Context;
    for (INT i = 0; i < Page->PlayerList->GetLineCount(); i++) {
        if (!appStrcmp(appFromUnicode(Page->PlayerList->GetLineText(i)), appFromAnsi(Name))) {
            Page->PlayerList->RemoveLine(i);
            return;
        }
    }
}

// CFriendsPage::SetFriendState: adds the friend when the list does not have him yet, the name is invented
void CFriendsPage::SetFriendState(void *Context, const ANSICHAR *Name, INT State)
{
    CFriendsPage *Page = (CFriendsPage *)Context;
    INT Line = -1;
    INT Count = Page->FriendList->GetLineCount();
    for (INT i = 0; Count > i; i++) {
        if (!appStrcmp(Page->FriendList->GetLineText(i), appFromAnsi(Name))) {
            Line = i;
            break;
        }
    }
    if (Line == -1)
        Line = Page->FriendList->AddLine(appFromAnsi(Name), (magma::Material *)0);
    switch (State) {
    case FRIEND_Offline:
        Page->FriendList->SetLineTimeOffset(Line, 0);
        break;
    case FRIEND_Online:
        Page->FriendList->SetLineTimeOffset(Line, 5);
        break;
    case FRIEND_Playing:
        Page->FriendList->SetLineTimeOffset(Line, 10);
        break;
    }
    SetLineNumber(Page->FriendList, Line, State);
}

// CFriendsPage::AddIgnoredPlayer: the name is invented
void CFriendsPage::AddIgnoredPlayer(void *Context, const ANSICHAR *Name)
{
    CFriendsPage *Page = (CFriendsPage *)Context;
    INT Count = Page->IgnoredList->GetLineCount();
    for (INT i = 0; Count > i; i++) {
        if (!appStrcmp(Page->IgnoredList->GetLineText(i), appFromAnsi(Name)))
            return;
    }
    Page->IgnoredList->AddLine(appFromAnsi(Name), (magma::Material *)0);
}

// CFriendsPage::OnMouseUp: opens the menu of the player under the mouse, the name is invented
bool CFriendsPage::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Event.button == 1) {
        if (Widget.GetId() == FriendsPagePlayerList)
            EnableButtons(LIST_Players);
        else if (Widget.GetId() == FriendsPageFriendList)
            EnableButtons(LIST_Friends);
        else if (Widget.GetId() == FriendsPageIgnoredList)
            EnableButtons(LIST_Ignored);
        return true;
    }
    if (Event.button == 2 && (Widget.GetId() == FriendsPagePlayerList || Widget.GetId() == FriendsPageFriendList ||
                              Widget.GetId() == FriendsPageIgnoredList)) {
        magma::List *List = (magma::List *)((magma::Child &)Widget).content;
        INT Line = List->selected;
        INT Hovered = List->FindPart(Event.position);
        if (Hovered >= 0 && Line != Hovered) {
            if (List->IsLineDisabled(Hovered))
                return true;
            Line = Hovered;
        }
        if (Line == -1)
            return true;
        if (Widget.GetId() == FriendsPagePlayerList) {
            EnableButtons(LIST_Players);
            DWORD EnabledLines = ((CMenuManagerPlayers *)Manager)->GetFriends()->IsFriend(List->GetLineText(Line))
                                     ? CPlayerMenu::LINES_Ignore
                                     : CPlayerMenu::LINES_All;
            PlayerMenu.List = List;
            PlayerMenu.Manager = Manager;
            ((CMenuManagerPlayers *)Manager)->OpenMenu(PlayerMenuTexts, &PlayerMenu, 0, EnabledLines);
        } else if (Widget.GetId() == FriendsPageFriendList) {
            EnableButtons(LIST_Friends);
            DWORD EnabledLines = 0;
            switch (GetLineNumber(List, Line)) {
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
            FriendMenu.List = List;
            FriendMenu.Manager = Manager;
            ((CMenuManagerPlayers *)Manager)->OpenMenu(FriendMenuTexts, &FriendMenu, 0, EnabledLines);
        } else if (Widget.GetId() == FriendsPageIgnoredList) {
            EnableButtons(LIST_Ignored);
            IgnoredMenu.List = List;
            IgnoredMenu.Manager = Manager;
            ((CMenuManagerPlayers *)Manager)->OpenMenu(IgnoredMenuTexts, &IgnoredMenu, 0, 0xffffffff);
        }
        return true;
    }
    return false;
}

// CFriendsPage::OnPageActivated: asks the online service for the lists, the name is invented
bool CFriendsPage::OnPageActivated(magma::Page *InPage)
{
    if (CConnectedPage::OnPageActivated(InPage))
        return true;
    IgnoredList->Clear();
    PlayerList->Clear();
    FriendList->Clear();
    IgnoreButton->SetEnabled(false);
    AddButton->SetEnabled(false);
    RemoveButton->SetEnabled(false);
    StopButton->SetEnabled(false);
    SetPlayerAddedFunction(this, AddPlayer);
    SetPlayerRemovedFunction(this, RemovePlayer);
    ((CMenuManagerPlayers *)Manager)->GetFriends()->SetFriendFunction(this, SetFriendState);
    SetIgnoredPlayerFunction(this, AddIgnoredPlayer);
    RequestPlayers();
    RequestIgnoredPlayers();
    return false;
}

// CFriendsPage::OnPageDeactivated: the name is invented
bool CFriendsPage::OnPageDeactivated(magma::Page *InPage)
{
    SetPlayerAddedFunction(0, (PlayerFunction)0);
    SetPlayerRemovedFunction(0, (PlayerFunction)0);
    ((CMenuManagerPlayers *)Manager)->GetFriends()->SetFriendFunction(0, 0);
    SetIgnoredPlayerFunction(0, 0);
    return false;
}
