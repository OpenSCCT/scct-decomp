// online_menu_page.h -- the menu of the online service: play now, create a match, the lobby and the friends
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_ONLINE_MENU_PAGE_H
#define CAMPAIGN_MENUS_ONLINE_MENU_PAGE_H

#include "friends_page.h"
#include "lobby_page.h"
#include "match_filter_page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id OnlineMenuPage;              // 0x92dad8
extern const magma::Id OnlineMenuList;              // 0x92dadc

// 0x60 bytes, the base class CMenuPage from 0x20 on. Vtables at VA 0x110e2540, 0x110e2528 and 0x110e251c.
class COnlineMenuPage : public CConnectedPage {
public:
    COnlineMenuPage(CMenuManager *InManager);
    virtual ~COnlineMenuPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    // The lines of the menu.
    enum { LINE_PlayNow, LINE_Create, LINE_Lobby, LINE_Friends };

    CLobbyPage *LobbyPage;                          // 0x08
    CMatchFilterPage *FilterPage;                   // 0x0c
    CFriendsPage *FriendsPage;                      // 0x10
    magma::List *Menu;                              // 0x14
    bool bLeavesLobby;                              // 0x18, when another page comes
};

#endif // CAMPAIGN_MENUS_ONLINE_MENU_PAGE_H
