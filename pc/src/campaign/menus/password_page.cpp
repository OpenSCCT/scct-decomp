// password_page.cpp -- the page that asks for the password of a server
#include <string.h>

#include "password_page.h"
#include "menu_manager.h"
#include "widget_access.h"
#include "../core/compiled_out_check.h"
#include "../core/fstring_inline.h"
#include "../magma/text_helpers.h"

// CapitalLetter -- turns a small letter of the alphabet into the capital one. The name is invented.
INT CapitalLetter(char Letter)
{
    if (Letter >= 'a' && Letter <= 'z')
        return Letter - ('a' - 'A');
    return Letter;
}

// CServerPasswordPage::CServerPasswordPage -- an empty password. All names of the class are invented.
CServerPasswordPage::CServerPasswordPage(CMenuManager *InManager)
    : CMenuPage(InManager), PasswordBox(0), bCanceled(false)
{
    memset(Password, 0, sizeof(Password));
}

// CServerPasswordPage::Open -- a password has up to 15 characters. The name is invented.
bool CServerPasswordPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        PasswordBox->SetLimit(PASSWORD_Length);
        bResult = true;
    }
    bOpened = bResult;
    return bResult;
}

// CServerPasswordPage::SetTexts -- the title, the hint and both buttons. The name is invented.
void CServerPasswordPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"Lobby", L"ServerPasswordProtectionTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Instruction", L"Lobby", L"ServerPasswordEditCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Join", L"CoopCommon", L"JoinCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_Cancel", L"CoopCommon", L"CancelCaption", L"Localization\\PreGame_PC", true);
}

// CServerPasswordPage::OnMessageAccepted -- the page asks nothing. The name is invented.
void CServerPasswordPage::OnMessageAccepted(INT Message)
{
}

// CServerPasswordPage::Close -- forgets the edit box. The name is invented.
bool CServerPasswordPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        PasswordBox = 0;
        bOpened = false;
    }
    return true;
}

// CServerPasswordPage::~CServerPasswordPage -- closes the page. The name is invented.
CServerPasswordPage::~CServerPasswordPage()
{
    CServerPasswordPage::Close();
}

// CServerPasswordPage::OnPageDeactivated -- gives the keys back to the menus. The name is invented.
bool CServerPasswordPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId())
        Manager->GetController()->translateMagmaKeys = 1;
    return false;
}

// CServerPasswordPage::OnSetFocus -- the keys are letters while the player types. The name is invented.
bool CServerPasswordPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == ServerPasswordBox) {
        Manager->GetController()->translateMagmaKeys = 0;
        return true;
    }
    return false;
}

// CServerPasswordPage::OnKillFocus -- the keys move through the page again. The name is invented.
bool CServerPasswordPage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == ServerPasswordBox) {
        Manager->GetController()->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CServerPasswordPage::FindWidgets -- the page and its edit box. The name is invented.
bool CServerPasswordPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(EnterServerPassword);
    if (!Page)
        return false;
    PasswordBox = (magma::EditBox *)Page->FindChild(ServerPasswordBox)->content;
    return true;
}

// CServerPasswordPage::GetTypedText -- what was typed, without the spaces at its end. The name is invented.
UBOOL CServerPasswordPage::GetTypedText(FString &Result)
{
    check(PasswordBox);
    magma::WideString Text = GetText(PasswordBox);
    if (!Text.empty()) {
        Result = Text.c_str();
        for (INT i = Result.Len() - 1; i >= 0; i--) {
            FString Last = Result.Mid(i);
            if (Last != L" ")
                break;
            Result = Result.Left(i);
        }
        return Result.Num() != 0;
    }
    return 0;
}

// CServerPasswordPage::OnActivate -- keeps the password in capital letters, or nothing. The name is invented.
bool CServerPasswordPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    magma::Id Id = Widget.id;
    if (Id == JoinServerButton) {
        magma::String Typed = magma::Narrow(GetText(PasswordBox));
        char Text[PASSWORD_Length + 1];
        memset(Text, 0, sizeof(Text));
        memset(Password, 0, sizeof(Password));
        strncpy(Text, Typed.c_str(), PASSWORD_Length);
        memset(Password, 0, sizeof(Password));
        for (INT i = 0; i < strlen(Text); i++) {
            Password[i] = CapitalLetter(Text[i]);
            if (i >= PASSWORD_Length + 1)
                break;
        }
        bHandled = true;
        Show(false);
    } else if (Id == CancelPasswordButton) {
        bHandled = true;
        bCanceled = true;
        Show(false);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CServerPasswordPage::OnPageActivated -- starts with an empty password. The name is invented.
bool CServerPasswordPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == EnterServerPassword) {
        PasswordBox->SetText(magma::WideString(L""));
        memset(Password, 0, sizeof(Password));
        bCanceled = false;
        return true;
    }
    return false;
}
