// online_menu_page.cpp -- the menu of the online service: play now, create a match, the lobby and the friends
#include "online_menu_page.h"
#include "lobby_calls.h"
#include "match_calls.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"

// COnlineMenuPage::COnlineMenuPage: the class and its name are invented
COnlineMenuPage::COnlineMenuPage(CMenuManager *InManager)
    : CMenuPage(InManager), CConnectedPage(InManager), LobbyPage(new CLobbyPage(InManager)),
      FilterPage(new CMatchFilterPage(InManager)), FriendsPage(new CFriendsPage(InManager)), bLeavesLobby(true)
{
    LobbyPage->FilterPage = FilterPage;
}

// COnlineMenuPage::~COnlineMenuPage: the class and its name are invented
COnlineMenuPage::~COnlineMenuPage()
{
    Close();
    delete LobbyPage;
    delete FilterPage;
    delete FriendsPage;
}

// COnlineMenuPage::SetTexts: the keys are those of the localization files, the name is invented
void COnlineMenuPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", true);
    Menu->AddLine(Localize(L"CoopCommon", L"PlayNowCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                  (magma::Material *)0);
    Menu->AddLine(Localize(L"CoopCommon", L"CreateCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                  (magma::Material *)0);
    Menu->AddLine(Localize(L"CoopCommon", L"LobbyCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                  (magma::Material *)0);
    Menu->AddLine(Localize(L"CoopCommon", L"FriendsCaption", L"Localization\\PreGame_PC", 0, 0, 1),
                  (magma::Material *)0);
}

// COnlineMenuPage::Close: closes its own pages as well, the name is invented
bool COnlineMenuPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Menu = 0;
        LobbyPage->Close();
        FilterPage->Close();
        FriendsPage->Close();
    }
    return true;
}

// COnlineMenuPage::OnPageDeactivated: the name is invented
bool COnlineMenuPage::OnPageDeactivated(magma::Page *InPage)
{
    if (bLeavesLobby)
        LeaveLobby();
    return false;
}

// COnlineMenuPage::Open: opens its own pages as well, the name is invented
bool COnlineMenuPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CMenuPage::Open(InPackage))
        return false;
    Menu->selectsHovered = true;
    if (!LobbyPage->Open(InPackage))
        return false;
    if (!FilterPage->Open(InPackage))
        return false;
    if (!FriendsPage->Open(InPackage))
        return false;
    bOpened = true;
    return true;
}

// COnlineMenuPage::OnActivate: goes to the page that the player chose, the name is invented
bool COnlineMenuPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == OnlineMenuList) {
        switch (Menu->selected) {
        case LINE_PlayNow:
            bLeavesLobby = false;
            FilterPage->bFilterChosen = false;
            FilterPage->bSearchAtOnce = true;
            FilterPage->Show(true);
            bHandled = true;
            break;
        case LINE_Create:
            bLeavesLobby = false;
            LobbyPage->bCreatesMatch = true;
            LobbyPage->Show(true);
            bHandled = true;
            break;
        case LINE_Lobby:
            bLeavesLobby = false;
            LobbyPage->Show(true);
            bHandled = true;
            break;
        case LINE_Friends:
            bLeavesLobby = false;
            FriendsPage->Show(true);
            bHandled = true;
            break;
        }
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// COnlineMenuPage::OnPageActivated: goes on to the lobby when a match waits there, the name is invented
bool COnlineMenuPage::OnPageActivated(magma::Page *InPage)
{
    if (CConnectedPage::OnPageActivated(InPage))
        return true;
    if (((CPreGameMenuManager *)Manager)->IsHostRequested())
        LobbyPage->bCreatesMatch = true;
    if (IsSessionRequested()) {
        bLeavesLobby = false;
        LobbyPage->Show(true);
    }
    if (GMatchSearchWanted) {
        bLeavesLobby = false;
        LobbyPage->Show(true);
        return false;
    }
    bLeavesLobby = true;
    return false;
}

// COnlineMenuPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool COnlineMenuPage::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, OnlineMenuPage);
    if (!Page)
        return false;
    Menu = (magma::List *)FindContent(Page, OnlineMenuList);
    if (!Menu)
        return false;
    return true;
}
