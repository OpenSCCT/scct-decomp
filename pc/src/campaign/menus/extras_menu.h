// extras_menu.h -- the menu of extras
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_EXTRAS_MENU_H
#define CAMPAIGN_MENUS_EXTRAS_MENU_H

#include "page.h"

// The names of the page and its list, as numbers.
extern const magma::Id ExtrasPage;          // P_Extras
extern const magma::Id ExtrasList;          // Lst_Menu

class CComposerPage;
class CMoviesPage;
class CSongListPage;

#pragma pack(push, 4)

// P_Extras. Vtables at VA 0x110e3670, 0x110e3658 and 0x110e364c.
class CExtrasMenu : public CMenuPage {
public:
    CExtrasMenu(CMenuManager *InManager);
    virtual ~CExtrasMenu();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    magma::List *Menu;
    CComposerPage *Composer;
    CSongListPage *Songs;
    CMoviesPage *Movies;
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_EXTRAS_MENU_H
