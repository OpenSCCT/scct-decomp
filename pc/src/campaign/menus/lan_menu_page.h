// lan_menu_page.h -- the page to join or to create a cooperative session
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_LAN_MENU_PAGE_H
#define CAMPAIGN_MENUS_LAN_MENU_PAGE_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id LanMenuPage;         // P_MenuCoop
extern const magma::Id LanMenuList;         // Lst_menu

class CSessionListPage;

#pragma pack(push, 4)

// P_MenuCoop. Vtables at VA 0x110e3278, 0x110e3260 and 0x110e3254.
class CLanMenuPage : public CMenuPage {
public:
    CLanMenuPage(CMenuManager *InManager);
    virtual ~CLanMenuPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    CSessionListPage *Sessions;
    magma::List *Menu;
    INT unk_48;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_LAN_MENU_PAGE_H
