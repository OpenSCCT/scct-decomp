// game_over_page.h -- the page that follows a lost game
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_GAME_OVER_PAGE_H
#define CAMPAIGN_MENUS_GAME_OVER_PAGE_H

#include "page.h"

// The names of the page and its menu, as numbers.
extern const magma::Id GameOverPage;
extern const magma::Id GameOverMenu;

class CGameMenuView;
class CLoadGamePage;

// 0x50 bytes. Vtables at VA 0x110e0efc, 0x110e0ee4 and 0x110e0ed8.
class CGameOverPage : public CMenuPage {
public:
    CGameOverPage(CGameMenuView *InManager);
    virtual ~CGameOverPage();                               // 0x237ea0
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();                                   // 0x237df0
    virtual void Show(bool bShow);
    virtual bool IsShown();
    virtual bool FindWidgets();
    virtual void SetTexts();

    void Hide();
    // Whether the newest saved game of the profile is one of this map.
    bool HasSavedGame();

private:
    enum { Continue, LoadGame, Retry, QuitGame };
    enum { MESSAGE_QuitGame = 56 };

    CGameMenuView *GameManager;
    CLoadGamePage *LoadPage;
    bool bShown;
    magma::List *Menu;
};

#endif // CAMPAIGN_MENUS_GAME_OVER_PAGE_H
