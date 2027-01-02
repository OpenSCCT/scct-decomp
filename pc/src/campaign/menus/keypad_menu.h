// keypad_menu.h -- the page with the keypad of a door
//
// The names are invented. That of the page is the program's.
#ifndef CAMPAIGN_MENUS_KEYPAD_MENU_H
#define CAMPAIGN_MENUS_KEYPAD_MENU_H

#include "menu_manager.h"

// The name of the page, as a number.
extern const magma::Id KeyPadPage;              // KeyPad

// 0x1c bytes. Vtables at VA 0x110e0ea8 and 0x110e0e90. keypad_page.cpp has the function that shows the page.
class CKeypadMenu : public CMenuListener {
public:
    CKeypadMenu(CMenuManager *InManager);
    virtual ~CKeypadMenu();
    virtual bool OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnMouseMove(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);

    bool Open(magma::Package *Package);
    bool Close();
    bool IsShown();
    void Show(bool bShow);                          // 0x237a80
    void Hide();
    magma::Page *GetPage() const { return Page; }

private:
    CMenuManager *Manager;                          // 0x10
    magma::Page *Page;
    bool bOpened;                                   // 0x18
    bool bShown;
};

#endif // CAMPAIGN_MENUS_KEYPAD_MENU_H
