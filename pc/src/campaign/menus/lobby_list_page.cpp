// lobby_list_page.cpp -- the page with the lobbies of the online service and its news
#include "lobby_list_page.h"
#include <string.h>
#include "match_calls.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_memory.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"

// CLobbyListPage::CLobbyListPage: the class and its name are invented
CLobbyListPage::CLobbyListPage(CMenuManager *InManager)
    : CMenuPage(InManager), CConnectedPage(InManager), OnlineMenu(new COnlineMenuPage(InManager)), Lobbies(0),
      NewsText(0), JoinButton(0), bJoining(false), NewsSliderWidget(0), NewsSlider(0), ChatText(0)
{
    appMemzero(&Quiet, sizeof(Quiet));
    Quiet.PlayerCount = 99999;
}

// CLobbyListPage::~CLobbyListPage: the class and its name are invented
CLobbyListPage::~CLobbyListPage()
{
    Close();
    delete OnlineMenu;
}

// CLobbyListPage::Open: opens the menu of the online service as well, the name is invented
bool CLobbyListPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CMenuPage::Open(InPackage))
        return false;
    if (!OnlineMenu->Open(InPackage))
        return false;
    bOpened = true;
    return true;
}

// CLobbyListPage::SetTexts: the keys are those of the localization files, the name is invented
void CLobbyListPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"LobbyListMenu", L"LobbyListTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, LobbyListJoinButton, L"LobbyListMenu", L"JoinLobbyCaption", L"Localization\\PreGame_PC", true);
}

// CLobbyListPage::Close: closes the menu of the online service as well, the name is invented
bool CLobbyListPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        OnlineMenu->Close();
    }
    return true;
}

// CLobbyListPage::OnMessageAccepted: leaves the online service when the player agrees, the name is invented
void CLobbyListPage::OnMessageAccepted(INT Message)
{
    CConnectedPage::OnMessageAccepted(Message);
    if (Message == MESSAGE_LogOff) {
        ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Listen(false);
        ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Clear();
        bServiceSeen = false;
        LeaveOnlineService();
        Show(false);
    }
}

// CLobbyListPage::OnPageDeactivated: the name is invented
bool CLobbyListPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        NewsText->LeaveSlider(NewsSliderWidget);
        SetLobbyFoundFunction(0, 0);
    }
    return false;
}

// CLobbyListPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CLobbyListPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, LobbyListPage);
    if (!Page)
        return false;
    Lobbies = (magma::List *)FindChild(Page, LobbyListLobbies)->content;
    if (!Lobbies)
        return false;
    JoinButton = (magma::Widget *)FindChild(Page, LobbyListJoinButton);
    if (!JoinButton)
        return false;
    NewsSliderWidget = FindChild(Page, LobbyListNewsSlider);
    if (!NewsSliderWidget)
        return false;
    NewsSlider = (magma::Slider *)NewsSliderWidget->content;
    if (!NewsSlider)
        return false;
    Lobbies->AddColumn(LobbyListNameColumn);
    Lobbies->AddColumn(LobbyListCountColumn);
    Lobbies->pressesOnDblClick = true;
    NewsText = (magma::Text *)FindChild(Page, LobbyListNews)->content;
    if (!NewsText)
        return false;
    magma::Area *ChatArea = FindArea(Package, LobbyListChatArea);
    if (!ChatArea)
        return false;
    magma::Child *ChatChild = FindChild(ChatArea, LobbyListChatText);
    if (!ChatChild)
        return false;
    ChatText = (magma::Text *)ChatChild->content;
    if (!ChatText)
        return false;
    return true;
}

// CLobbyListPage::OnEscape: asks before the program leaves the online service, the name is invented
bool CLobbyListPage::OnEscape(magma::Widget &Widget)
{
    if (GOnlineServiceLost)
        return CConnectedPage::OnEscape(Widget);
    Manager->ShowMessage(MESSAGE_LogOff,
                         Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                         Localize(L"AUTHENTICATION", L"LogoffWarning", L"Localization\\PreGame_PC", 0, 0, 1), 4, 0,
                         this, L"", L"", 0, 0, 0);
    Manager->bKeyHandled = true;
    return true;
}

// CLobbyListPage::OnActivate: joins the selected lobby, the name is invented
bool CLobbyListPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == LobbyListJoinButton || Widget.GetId() == LobbyListLobbies) {
        INT Line = Lobbies->selected;
        if (Line >= 0 && JoinLobby(GetLineNumber(Lobbies, Line))) {
            FString Text = FString::Printf(
                Localize(L"LOBBY", L"LobbyMsgJoiningBaseLobby", L"Localization\\PreGame_PC", 0, 0, 1),
                Lobbies->GetCellText(Line, 0));
            ((CMenuManagerProgress *)Manager)->ShowProgress(true, *Text, 0);
            bJoining = true;
        }
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CLobbyListPage::OnPageTick: goes on once the service has let the player into the lobby, the name is invented
bool CLobbyListPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (CConnectedPage::OnPageTick(InPage, Seconds))
        return true;
    if (bJoining && HasLobbyAnswered()) {
        bJoining = false;
        ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
        OnlineMenu->Show(true);
        AskForMatches();
    }
    if (((CPreGameMenuManager *)Manager)->IsHostRequested() && !bJoining && !HasLobbyAnswered() && Quiet.Lobby
        && JoinLobby(Quiet.Lobby)) {
        FString Text = FString::Printf(
            Localize(L"LOBBY", L"LobbyMsgJoiningBaseLobby", L"Localization\\PreGame_PC", 0, 0, 1),
            Lobbies->GetCellText(Quiet.Line, 0));
        ((CMenuManagerProgress *)Manager)->ShowProgress(true, *Text, 0);
        bJoining = true;
    }
    FOnlineError Error;
    if (GetOnlineError(&Error)) {
        TCHAR Text[256] = { 0 };
        GetOnlineErrorText(Error.Source, Error.Number, Text);
        if (bJoining) {
            bJoining = false;
            ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
        }
        Manager->ShowMessage(MESSAGE_Failed,
                             Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1), Text,
                             2, 0, 0, L"", L"", 0, 0, 0);
        ClearOnlineError();
    }
    return false;
}

