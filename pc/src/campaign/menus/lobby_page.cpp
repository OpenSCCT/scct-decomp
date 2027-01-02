// lobby_page.cpp -- the page with the matches, the players and the chat of a lobby
#include "lobby_page.h"
#include "lobby_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// The first group of the list is the lobby, the second one the friends.
enum { GROUP_Lobby, GROUP_Friends };

// CLobbyPage::CLobbyPage: the class is named after the widget P_LobbyOnline
CLobbyPage::CLobbyPage(CMenuManager *InManager)
    : CMenuPage(InManager), CConnectedPage(InManager), MatchList(0), CatchAll(0), GroupButton(0), RefreshButton(0),
      GroupWidget(0), GroupList(0), PlayerList(0), PageText(0), CancelSearchButton(0), SearchArea(0), ChatInput(0),
      ChatWidget(0), SendButton(0), ChatText(0), ChatSliderWidget(0), ChatSlider(0),
      CreationPage(new(L"Menus") CMatchCreationPage(InManager)), RoomPage(new(L"Menus") CRoomOnlinePage(InManager)),
      FilterPage(0), Match(0), Lobby(0), MatchLobby(0), SearchDelay(0), RefreshDelay(0),
      bEndsSearch(true), bChatEnabled(true), bListens(true), bShowsSearch(true), bCreatesMatch(false),
      bProgressShown(false), Search(SEARCH_None), BlinkTime(0), GoodPing(0), MediumPing(0), BadPing(0), KeyIcon(0),
      PasswordPage(new(L"Menus") CServerPasswordPage(InManager)), bTriesAgain(false), bFailed(false),
      bAsksPassword(false), PasswordMatch(0)
{
}

// CLobbyPage::~CLobbyPage: the class is named after the widget P_LobbyOnline
CLobbyPage::~CLobbyPage()
{
    Close();
    if (CreationPage) {
        delete CreationPage;
        CreationPage = 0;
    }
    if (RoomPage) {
        delete RoomPage;
        RoomPage = 0;
    }
    if (PasswordPage) {
        delete PasswordPage;
        PasswordPage = 0;
    }
}

// CLobbyPage::Close: closes its own pages as well, the name is invented
bool CLobbyPage::Close()
{
    if (bOpened) {
        CreationPage->Close();
        RoomPage->Close();
        PasswordPage->Close();
        CMenuPage::Close();
    }
    return true;
}

// CLobbyPage::Show: the name is invented
void CLobbyPage::Show(bool bShow)
{
    if (bProgressShown && !bShow)
        ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
    CMenuPage::Show(bShow);
}

// CLobbyPage::OnMessageAccepted: the name is invented
void CLobbyPage::OnMessageAccepted(INT Message)
{
    CConnectedPage::OnMessageAccepted(Message);
    if (Message == MESSAGE_Failed || Message == MESSAGE_ServiceLost) {
        if (Message == MESSAGE_ServiceLost)
            LeaveLobby();
        bFailed = false;
        bProgressShown = false;
    }
}

// CLobbyPage::OnSetFocus: the text box takes all keys, the name is invented
bool CLobbyPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == LobbyChatBox) {
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 0;
        return true;
    }
    return false;
}

// CLobbyPage::OnKillFocus: gives the keys back, the name is invented
bool CLobbyPage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == LobbyChatBox) {
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CLobbyPage::OnPagePushed: closes the list of groups, the name is invented
bool CLobbyPage::OnPagePushed(magma::Page *InPage, magma::Page *Pushed)
{
    if (InPage->GetId() == Page->GetId()) {
        CatchAll->SetVisible(false);
        GroupWidget->SetVisible(false);
        return CMenuPage::OnPagePushed(InPage, Pushed);
    }
    return false;
}

// CLobbyPage::OnEscape: closes the list of groups, the name is invented
bool CLobbyPage::OnEscape(magma::Widget &Widget)
{
    CatchAll->SetVisible(false);
    GroupWidget->SetVisible(false);
    return CConnectedPage::OnEscape(Widget);
}

// CLobbyPage::SetTexts: the keys are those of the localization files, the name is invented
void CLobbyPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MatchList", L"MatchListTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Name", L"CoopCommon", L"MatchNameCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_GameMode", L"CoopCommon", L"MatchModeCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Map", L"CoopCommon", L"MatchMapCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_PING", L"CoopCommon", L"PingCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Join", L"MatchOperation", L"JoinShortCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Refresh", L"MatchList", L"RefreshCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Create", L"MatchOperation", L"CreateShortCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Filter", L"MatchList", L"FilterCaption", L"Localization\\PreGame_PC", true);
    GLobbyChatUnavailableText = Localize(L"Chat", L"ChatUnavailable", L"Localization\\PreGame_PC", 0, 0, 1);
    GLobbyChatUnavailableText += L"\n";
    GSearchText = Localize(L"MatchOperation", L"QuickMatchSearchMsg", L"Localization\\PreGame_PC", 0, 0, 1);
    GSearchCancelText = Localize(L"MatchOperation", L"QuickMatchSearchMsgCancel", L"Localization\\PreGame_PC", 0, 0, 1);
}

