// new_account_page.h -- the page for making an account of the online service
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_NEW_ACCOUNT_PAGE_H
#define CAMPAIGN_MENUS_NEW_ACCOUNT_PAGE_H

#include "account_page_views.h"
#include "terms_page_views.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id CreateAccountPage;       // P_CreateAccount
extern const magma::Id NewUserNameBox;          // L_LoginEnter
extern const magma::Id NewAccountPasswordBox;   // L_PasswordEnter
extern const magma::Id RememberPasswordButton;  // Check01
extern const magma::Id AutomaticLoginButton;    // Check02
extern const magma::Id CreateAccountButton;     // B_Create
extern const magma::Id RepeatedPasswordBox;     // L_PasswordConfirmEnter

#pragma pack(push, 4)

// P_CreateAccount: 0x64 bytes. Vtables at VA 0x110e2470, 0x110e2458 and 0x110e244c.
class CCreateAccountPage : public CAccountPage {
public:
    CCreateAccountPage(CMenuManager *InManager);
    virtual ~CCreateAccountPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    CEditText *UserName;                            // 0x4c
    CEditText *Password;                            // 0x50
    CEditText *RepeatedPassword;                    // 0x54
    magma::CheckButton *RememberPassword;           // 0x58
    magma::CheckButton *AutomaticLogin;             // 0x5c
    CTermsPage *TermsPage;                          // 0x60
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_NEW_ACCOUNT_PAGE_H
