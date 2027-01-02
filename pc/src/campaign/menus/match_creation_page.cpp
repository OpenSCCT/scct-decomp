// match_creation_page.cpp -- the page on which the player makes a match for the lobby
#include "match_creation_page.h"
#include "lobby_calls.h"
#include "match_calls.h"
#include "widget_access.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../magma/page_stack.h"

extern FString GCreateChatUnavailableText;          // 0x1122dd64

// The first group of the list is the lobby, the second one the friends.
enum { GROUP_Lobby, GROUP_Friends };

// CMatchCreationPage::Close: the name is invented
bool CMatchCreationPage::Close()
{
    if (bOpened)
        CMenuPage::Close();
    return true;
}

// CMatchCreationPage::OnMessageAccepted: the name is invented
void CMatchCreationPage::OnMessageAccepted(INT Message)
{
    CConnectedPage::OnMessageAccepted(Message);
    if (Message == MESSAGE_Failed || Message == MESSAGE_CreateFailed || Message == MESSAGE_ServiceLost) {
        if (Message == MESSAGE_ServiceLost)
            LeaveLobby();
        ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
    }
}

// CMatchCreationPage::OnSetFocus: the text box takes all keys, the name is invented
bool CMatchCreationPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == CreateOnlineChatBox) {
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 0;
        return true;
    }
    return false;
}

// CMatchCreationPage::OnKillFocus: gives the keys back, the name is invented
bool CMatchCreationPage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == CreateOnlineChatBox) {
        ((AEPlayerController *)Manager->GetController())->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CMatchCreationPage::OnPagePushed: closes the list of groups, the name is invented
bool CMatchCreationPage::OnPagePushed(magma::Page *InPage, magma::Page *Pushed)
{
    if (InPage->GetId() == Page->GetId()) {
        CatchAll->SetVisible(false);
        GroupWidget->SetVisible(false);
        return CMenuPage::OnPagePushed(InPage, Pushed);
    }
    return false;
}

// CMatchCreationPage::OnEscape: closes the list of groups, the name is invented
bool CMatchCreationPage::OnEscape(magma::Widget &Widget)
{
    CatchAll->SetVisible(false);
    GroupWidget->SetVisible(false);
    return CConnectedPage::OnEscape(Widget);
}

// CMatchCreationPage::SetTexts: the keys are those of the localization files, the name is invented
void CMatchCreationPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"CoopCommon", L"CreateCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, CreateOnlineButton, L"CoopCommon", L"CreateCaption", L"Localization\\PreGame_PC", true);
    GCreateChatUnavailableText = Localize(L"Chat", L"ChatUnavailable", L"Localization\\PreGame_PC", 0, 0, 1);
    GCreateChatUnavailableText += L"\n";
}

// CMatchCreationPage::Show: a new match has the name of the player, the name of the method is invented
void CMatchCreationPage::Show(bool bShow)
{
    if ((bShow && !IsShown()) || (!bShow && IsShown()))
        OptionList->Show(bShow, true, true, false);
    CMenuPage::Show(bShow);
    magma::SelectDefaultWidget(Page);
    FMatchSettings Defaults;
    appStrcpy(Defaults.Name, GetAccountName());
    OptionList->Load(&Defaults);
}

// CMatchCreationPage::Open: fills the menus of the players, the name is invented
bool CMatchCreationPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = CMenuPage::Open(InPackage);
    if (!bResult)
        return bResult;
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
    bOpened = true;
    return true;
}

// CMatchCreationPage::CMatchCreationPage: the class is named after the widget P_OnlineCreate
CMatchCreationPage::CMatchCreationPage(CMenuManager *InManager)
    : CMenuPage(InManager), CConnectedPage(InManager), RoomPage(0),
      OptionList(new(L"Menus") CMatchOptionList(InManager)), Match(0), Delay(0), ChatInput(0), ChatWidget(0),
      SendButton(0), ChatText(0), ChatSlider(0), CatchAll(0), GroupButton(0), GroupWidget(0),
      GroupList(0), PlayerList(0), Lobby(0), bChatEnabled(true), bListens(false)
{
}

// CMatchCreationPage::~CMatchCreationPage: the class is named after the widget P_OnlineCreate
CMatchCreationPage::~CMatchCreationPage()
{
    Close();
    delete OptionList;
    OptionList = 0;
}

// CMatchCreationPage::OnPageDeactivated: empties the chat, the name is invented
bool CMatchCreationPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == CreateOnlinePage) {
        ChatInput->SetText(L"");
        ChatText->LeaveSlider(ChatSliderWidget);
    }
    return false;
}

// CMatchCreationPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CMatchCreationPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, CreateOnlinePage);
    if (!Page)
        return false;
    GroupButton = (magma::ButtonInst *)FindChild(Page, CreateOnlineGroupButton)->content;
    if (!GroupButton)
        return false;
    GroupWidget = FindChild(Page, CreateOnlineGroupList);
    if (!GroupWidget)
        return false;
    GroupList = (magma::List *)GroupWidget->content;
    if (!GroupList)
        return false;
    GroupList->AddLine(Localize(L"CoopCommon", L"PlayersCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                       (magma::Material *)GROUP_Lobby);
    GroupList->AddLine(Localize(L"CoopCommon", L"FriendsCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                       (magma::Material *)GROUP_Friends);
    PlayerList = (magma::List *)FindChild(Page, CreateOnlinePlayerList)->content;
    if (!PlayerList)
        return false;
    PlayerList->selectsFirst = false;
    CatchAll = FindChild(Page, CreateOnlineCatchAllButton);
    if (!CatchAll)
        return false;
    ChatWidget = (magma::Widget *)FindChild(Page, CreateOnlineChatBox);
    if (!ChatWidget)
        return false;
    ChatInput = (CEditText *)ChatWidget->content;
    if (!ChatInput)
        return false;
    SendButton = (magma::Widget *)FindChild(Page, CreateOnlineSendButton);
    if (!SendButton)
        return false;
    magma::Area *ChatArea = FindArea(Package, CreateOnlineChatArea);
    if (!ChatArea)
        return false;
    magma::Child *ChatDisplay = FindChild(ChatArea, CreateOnlineChatBox);
    if (!ChatDisplay)
        return false;
    ChatText = (magma::Text *)ChatDisplay->content;
    if (!ChatText)
        return false;
    ChatText->SetText(L"");
    ChatSliderWidget = FindChild(Page, CreateOnlineChatSlider);
    if (!ChatSliderWidget)
        return false;
    ChatSlider = (magma::Slider *)ChatSliderWidget->content;
    if (!ChatSlider)
        return false;
    return OptionList->FindWidgets(Page);
}
