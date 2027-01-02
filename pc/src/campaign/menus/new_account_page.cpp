// new_account_page.cpp -- the page for making an account of the online service
#include "new_account_page.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// CCreateAccountPage::CCreateAccountPage: the class is named after the page P_CreateAccount
CCreateAccountPage::CCreateAccountPage(CMenuManager *InManager)
    : CAccountPage(InManager), UserName(0), Password(0), RememberPassword(0), AutomaticLogin(0),
      TermsPage(new(L"Menus") CTermsPage(InManager))
{
}

// CCreateAccountPage::SetTexts: the keys are those of the localization files, the name is invented
void CCreateAccountPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"AuthenticationMenu", L"CreateTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_LoginTab", L"AuthenticationMenu", L"LoginCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_CreateAccountTab", L"AuthenticationMenu", L"CreateAccountCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_ManageAccountTab", L"AuthenticationMenu", L"ManageAccountCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Login", L"AuthenticationMenu", L"UserNameCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Password", L"AuthenticationMenu", L"PasswordCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_PasswordConfirm", L"AuthenticationMenu", L"ConfirmPasswordCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, RememberPasswordButton, L"AuthenticationMenu", L"RememberPasswordCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, AutomaticLoginButton, L"AuthenticationMenu", L"AutomaticLoginCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, CreateAccountButton, L"AuthenticationMenu", L"CreateAccountCaption", L"Localization\\PreGame_PC", true);
}

// CCreateAccountPage::Close: closes the terms of use as well, the name is invented
bool CCreateAccountPage::Close()
{
    if (bOpened) {
        CAccountPage::Close();
        TermsPage->Close();
    }
    return true;
}

// CCreateAccountPage::~CCreateAccountPage: the class is named after the page P_CreateAccount
CCreateAccountPage::~CCreateAccountPage()
{
    Close();
    delete TermsPage;
}

// CCreateAccountPage::OnPageDeactivated: takes the progress message away with the message box, the name is invented
bool CCreateAccountPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == magma::HashName("P_MsgBox")) {
        if (bMessageShown) {
            bMessageShown = false;
            ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
        }
    }
    return false;
}

// CCreateAccountPage::OnSetFocus: a text box takes all keys, the name is invented
bool CCreateAccountPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == NewUserNameBox || Widget.GetId() == NewAccountPasswordBox ||
        Widget.GetId() == RepeatedPasswordBox) {
        Manager->GetController()->translateMagmaKeys = 0;
        return true;
    }
    return false;
}

// CCreateAccountPage::OnKillFocus: gives the keys back, the name is invented
bool CCreateAccountPage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == NewUserNameBox || Widget.GetId() == NewAccountPasswordBox ||
        Widget.GetId() == RepeatedPasswordBox) {
        Manager->GetController()->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CCreateAccountPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CCreateAccountPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(CreateAccountPage);
    if (!Page)
        return false;
    UserName = (CEditText *)Page->FindChild(NewUserNameBox)->content;
    if (!UserName)
        return false;
    UserName->filter = IsAccountNameKey;
    Password = (CEditText *)FindChild(Page, NewAccountPasswordBox)->content;
    if (!Password)
        return false;
    Password->SetMask(L'*');
    Password->filter = IsAccountPasswordKey;
    UserName->SetLimit(15);
    RememberPassword = (magma::CheckButton *)Page->FindChild(RememberPasswordButton);
    if (!RememberPassword)
        return false;
    AutomaticLogin = (magma::CheckButton *)Page->FindChild(AutomaticLoginButton);
    if (!AutomaticLogin)
        return false;
    RepeatedPassword = (CEditText *)FindChild(Page, RepeatedPasswordBox)->content;
    if (!RepeatedPassword)
        return false;
    RepeatedPassword->SetMask(L'*');
    RepeatedPassword->filter = IsAccountPasswordKey;
    return true;
}

