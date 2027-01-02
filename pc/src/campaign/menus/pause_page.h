// pause_page.h -- the page that stops a running game
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_PAUSE_PAGE_H
#define CAMPAIGN_MENUS_PAUSE_PAGE_H

#include "page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id PausePage;           // P_Pause
extern const magma::Id PauseMenu;           // Lst_menu

class CGameMenuView;
class CSaveGamePage;
class CLoadGamePage;
class CTrainingPage;

// P_Pause: 0x5c bytes. Vtables at VA 0x110e0dc0, 0x110e0da8 and 0x110e0d9c.
class CPausePage : public CMenuPage {
public:
    CPausePage(CGameMenuView *InManager);
    virtual ~CPausePage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual void Show(bool bShow);
    virtual bool IsShown();
    virtual bool FindWidgets();
    virtual void SetTexts();

    // Leaves the page and all that it has opened, and lets the game go on.
    void Leave();
    // Closes the pages before the game ends.
    void HideAll();

private:
    enum { SaveGame, LoadGame, Retry, Settings, TrainingVideos, QuitGame };
    enum { MESSAGE_QuitGame = 56, MESSAGE_Retry = 1305 };

    CGameMenuView *GameManager;
    CSaveGamePage *SavePage;
    CLoadGamePage *LoadPage;
    CTrainingPage *VideosPage;
    magma::List *Menu;
    magma::Point unk_54;
    bool bShown;
};

#endif // CAMPAIGN_MENUS_PAUSE_PAGE_H
