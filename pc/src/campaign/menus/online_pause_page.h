// online_pause_page.h -- the pages that stop or end a cooperative game over the network
//
// The names are invented. Those of the pages and their widgets are the program's.
#ifndef CAMPAIGN_MENUS_ONLINE_PAUSE_PAGE_H
#define CAMPAIGN_MENUS_ONLINE_PAUSE_PAGE_H

#include "chat_page.h"

class CInGameMenusManager;

// 0x70 bytes. Vtables at VA 0x110df874, 0x110df828, 0x110df80c and 0x110df800.
class COnlineGameOverPage : public CChatPage {
public:
    COnlineGameOverPage(CInGameMenusManager *InManager);
    virtual ~COnlineGameOverPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual void Show(bool bShow);
    virtual bool FindWidgets();
    virtual void SetTexts();

    // Takes the page off the screen.
    void Leave();

private:
    enum { Load, Retry, Quit };
    enum { MESSAGE_QuitLobby = 56 };

    void Choose(INT Line);

    CInGameMenusManager *GameManager;               // 0x24
    magma::List *Menu;                              // 0x28
};

// 0x84 bytes. Vtables at VA 0x110df9c4, 0x110df978, 0x110df960 and 0x110df954.
class COnlinePausePage : public CChatPage {
public:
    COnlinePausePage(CInGameMenusManager *InManager);
    virtual ~COnlinePausePage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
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
    enum { Retry, QuickSave, QuickLoad, Settings, Quit };
    enum { MESSAGE_Load = 87, MESSAGE_SaveError = 92, MESSAGE_Retry = 1325, MESSAGE_QuitLobby = 1327 };

    void Choose(INT Line);
    void AskForSave();
    // Shows whether one of the players is ready to go on.
    void SetReady(bool bPartner, bool bReady, bool bAlways);

    CInGameMenusManager *GameManager;               // 0x24
    magma::Widget *MenuWidget;                      // 0x28
    magma::List *Menu;                              // 0x2c
    magma::CheckButton *ReadyButton;                // 0x30
    magma::CheckButton *PartnerButton;                 // 0x34
    magma::Widget *ResumeButton;                    // 0x38
    bool bShown;                                    // 0x3c
};

#endif // CAMPAIGN_MENUS_ONLINE_PAUSE_PAGE_H
