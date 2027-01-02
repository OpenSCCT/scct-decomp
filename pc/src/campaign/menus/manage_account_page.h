// manage_account_page.h -- the page for changing the password of an account of the online service
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_MANAGE_ACCOUNT_PAGE_H
#define CAMPAIGN_MENUS_MANAGE_ACCOUNT_PAGE_H

#include "account_page_views.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id ManageAccountPage;       // P_ManageAccount
extern const magma::Id ManagedUserNameBox;      // L_UserNameEnter
extern const magma::Id CurrentPasswordBox;      // L_CurrentPasswordEnter
extern const magma::Id NewPasswordBox;          // L_NewPasswordEnter
extern const magma::Id ConfirmPasswordBox;      // L_ConfirmPasswordEnter
extern const magma::Id ModifyButton;            // B_Modify

#pragma pack(push, 4)

// P_ManageAccount: 0x5c bytes. Vtables at VA 0x110e1890, 0x110e1878 and 0x110e186c.
class CManageAccountPage : public CAccountPage {
public:
    CManageAccountPage(CMenuManager *InManager);
    virtual ~CManageAccountPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual bool OnPageTick(magma::Page *InPage, FLOAT Seconds);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();
    virtual bool FindWidgets();
    virtual void SetTexts();

private:
    CEditText *UserName;                            // 0x4c
    CEditText *CurrentPassword;                     // 0x50
    CEditText *NewPassword;                         // 0x54
    CEditText *ConfirmPassword;                     // 0x58
};

#pragma pack(pop)

#endif // CAMPAIGN_MENUS_MANAGE_ACCOUNT_PAGE_H