// CCreateAccountPage::Open: hears about the message box as well, the name is invented
bool CCreateAccountPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CAccountPage::Open(InPackage))
        return false;
    if (!TermsPage->Open(InPackage))
        return false;
    magma::Page *MessageBox = (magma::Page *)FindArea(Manager->FindPackage("system_PC"), "P_MsgBox");
    if (!MessageBox)
        return false;
    MessageBox->PushHandler(CPageListener::Handler);
    bOpened = true;
    return true;
}

// CCreateAccountPage::OnActivate: checks what was typed and shows the terms of use, the name is invented
bool CCreateAccountPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (CreateAccountButton == Widget.GetId()) {
        ClearOnlineError();
        if (!IsAccountTextValid(UserName->GetText().c_str(), false)) {
            bMessageShown = true;
            ((CMenuManagerProgress *)Manager)->ShowNotice(9,
                Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                Localize(L"AUTHENTICATION", L"CreateAccountNameMalformed", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0);
            return true;
        }
        if (!IsAccountTextValid(Password->GetText().c_str(), true)) {
            bMessageShown = true;
            ((CMenuManagerProgress *)Manager)->ShowNotice(9,
                Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                Localize(L"AUTHENTICATION", L"CreateAccountPwdMalformed", L"Localization\\PreGame_PC", 0, 0, 1), 2, 0);
            return true;
        }
        if (Password->GetText() != RepeatedPassword->GetText()) {
            ((CMenuManagerProgress *)Manager)->ShowNotice(13,
                Localize(L"CoopCommon", L"MainTitleOnline", L"Localization\\PreGame_PC", 0, 0, 1),
                Localize(L"AUTHENTICATION", L"ModifyAccountPasswordMismatch", L"Localization\\PreGame_PC", 0, 0, 1),
                2, 0);
            return true;
        }
        SetAccountName(UserName->GetText().c_str());
        SetAccountPassword(Password->GetText().c_str());
        TermsPage->Show(true);
        GOnlineSession = 1;
        bRequested = true;
        Request = REQUEST_Create;
        bSavesPassword = RememberPassword->checked;
        bAutomaticLogin = AutomaticLogin->checked;
        bHandled = true;
    }
    return bHandled;
}

// CCreateAccountPage::OnPageTick: without a name or a password there is nothing to remember, the name is invented
bool CCreateAccountPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (!(InPage->GetId() == Page->GetId()))
        return false;
    if (appStrlen(Password->GetText().c_str()) < 1 || appStrlen(UserName->GetText().c_str()) < 1) {
        RememberPassword->SetChecked(false);
        AutomaticLogin->SetChecked(false);
    }
    return CAccountPage::OnPageTick(InPage, Seconds);
}

// CCreateAccountPage::OnMouseUp: an automatic login needs the password, the name is invented
bool CCreateAccountPage::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Widget.GetId() == RememberPasswordButton) {
        if (AutomaticLogin->checked) {
            RememberPassword->SetChecked(false);
            return false;
        }
        if (appStrlen(Password->GetText().c_str()) < 1 || appStrlen(UserName->GetText().c_str()) < 1)
            RememberPassword->SetChecked(true);
    } else if (Widget.GetId() == AutomaticLoginButton) {
        if (!AutomaticLogin->checked)
            RememberPassword->SetChecked(true);
        return true;
    }
    return false;
}

// CCreateAccountPage::OnPageActivated: empties the boxes, and starts once the terms are accepted, the name is invented
bool CCreateAccountPage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->id == Page->GetId()) {
        GOnlineServiceLost = false;
        CreateOnlineManager();
        SetOnlinePlayerName(*((AEPlayerController *)Manager->GetController())->playerInfo->PlayerName);
        UserName->SetText(L"");
        Password->SetText(L"");
        RepeatedPassword->SetText(L"");
        magma::SelectDefaultWidget(Page);
    }
    if (TermsPage->bAccepted && !IsOnlineServiceActive()) {
        TermsPage->bAccepted = false;
        if (StartOnlineService()) {
            FString Progress = FString::Printf(
                Localize(L"AUTHENTICATION", L"LoginProgressCaption", L"Localization\\PreGameMenus", 0, 0, 1),
                GetAccountName());
            ((CMenuManagerProgress *)Manager)->ShowProgress(true, *Progress, 0);
        }
    }
    return false;
}
