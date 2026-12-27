// context_menu.h -- the list that opens at the mouse
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_CONTEXT_MENU_H
#define CAMPAIGN_MENUS_CONTEXT_MENU_H

#include "menu_manager.h"
#include "../magma/list_content.h"

extern const char *ContextMenuListName;             // 0x111c22bc
extern const char *ContextMenuCatchAllName;         // 0x111c22c0

class CContextMenu;

// Hears which line was chosen. Text is that of the line.
class CContextMenuListener {
public:
    virtual void OnLineChosen(INT Line, INT Number, const FString &Text) = 0;
    virtual void OnMenuCanceled(INT Line, INT Number, const FString &Text) = 0;
};

// Passes the events of the page on. Vtable at VA 0x110de2bc.
class CContextMenuHandler : public magma::WidgetHandler {
public:
    DECLARE_MAGMA_ALLOCATION

    CContextMenuHandler(CContextMenu *InMenu) : Menu(InMenu) {}
    virtual ~CContextMenuHandler() { Menu = 0; }
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event);

    CContextMenu *Menu;
};

class CContextMenu {
public:
    CContextMenu(CMenuManager *InManager);
    ~CContextMenu();

    bool Reset();
    bool Initialize();
    // Opens the menu at the mouse. TimeOffsets may be missing, EnabledLines has a bit for each line.
    void Open(const TArray<FString> &Texts, CContextMenuListener *InListener, const TArray<FLOAT> *TimeOffsets,
              DWORD EnabledLines);
    void Close();

    bool OnActivate(magma::Widget &Widget);
    bool OnEscape(magma::Widget &Widget);
    bool OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event);

private:
    // Where a list has to stand to be at the mouse and inside the screen.
    void GetMenuPosition(magma::List *List, magma::Point &Position);

    CMenuManager *Manager;
    magma::Package *Package;
    magma::Page *Page;
    magma::Child *Menu;
    magma::List *Lines;
    CContextMenuListener *Listener;
    bool bInitialized;
};

#endif // CAMPAIGN_MENUS_CONTEXT_MENU_H