// CLobbyPage::Open: opens its own pages and fills the menus of the players, the name is invented
bool CLobbyPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CMenuPage::Open(InPackage))
        return false;
    if (!CreationPage->Open(InPackage))
        return false;
    if (!RoomPage->Open(InPackage))
        return false;
    if (!PasswordPage->Open(InPackage))
        return false;
    GroupWidget->SetVisible(false);
    CatchAll->SetVisible(false);
    PlayerMenuTexts.AddItem(
        FString(Localize(L"FriendsManagement", L"AddToFriend", L"Localization\\PreGame_PC", 0, 0, 1)));
    PlayerMenuTexts.AddItem(
        FString(Localize(L"FriendsManagement", L"AddToIgnore", L"Localization\\PreGame_PC", 0, 0, 1)));
    FriendMenuTexts.AddItem(
        FString(Localize(L"FriendsManagement", L"AddToIgnore", L"Localization\\PreGame_PC", 0, 0, 1)));
    FriendMenuTexts.AddItem(
        FString(Localize(L"FriendsManagement", L"RemoveFromFriend", L"Localization\\PreGame_PC", 0, 0, 1)));
    FriendMenuTexts.AddItem(
        FString(Localize(L"FRIENDSLIST", L"ActionSendMessage", L"Localization\\PreGameMenus", 0, 0, 1)));
    ChatText->hasLinks = true;
    ChatText->SetObserver(&NameStyle);
    bOpened = true;
    return true;
}

// CLobbyPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CLobbyPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, LobbyPage);
    if (!Page)
        return false;
    MatchList = (magma::List *)FindChild(Page, LobbyMatchList)->content;
    if (!MatchList)
        return false;
    MatchList->selectsFirst = false;
    MatchList->Clear();
    MatchList->AddColumn(LobbyKeyColumn);
    MatchList->AddColumn(LobbyNameColumn);
    MatchList->AddColumn(LobbyModeColumn);
    MatchList->AddColumn(LobbyMapColumn);
    MatchList->AddColumn(LobbyPingColumn);
    MatchList->SetSelectionFlags(true, true);
    CatchAll = FindChild(Page, LobbyCatchAllButton);
    if (!CatchAll)
        return false;
    GroupButton = (magma::ButtonInst *)FindChild(Page, LobbyGroupButton)->content;
    if (!GroupButton)
        return false;
    GroupWidget = FindChild(Page, LobbyGroupList);
    if (!GroupWidget)
        return false;
    GroupList = (magma::List *)GroupWidget->content;
    if (!GroupList)
        return false;
    GroupList->AddLine(Localize(L"CoopCommon", L"PlayersCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                       (magma::Material *)GROUP_Lobby);
    GroupList->AddLine(Localize(L"CoopCommon", L"FriendsCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                       (magma::Material *)GROUP_Friends);
    PlayerList = (magma::List *)FindChild(Page, LobbyPlayerList)->content;
    if (!PlayerList)
        return false;
    PlayerList->selectsFirst = false;
    PageText = (magma::Text *)FindChild(Page, LobbyPageIndex)->content;
    if (!PageText)
        return false;
    CancelSearchButton = FindChild(Page, LobbyCancelSearchButton);
    if (!CancelSearchButton)
        return false;
    SearchArea = FindChild(Page, LobbySearchArea);
    if (!SearchArea)
        return false;
    ChatWidget = (magma::Widget *)FindChild(Page, LobbyChatBox);
    if (!ChatWidget)
        return false;
    ChatInput = (CEditText *)ChatWidget->content;
    if (!ChatInput)
        return false;
    SendButton = (magma::Widget *)FindChild(Page, LobbySendButton);
    if (!SendButton)
        return false;
    magma::Area *ChatArea = FindArea(Package, LobbyChatArea);
    if (!ChatArea)
        return false;
    magma::Child *ChatDisplay = FindChild(ChatArea, LobbyChatBox);
    if (!ChatDisplay)
        return false;
    ChatText = (magma::Text *)ChatDisplay->content;
    if (!ChatText)
        return false;
    ChatText->SetText(L"");
    ChatSliderWidget = FindChild(Page, LobbyChatSlider);
    if (!ChatSliderWidget)
        return false;
    ChatSlider = (magma::Slider *)ChatSliderWidget->content;
    if (!ChatSlider)
        return false;
    GoodPing = FindMaterial(Package, LobbyGoodPing);
    if (!GoodPing)
        return false;
    BadPing = FindMaterial(Package, LobbyBadPing);
    if (!BadPing)
        return false;
    MediumPing = FindMaterial(Package, LobbyMediumPing);
    if (!MediumPing)
        return false;
    KeyIcon = FindMaterial(Package, LobbyKeyIcon);
    if (!KeyIcon)
        return false;
    RefreshButton = (magma::Widget *)FindChild(Page, LobbyRefreshButton);
    if (!RefreshButton)
        return false;
    return true;
}
