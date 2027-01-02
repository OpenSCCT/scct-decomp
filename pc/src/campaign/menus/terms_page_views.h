// terms_page_views.h -- the page with the terms of use of the online service
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_TERMS_PAGE_VIEWS_H
#define CAMPAIGN_MENUS_TERMS_PAGE_VIEWS_H

#include "page.h"

// 0x54 bytes. Its constructor is the function at 0x239d90.
// VIEW: the page for the terms of use, to be joined with its own header
class CTermsPage : public CMenuPage {
public:
    CTermsPage(CMenuManager *InManager);
    virtual bool FindWidgets();

    BYTE unk_40[0x50 - 0x40];
    bool bAccepted;                                 // 0x50
};

#endif // CAMPAIGN_MENUS_TERMS_PAGE_VIEWS_H
