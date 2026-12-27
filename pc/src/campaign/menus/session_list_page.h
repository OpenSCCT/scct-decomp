// session_list_page.h -- the page that lists the cooperative sessions of the local network
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_SESSION_LIST_PAGE_H
#define CAMPAIGN_MENUS_SESSION_LIST_PAGE_H

#include "page.h"

#pragma pack(push, 4)

// P_MenuRoomListLan: 0x8c bytes. Vtables at VA 0x110e2ec8, 0x110e2eb0 and 0x110e2ea4.
class CSessionListPage : public CMenuPage {
public:
    CSessionListPage(CMenuManager *InManager);
    virtual ~CSessionListPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

    // The page to create a session comes at once.
    void SetCreatesSession() { bCreatesSession = true; }

private:
    BYTE unk_40[0x88 - 0x40];
    bool bCreatesSession;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_SESSION_LIST_PAGE_H
