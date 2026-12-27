// login_page.h -- the page for signing in to the online service
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_LOGIN_PAGE_H
#define CAMPAIGN_MENUS_LOGIN_PAGE_H

#include "page.h"

#pragma pack(push, 4)

// P_Login: 0x6c bytes. Vtables at VA 0x110e2110, 0x110e20f4 and 0x110e20e8.
class CLoginPage : public CMenuPage {
public:
    CLoginPage(CMenuManager *InManager);
    virtual ~CLoginPage();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    BYTE unk_40[0x6c - 0x40];
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_LOGIN_PAGE_H
