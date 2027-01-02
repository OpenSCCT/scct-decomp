// login_page_views.h -- the page for the login to the online service
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_LOGIN_PAGE_VIEWS_H
#define CAMPAIGN_MENUS_LOGIN_PAGE_VIEWS_H

#include "account_page_views.h"
#include "manage_account_page.h"
#include "new_account_page.h"
#include "../magma/list_content.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id LoginPage;               // P_Login
extern const magma::Id LoginNameBox;            // L_LoginEnter
extern const magma::Id LoginPasswordBox;        // L_PasswordEnter
extern const magma::Id LoginRememberButton;     // Check01
extern const magma::Id LoginAutomaticButton;    // Check02
extern const magma::Id LoginButton;             // B_Login
extern const magma::Id CreateAccountTab;        // B_CreateAccountTab
extern const magma::Id ManageAccountTab;        // B_ManageAccountTab
extern const magma::Id LastLoginList;           // Lst_LastLogin
extern const magma::Id RemoveLoginButton;       // B_Remove

#pragma pack(push, 4)

// P_Login: 0x6c bytes. Vtables at VA 0x110e2110, 0x110e20f4 and 0x110e20e8.
// VIEW: class CLoginPage, to be joined with login_page.h
class CLoginPage : public CAccountPage {
public:
    CLoginPage(CMenuManager *InManager);
    virtual ~CLoginPage();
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
    void ListAccounts();

    CEditText *UserName;                            // 0x4c
    CEditText *Password;                            // 0x50
    magma::CheckButton *RememberPassword;           // 0x54
    magma::CheckButton *AutomaticLogin;             // 0x58
    magma::List *LastLogins;                        // 0x5c
    CCreateAccountPage *CreatePage;                 // 0x60
    CManageAccountPage *ManagePage;                 // 0x64
    bool bLoginTried;                               // 0x68
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_LOGIN_PAGE_VIEWS_H
