// network_page.h -- the page that chooses between the local network and the internet
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_NETWORK_PAGE_H
#define CAMPAIGN_MENUS_NETWORK_PAGE_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id OnlinePage;          // P_OfflineOnline
extern const magma::Id RatingNoticePage;    // P_OnlineESRB
extern const magma::Id NetworkMenu;         // Lst_menu
extern const magma::Id NetworkProfileNameText;     // L_ProfileValue

class CLanMenuPage;
class CLoginPage;

#pragma pack(push, 4)

// P_OfflineOnline: 0x60 bytes. Vtables at VA 0x110e2bc0, 0x110e2ba8 and 0x110e2b9c.
class COnlinePage : public CMenuPage {
public:
    COnlinePage(CMenuManager *InManager);
    virtual ~COnlinePage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    enum { LocalNetwork, Internet, Settings, Profiles };

    void ShowLogin();

    magma::Page *NoticePage;
    magma::Text *ProfileText;
    magma::List *Menu;
    CLanMenuPage *LanPage;
    CLoginPage *LoginPage;
    bool bFirst;
    bool bVideoStarted;
    // The notice of the rating board stays for some seconds.
    FLOAT NoticeSeconds;
    bool bNoticeShown;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_NETWORK_PAGE_H