// The line with a number, -1 when no line has it. The name is invented.
static __forceinline INT FindNumberedLine(const magma::List *List, INT Number)
{
    INT Count = List->GetLineCount();
    for (INT i = 0; Count > i; i++) {
        if (Number == GetLineNumber(List, i))
            return i;
    }
    return -1;
}

// CLobbyListPage::LobbyFound: the name is invented
void CLobbyListPage::LobbyFound(void *Context, INT Lobby, const ANSICHAR *Name, INT PlayerCount)
{
    CLobbyListPage *Page = (CLobbyListPage *)Context;
    INT Line = FindNumberedLine(Page->Lobbies, Lobby);
    if (Line == -1) {
        Line = Page->Lobbies->AddLine(L"", (magma::Material *)0);
        SetLineNumber(Page->Lobbies, Line, Lobby);
        Page->JoinButton->SetEnabled(true);
    }
    Page->Lobbies->SetCellText(Line, 0, appFromAnsi(Name));
    TCHAR Count[13] = { 0 };
    appSprintf(Count, L"%d", PlayerCount);
    Page->Lobbies->SetCellText(Line, 1, Count);
    if (PlayerCount < Page->Quiet.PlayerCount) {
        Page->Quiet.PlayerCount = PlayerCount;
        Page->Quiet.Line = Line;
        Page->Quiet.Lobby = Lobby;
    }
}

// CLobbyListPage::ShowNews: the news of the service and below them those of the game, the name is invented
void CLobbyListPage::ShowNews(void *Context, const ANSICHAR *ServiceNews, const ANSICHAR *GameNews)
{
    CLobbyListPage *Page = (CLobbyListPage *)Context;
    ANSICHAR Text[2 * NEWS_Length + 7] = { 0 };
    strcpy(Text, ServiceNews);
    strcat(Text, "\r\n\r\n\r\n");
    strcat(Text, GameNews);
    Page->NewsText->SetText(appFromAnsi(Text));
}

// CLobbyListPage::OnPageActivated: asks for the lobbies and the news, the name is invented
bool CLobbyListPage::OnPageActivated(magma::Page *InPage)
{
    if (!Lobbies->GetLineCount())
        JoinButton->SetEnabled(false);
    bJoining = false;
    if (!(InPage->GetId() == Page->GetId()))
        return false;
    if (CConnectedPage::OnPageActivated(InPage))
        return true;
    ChatText->SetText(L"");
    if (((CPreGameMenuManager *)Manager)->IsHostRequested()
        || ((CPreGameMenuManager *)Manager)->IsConnectRequested(0)) {
        Manager->bKeyHandled = false;
        if (((CPreGameMenuManager *)Manager)->IsConnectRequested(0))
            OnlineMenu->Show(true);
    } else if (IsSessionRequested()) {
        bJoining = true;
    }
    if (NeedsCdKey() && ((CMenuManagerCdKey *)Manager)->CdKeyPage->bCanceled) {
        ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Listen(false);
        ((CMenuManagerCdKey *)Manager)->CdKeyPage->bCanceled = false;
        LeaveOnlineService();
        CMenuPage::OnEscape(*Page->focused);
        return false;
    }
    NewsText->SetSlider(NewsSliderWidget);
    NewsSlider->SetWholeValue(NewsSlider->rangeMin);
    SetLobbyFoundFunction(this, LobbyFound);
    SetNewsFunction(this, ShowNews);
    ((CMenuManagerFriends *)Manager)->GetFriendMessages()->Listen(true);
    ANSICHAR Text[2 * NEWS_Length + 7] = { 0 };
    ANSICHAR ServiceNews[NEWS_Length + 1] = { 0 };
    ANSICHAR GameNews[NEWS_Length + 1] = { 0 };
    if (GetServiceNews(ServiceNews))
        strcpy(Text, ServiceNews);
    if (GetGameNews(GameNews)) {
        strcat(Text, "\r\n\r\n\r\n");
        strcat(Text, GameNews);
    }
    NewsText->SetText(appFromAnsi(Text));
    if (NeedsCdKey())
        ((CMenuManagerCdKey *)Manager)->CdKeyPage->Show(true);
    return false;
}
