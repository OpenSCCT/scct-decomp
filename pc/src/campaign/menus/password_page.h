// password_page.h -- the page that asks for the password of a server
//
// The names are invented. Those of the page and its widgets are the program's.
#ifndef CAMPAIGN_MENUS_PASSWORD_PAGE_H
#define CAMPAIGN_MENUS_PASSWORD_PAGE_H

#include "page.h"
#include "../magma/edit_box.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id EnterServerPassword;     // P_EnterServerPassword
extern const magma::Id ServerPasswordBox;       // E_Input
extern const magma::Id JoinServerButton;        // B_Join
extern const magma::Id CancelPasswordButton;    // B_Cancel

// The capital form of a letter from a to z.
INT CapitalLetter(char Letter);                 // 0x2383e0

// VIEW: part of magma::EditBox, to be joined with magma/edit_box.h
inline magma::WideString GetText(const magma::EditBox *Box)
{
    return Box->text;
}

// 0x58 bytes. Vtables at VA 0x110e0f70, 0x110e0f58 and 0x110e0f4c.
class CServerPasswordPage : public CMenuPage {
public:
    CServerPasswordPage(CMenuManager *InManager);
    virtual ~CServerPasswordPage();
    virtual bool OnSetFocus(magma::Widget &Widget);
    virtual bool OnKillFocus(magma::Widget &Widget);
    virtual bool OnActivate(magma::Widget &Widget);
    virtual bool OnPageActivated(magma::Page *InPage);
    virtual bool OnPageDeactivated(magma::Page *InPage);
    virtual void OnMessageAccepted(INT Message);
    virtual bool Open(magma::Package *InPackage);
    virtual bool Close();                       // 0x238510
    virtual bool FindWidgets();
    virtual void SetTexts();

    void GetPassword(char *Result);             // 0x238540
    // What was typed, without the spaces at its end. False when that is nothing.
    UBOOL GetTypedText(FString &Result);

private:
    enum { PASSWORD_Length = 15 };

    magma::EditBox *PasswordBox;
    char Password[PASSWORD_Length + 1];
    bool bCanceled;
};

#endif // CAMPAIGN_MENUS_PASSWORD_PAGE_H
