// manage_account_page.cpp -- the page for changing the password of an account of the online service
#include "manage_account_page.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// CManageAccountPage::FindWidgets: the names of the widgets are the program's, the class is named after the page
bool CManageAccountPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(ManageAccountPage);
    if (!Page)
        return false;
    UserName = (CEditText *)Page->FindChild(ManagedUserNameBox)->content;
    if (!UserName)
        return false;
    UserName->filter = IsAccountNameKey;
    CurrentPassword = (CEditText *)Page->FindChild(CurrentPasswordBox)->content;
    if (!CurrentPassword)
        return false;
    NewPassword = (CEditText *)Page->FindChild(NewPasswordBox)->content;
    if (!NewPassword)
        return false;
    ConfirmPassword = (CEditText *)FindChild(Page, ConfirmPasswordBox)->content;
    if (!ConfirmPassword)
        return false;
    CurrentPassword->SetMask(L'*');
    CurrentPassword->filter = IsAccountPasswordKey;
    NewPassword->SetMask(L'*');
    NewPassword->filter = IsAccountPasswordKey;
    ConfirmPassword->SetMask(L'*');
    ConfirmPassword->filter = IsAccountPasswordKey;
    UserName->SetLimit(15);
    return true;
}

// CManageAccountPage::Close: the method is a slot of the menu pages, the name is invented
bool CManageAccountPage::Close()
{
    if (bOpened)
        CAccountPage::Close();
    return true;
}

// CManageAccountPage::~CManageAccountPage: does nothing of its own, the class is named after the page
CManageAccountPage::~CManageAccountPage()
{
}

// CManageAccountPage::OnPageDeactivated: takes the progress message away with the message box, the name is invented
bool CManageAccountPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == magma::HashName("P_MsgBox")) {
        if (bMessageShown) {
            bMessageShown = false;
            ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
        }
    }
    return false;
}

// CManageAccountPage::OnPageTick: only while this page is on top, the name is invented
bool CManageAccountPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (!(InPage->GetId() == Page->GetId()))
        return false;
    return CAccountPage::OnPageTick(InPage, Seconds);
}

// CManageAccountPage::OnSetFocus: a text box takes all keys, the name is invented
bool CManageAccountPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == ManagedUserNameBox || Widget.GetId() == CurrentPasswordBox ||
        Widget.GetId() == NewPasswordBox || Widget.GetId() == ConfirmPasswordBox) {
        Manager->GetController()->translateMagmaKeys = 0;
        return true;
    }
    return false;
}

// CManageAccountPage::OnKillFocus: gives the keys back, the name is invented
bool CManageAccountPage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == ManagedUserNameBox || Widget.GetId() == CurrentPasswordBox ||
        Widget.GetId() == NewPasswordBox || Widget.GetId() == ConfirmPasswordBox) {
        Manager->GetController()->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CManageAccountPage::Open: hears about the message box as well, the name is invented
bool CManageAccountPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CAccountPage::Open(InPackage))
        return false;
    magma::Page *MessageBox = (magma::Page *)FindArea(Manager->FindPackage("system_PC"), "P_MsgBox");
    if (!MessageBox)
        return false;
    MessageBox->PushHandler(CPageListener::Handler);
    bOpened = true;
    return true;
}

// CManageAccountPage::SetTexts: the keys are those of the localization files, the name is invented
void CManageAccountPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"AuthenticationMenu", L"ManageTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_LoginTab", L"AuthenticationMenu", L"LoginCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_CreateAccountTab", L"AuthenticationMenu", L"CreateAccountCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_ManageAccountTab", L"AuthenticationMenu", L"ManageAccountCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Login", L"AuthenticationMenu", L"UserNameCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Password", L"AuthenticationMenu", L"PasswordCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_NewPassword", L"AuthenticationMenu", L"NewPasswordCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_NewPasswordConfirm", L"AuthenticationMenu", L"ConfirmPasswordCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, ModifyButton, L"AuthenticationMenu", L"ModifyAccountCaption", L"Localization\\PreGame_PC", true);
}

// CManageAccountPage::OnPageActivated: empties the boxes, the name is invented
bool CManageAccountPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        GOnlineServiceLost = false;
        CreateOnlineManager();
        SetOnlinePlayerName(*((AEPlayerController *)Manager->GetController())->playerInfo->PlayerName);
        UserName->SetText(L"");
        CurrentPassword->SetText(L"");
        NewPassword->SetText(L"");
        ConfirmPassword->SetText(L"");
        magma::SelectDefaultWidget(Page);
    }
    return false;
}

// CManageAccountPage::OnActivate: checks what was typed and sends it, the name is invented
bool CManageAccountPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    if (Widget.GetId() == ModifyButton) {
        if (!IsAccountTextValid(UserName->GetText().c_str(), false)) {
            ((CMenuManagerProgress *)Manager)->ShowNotice(9, Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"AUTHENTICATION", L"CreateAccountNameMalformed", L"Localization\\PreGame_PC", 0, 0, 1),
                        2, 0);
            return true;
        }
        if (!IsAccountTextValid(CurrentPassword->GetText().c_str(), true) ||
            !IsAccountTextValid(NewPassword->GetText().c_str(), true)) {
            ((CMenuManagerProgress *)Manager)->ShowNotice(9, Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"AUTHENTICATION", L"CreateAccountPwdMalformed", L"Localization\\PreGame_PC", 0, 0, 1),
                        2, 0);
            return true;
        }
        if (NewPassword->GetText() != ConfirmPassword->GetText()) {
            ((CMenuManagerProgress *)Manager)->ShowNotice(13, Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                        Localize(L"AUTHENTICATION", L"ModifyAccountPasswordMismatch", L"Localization\\PreGame_PC", 0, 0, 1),
                        2, 0);
            return true;
        }
        ClearOnlineError();
        FString Progress = FString::Printf(
            Localize(L"AUTHENTICATION", L"LoginProgressCaption", L"Localization\\PreGameMenus", 0, 0, 1),
            UserName->GetText().c_str());
        SetAccountName(UserName->GetText().c_str());
        SetAccountPassword(CurrentPassword->GetText().c_str());
        SetNewAccountPassword(NewPassword->GetText().c_str());
        if (!IsOnlineServiceActive() && StartOnlineService())
            ((CMenuManagerProgress *)Manager)->ShowProgress(true, *Progress, 0);
        bRequested = true;
        Request = REQUEST_Modify;
    }
    return false;
}
