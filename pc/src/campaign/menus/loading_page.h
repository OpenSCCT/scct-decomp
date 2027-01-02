// loading_page.h -- what the player sees while a map is loaded
//
// The names are invented, except those of the page and its widgets, which the program looks up by their text.
#ifndef CAMPAIGN_MENUS_LOADING_PAGE_H
#define CAMPAIGN_MENUS_LOADING_PAGE_H

#include "listeners.h"
#include "menu_manager.h"
#include "widget_access.h"
#include "../magma/contents.h"

// What the rest of the program uses of the page. Vtable at VA 0x110e5e08.
class CLoadingBase {
public:
    CLoadingBase() : Page(0) {}
    virtual ~CLoadingBase() {}
    virtual void Open(magma::Package *InPackage) = 0;
    virtual void Close() = 0;
    virtual bool IsShown() = 0;
    virtual void SetTip(INT Number) = 0;
    virtual void SetMap(const FString &MapName) = 0;
    // Leaves when the player presses a key if bWait is set, or at once.
    virtual void Show(bool bShow, bool bWait) = 0;
    virtual void WaitForKey(bool bWait) = 0;

protected:
    magma::Page *Page;                                  // 0x04
};

// P_LoadingScreen: 0x60 bytes. Vtables at VA 0x110e5f40, 0x110e5f0c and 0x110e5ef4.
class CLoadingScreen : public CLoadingBase, public CMenuListener {
public:
    CLoadingScreen(CMenuManager *InManager);            // 0x264ec0
    virtual ~CLoadingScreen();                          // 0x264f60
    virtual void Open(magma::Package *InPackage);       // 0x264fd0
    virtual void Close();                               // 0x2649e0
    virtual bool IsShown();                             // 0x264a20
    virtual void SetTip(INT Number);                    // 0x265020
    virtual void SetMap(const FString &MapName);        // 0x265340
    virtual void Show(bool bShow, bool bWait);          // 0x264b40
    virtual void WaitForKey(bool bWait);                // 0x264bf0
    virtual bool OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event);      // 0x264c60
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);  // 0x264cb0
    virtual bool OnPageActivated(magma::Page *InPage);  // 0x264d00
    virtual bool OnPageDeactivated(magma::Page *InPage);        // 0x264d40

private:
    bool FindWidgets();                                 // 0x264db0
    void SetTexts();                                    // 0x264990
    void ShowMapTexts(const FString &MapName);          // 0x2650e0

    CMenuManager *Manager;                              // 0x18
    magma::Package *Package;                            // 0x1c
    magma::Child *View1;                                // 0x20, pictures of the map
    magma::Child *View2;                                // 0x24
    magma::Child *View3;                                // 0x28
    magma::Child *MapView;                              // 0x2c
    magma::Image *Image1;                               // 0x30
    magma::Image *Image2;                               // 0x34
    magma::Image *Image3;                               // 0x38
    magma::Image *MapImage;                             // 0x3c
    magma::Text *LocationText;                          // 0x40
    magma::Text *OverviewText;                          // 0x44
    magma::Text *TipText;                               // 0x48
    magma::Child *KeyText;                              // 0x4c, asks for a key
    FString TipName;                                    // 0x50, the key of the tip in the file of the texts
    bool bOpened;                                       // 0x5c
    bool bWaiting;                                      // 0x5d, for a key
};

#endif // CAMPAIGN_MENUS_LOADING_PAGE_H
