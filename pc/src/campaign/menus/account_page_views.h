// account_page_views.h -- what the pages for the accounts of the online service have in common
//
// The names are invented, except those of the widgets and pages, which the program looks up by their text, and
// those of the script class UbiAccountManager.
#ifndef CAMPAIGN_MENUS_ACCOUNT_PAGE_VIEWS_H
#define CAMPAIGN_MENUS_ACCOUNT_PAGE_VIEWS_H

#include "page.h"
#include "../game/objects/player_info.h"
#include "../game/player/echelon_player_controller.h"
#include "../magma/edit_box.h"

// What the menus ask of the online service.
// VIEW: part of the online service, to be joined with session_calls.h
bool StartOnlineService();                                      // 0x1a3f90
void ClearOnlineError();                                        // 0x1a4100
void SetOnlinePlayerName(const TCHAR *Name);                    // 0x1a4240
void SetAccountName(const TCHAR *Name);                         // 0x1a4260
const TCHAR *GetAccountName();                                   // 0x1a42a0
void SetAccountPassword(const TCHAR *Password);                 // 0x1a4280
void SetNewAccountPassword(const TCHAR *Password);              // 0x1a4300
bool CreateOnlineManager();                                     // 0x1a4a80
bool IsAccountTextValid(const TCHAR *Text, bool bPassword);     // 0x1a4af0
extern bool GOnlineServiceLost;                                 // 0x1122de40, set false when such a page is shown

// Which characters the boxes for a name and a password take.
bool IsAccountNameKey(const magma::KeyEvent &Event);            // 0x275340
bool IsAccountPasswordKey(const magma::KeyEvent &Event);        // 0x275360

// The message that stays on the screen while the program waits for the service.
// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CMenuManagerProgress : public CMenuManager {
public:
    void ShowProgress(bool bShow, const TCHAR *Text, INT Option);       // 0x1d9d80
    // Shows a message box whose answer nobody needs.
    __forceinline void ShowNotice(INT Message, const FString &Title, const FString &Text, INT Buttons, INT DefaultButton,
                                  const FString &AcceptText = L"", const FString &CancelText = L"")
    {
        ShowMessage(Message, Title, Text, Buttons, DefaultButton, 0, AcceptText, CancelText, 0, 0, 0);
    }
};

// VIEW: part of magma::EditBox, to be joined with magma/edit_box.h
class CEditText : public magma::EditBox {
public:
    magma::WideString GetText() const { return text; }                  // 0x1d8660
};

// Engine.UbiAccountManager: the accounts that were used on this computer.
// VIEW: class UUbiAccountManager, to be joined with the engine's own header
struct FUbiAccount {
    FString UserName;                               // 0x00
    TArray<BYTE> Pass;                              // 0x0c
    BITFIELD bSavePass : 1;                         // 0x18
};

class UUbiAccountManager : public UObject {
public:
    INT GetAutoLoginIndex();                        // 0x12b350
    INT GetAccountCount();                          // 0x12b550
    UBOOL HasPassword(INT Index);                   // 0x12b560
    INT FindAccount(const TCHAR *UserName);         // 0x12b810
    void SetPassword(INT Index, const TCHAR *Password);                 // 0x12bbf0
    void AddAccount(const TCHAR *UserName, const TCHAR *Password, UBOOL bSavePassword, UBOOL bAutomatic);  // 0x12c110
    UBOOL GetAccount(INT Index, TCHAR *UserName, TCHAR *Password);      // 0x12c340
    void RemoveAccount(INT Index);                  // 0x12c5d0

    BITFIELD bAutoLogin : 1;                        // 0x28
    INT iAutoLoginIndex;                            // 0x2c
    BITFIELD bShowTermsOfUse : 1;                   // 0x30
    TArray<FUbiAccount> Accounts;                   // 0x34
};

#pragma pack(push, 4)

// What the login, a new account and a changed account share: 0x4c bytes.
// Vtables at VA 0x110e7480, 0x110e7468 and 0x110e745c.
class CAccountPage : public CMenuPage {
public:
    // What the program waits for.
    enum { REQUEST_Login, REQUEST_Create, REQUEST_Modify, REQUEST_None };

    CAccountPage(CMenuManager *InManager);
    virtual ~CAccountPage();                                    // 0x275770
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);        // 0x275800
    virtual bool Open(magma::Package *InPackage);               // 0x2755c0
    virtual bool Close();                                       // 0x275610

    APlayerController *GetController() { return Manager->GetController(); }

    UUbiAccountManager *Accounts;                   // 0x40
    bool bMessageShown;                             // 0x44
    bool bRequested;                                // 0x45
    bool bSavesPassword;                            // 0x46
    bool bAutomaticLogin;                           // 0x47
    INT Request;                                    // 0x48
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_ACCOUNT_PAGE_VIEWS_H
