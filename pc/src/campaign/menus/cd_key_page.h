// cd_key_page.h -- the page on which the player types the key of the game
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_CD_KEY_PAGE_H
#define CAMPAIGN_MENUS_CD_KEY_PAGE_H

#include "account_page_views.h"
#include "connected_page.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id CDKeyEntryPage;          // P_CDKeyEntry
extern const magma::Id CDKeyPrompt;             // L_Prompt
extern const magma::Id CDKeyPart1;              // L_CDKeyPart1 and the four behind it
extern const magma::Id CDKeyPart2;
extern const magma::Id CDKeyPart3;
extern const magma::Id CDKeyPart4;
extern const magma::Id CDKeyPart5;
extern const magma::Id AcceptCDKeyButton;       // B_Accept
extern const magma::Id CancelCDKeyButton;       // B_Cancel

// What the online service does with the key.
// VIEW: part of the online service, to be joined with session_calls.h
enum ECDKeyStatus {
    CDKEY_Invalid, CDKEY_InUse, CDKEY_ServerError, CDKEY_ServerTimeout, CDKEY_Accepted, CDKEY_Retrying
};
typedef void (*CDKeyListener)(void *Target, INT Status);
void SetCDKey(const TCHAR *Key);                                // 0x1a4880
const TCHAR *GetCDKey();                                        // 0x1a48a0
bool CheckCDKey();                                              // 0x1a48c0
void SetCDKeyListener(void *Target, CDKeyListener Listener);    // 0x1a4900
void ForgetSession();                                           // 0x5d7d0

// Takes letters and digits.
bool IsCDKeyKey(const magma::KeyEvent &Event);                  // 0x275380

// Whether the command line of the program can still ask for a session.
extern bool GUseSessionSwitches;                                // 0x111c231e

// VIEW: part of CPreGameMenuManager, to be joined with menu_manager.h
class CPreGameMenuSwitches : public CPreGameMenuManager {
public:
    void SetUseSessionSwitches(bool bUse);                      // 0x238b10
};

// VIEW: part of magma::EditBox, to be joined with magma/edit_box.h
class CKeyPartBox : public CEditText {
public:
    INT GetLimit() const { return limit; }                      // 0x238af0
};

// 0x7c bytes. Vtables at VA 0x110e10d8, 0x110e10bc and 0x110e10b0.
class CCDKeyPage : public CConnectedPage {
public:
    CCDKeyPage(CMenuManager *InManager);
    virtual ~CCDKeyPage();
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnEscape(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    enum { MESSAGE_CDKey = 106 };

    static void OnKeyChecked(void *Target, INT Status);

    magma::Content *Prompt;                     // 0x08
    CKeyPartBox *Part1;                           // 0x0c
    CKeyPartBox *Part2;
    CKeyPartBox *Part3;
    CKeyPartBox *Part4;
    CKeyPartBox *Part5;
    magma::Child *Widget1;                      // 0x20
    magma::Child *Widget2;
    magma::Child *Widget3;
    magma::Child *Widget4;
    magma::Child *Widget5;
    bool bAnswered;                             // 0x34
};

#endif // CAMPAIGN_MENUS_CD_KEY_PAGE_H
