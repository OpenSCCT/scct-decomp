// terms_page.h -- the page with the terms of use of the online service
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_TERMS_PAGE_H
#define CAMPAIGN_MENUS_TERMS_PAGE_H

#include "page.h"
#include "../magma/text.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id OnlineTermsOfUse;        // P_OnlineTermsOfUse
extern const magma::Id TermsText;               // L_Terms_Of_Use
extern const magma::Id AcceptTermsButton;       // B_Accept
extern const magma::Id CancelTermsButton;       // B_Cancel

// 0x54 bytes. Vtables at VA 0x110e1230 and behind it. terms_page_views.h shows the part that other pages use.
class CTermsPage : public CMenuPage {
public:
    CTermsPage(CMenuManager *InManager);
    virtual ~CTermsPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    magma::Text *Terms;                     // 0x40
    magma::Child *TermsWidget;
    magma::Child *AcceptButton;                 // 0x48
    magma::Child *CancelButton;
    bool bAccepted;                             // 0x50
};

#endif // CAMPAIGN_MENUS_TERMS_PAGE_H
