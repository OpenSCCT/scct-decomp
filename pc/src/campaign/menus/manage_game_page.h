// manage_game_page.h -- the page on which the host changes the options of a match
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_MANAGE_GAME_PAGE_H
#define CAMPAIGN_MENUS_MANAGE_GAME_PAGE_H

#include "page.h"
#include "match_option_list.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id ManageGamePage;              // 0x92db08
extern const magma::Id ManageGameAcceptButton;      // 0x92db0c

// 0x48 bytes. Vtables at VA 0x110e2620, 0x110e2608 and 0x110e25fc.
class CManageGamePage : public CMenuPage {
public:
    CManageGamePage(CMenuManager *InManager);
    virtual ~CManageGamePage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();

    bool bOnline;                                   // 0x40
    CMatchOptionList *OptionList;                   // 0x44
};

#endif // CAMPAIGN_MENUS_MANAGE_GAME_PAGE_H
