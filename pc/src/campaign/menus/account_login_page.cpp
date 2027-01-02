// account_login_page.cpp -- the page for the login to the online service
#include "login_page_views.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// CLoginPage::CLoginPage: the class is named after the page P_Login
CLoginPage::CLoginPage(CMenuManager *InManager)
    : CAccountPage(InManager), UserName(0), Password(0), RememberPassword(0), AutomaticLogin(0), LastLogins(0),
      CreatePage(new CCreateAccountPage(InManager)), ManagePage(new CManageAccountPage(InManager)), bLoginTried(false)
{
}

// CLoginPage::~CLoginPage: the class is named after the page P_Login
CLoginPage::~CLoginPage()
{
    delete CreatePage;
    delete ManagePage;
}

// CLoginPage::SetTexts: the keys are those of the localization files, the name is invented
void CLoginPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"AuthenticationMenu", L"LoginTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "B_LoginTab", L"AuthenticationMenu", L"LoginCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, CreateAccountTab, L"AuthenticationMenu", L"CreateAccountCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, ManageAccountTab, L"AuthenticationMenu", L"ManageAccountCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Login", L"AuthenticationMenu", L"UserNameCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, "L_Password", L"AuthenticationMenu", L"PasswordCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, LoginRememberButton, L"AuthenticationMenu", L"RememberPasswordCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, LoginAutomaticButton, L"AuthenticationMenu", L"AutomaticLoginCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, LoginButton, L"AuthenticationMenu", L"LoginCaption", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, RemoveLoginButton, L"AuthenticationMenu", L"RemoveCaption", L"Localization\\PreGame_PC", true);
}

// CLoginPage::Close: closes the other two pages for accounts as well, the name is invented
bool CLoginPage::Close()
{
    if (bOpened) {
        CAccountPage::Close();
        CreatePage->Close();
        ManagePage->Close();
    }
    return true;
}

// CLoginPage::ListAccounts: fills the list with the names that were used before, the name is invented
void CLoginPage::ListAccounts()
{
    TCHAR Name[16];
    TCHAR AccountPassword[17];

    LastLogins->Clear();
    Accounts->LoadConfig(0, 0, 0);
    INT Count = Accounts->GetAccountCount();
    LastLogins->SetSelectionFlags(true, true);
    for (INT i = 0; i < Count; i++) {
        Accounts->GetAccount(i, Name, AccountPassword);
        Name[15] = 0;
        AccountPassword[16] = 0;
        AddNumberedLine(LastLogins, Name, i);
    }
}

// CLoginPage::OnPageDeactivated: takes the progress message away with the message box, the name is invented
bool CLoginPage::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == magma::HashName("P_MsgBox")) {
        if (bMessageShown) {
            bMessageShown = false;
            ((CMenuManagerProgress *)Manager)->ShowProgress(false, 0, 0);
        }
    }
    return false;
}

// CLoginPage::OnSetFocus: a text box takes all keys, the name is invented
bool CLoginPage::OnSetFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == LoginNameBox || Widget.GetId() == LoginPasswordBox) {
        Manager->GetController()->translateMagmaKeys = 0;
        return true;
    }
    return false;
}

// CLoginPage::OnKillFocus: gives the keys back, the name is invented
bool CLoginPage::OnKillFocus(magma::Widget &Widget)
{
    if (Widget.GetId() == LoginNameBox || Widget.GetId() == LoginPasswordBox) {
        Manager->GetController()->translateMagmaKeys = 1;
        return true;
    }
    return false;
}

// CLoginPage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CLoginPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(LoginPage);
    if (!Page)
        return false;
    UserName = (CEditText *)Page->FindChild(LoginNameBox)->content;
    if (!UserName)
        return false;
    UserName->filter = IsAccountNameKey;
    Password = (CEditText *)Page->FindChild(LoginPasswordBox)->content;
    if (!Password)
        return false;
    LastLogins = (magma::List *)Page->FindChild(LastLoginList)->content;
    if (!LastLogins)
        return false;
    LastLogins->selectsHovered = false;
    LastLogins->pressesOnDblClick = false;
    Password->SetMask(L'*');
    Password->filter = IsAccountPasswordKey;
    UserName->SetLimit(15);
    RememberPassword = (magma::CheckButton *)FindChild(Page, LoginRememberButton);
    if (!RememberPassword)
        return false;
    AutomaticLogin = (magma::CheckButton *)Page->FindChild(LoginAutomaticButton);
    if (!AutomaticLogin)
        return false;
    return true;
}

// CLoginPage::Open: hears about the message box and opens the other two pages, the name is invented
bool CLoginPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CAccountPage::Open(InPackage))
        return false;
    magma::Page *MessageBox = (magma::Page *)FindArea(Manager->FindPackage("system_PC"), "P_MsgBox");
    if (!MessageBox)
        return false;
    MessageBox->PushHandler(CPageListener::Handler);
    if (!CreatePage->Open(InPackage))
        return false;
    if (!ManagePage->Open(InPackage))
        return false;
    bOpened = true;
    return true;
}

// CLoginPage::OnActivate: logs in or forgets an account, the name is invented
bool CLoginPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (LoginButton == Widget.GetId()) {
        ClearOnlineError();
        FString Progress = FString::Printf(
            Localize(L"AUTHENTICATION", L"LoginProgressCaption", L"Localization\\PreGameMenus", 0, 0, 1),
            UserName->GetText().c_str());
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
        if (!IsOnlineServiceActive()) {
            SetAccountName(UserName->GetText().c_str());
            SetAccountPassword(Password->GetText().c_str());
            if (StartOnlineService())
                ((CMenuManagerProgress *)Manager)->ShowProgress(true, *Progress, 0);
        }
        bRequested = true;
        GOnlineSession = 1;
        Request = REQUEST_Login;
        bSavesPassword = RememberPassword->checked;
        bAutomaticLogin = AutomaticLogin->checked;
        bLoginTried = true;
        bHandled = true;
    } else if (Widget.GetId() == RemoveLoginButton) {
        if (LastLogins->IsEmpty())
            return false;
        if (LastLogins->selected != magma::List::None) {
            INT Account = GetLineNumber(LastLogins, LastLogins->selected);
            if (Account >= 0) {
                Accounts->RemoveAccount(Account);
                LastLogins->RemoveLine(LastLogins->selected);
            }
            LastLogins->Clear();
            ListAccounts();
        }
    }
    return bHandled;
}

// CLoginPage::OnPageTick: without a name or a password there is nothing to remember, the name is invented
bool CLoginPage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (!(InPage->GetId() == Page->GetId()))
        return false;
    if (appStrlen(Password->GetText().c_str()) < 1 || appStrlen(UserName->GetText().c_str()) < 1) {
        RememberPassword->SetChecked(false);
        AutomaticLogin->SetChecked(false);
    }
    return CAccountPage::OnPageTick(InPage, Seconds);
}

// CLoginPage::OnPageActivated: fills the page and logs in with the account marked for it, the name is invented
bool CLoginPage::OnPageActivated(magma::Page *InPage)
{
    TCHAR Name[16];
    TCHAR AccountPassword[17];

    if (InPage->id == Page->GetId()) {
        GOnlineServiceLost = false;
        CreateOnlineManager();
        SetOnlinePlayerName(*((AEPlayerController *)Manager->GetController())->playerInfo->PlayerName);
        UserName->SetText(L"");
        Password->SetText(L"");
        RememberPassword->SetChecked(false);
        AutomaticLogin->SetChecked(false);
        ListAccounts();
        magma::SelectDefaultWidget(Page);
        INT Index = Accounts->GetAutoLoginIndex();
        if (!bLoginTried && Index != -1 && Index < Accounts->GetAccountCount()) {
            Accounts->GetAccount(Index, Name, AccountPassword);
            Name[15] = 0;
            AccountPassword[16] = 0;
            UserName->SetText(Name);
            Password->SetText(AccountPassword);
            bSavesPassword = true;
            bAutomaticLogin = true;
            if (!IsOnlineServiceActive()) {
                SetAccountName(Name);
                SetAccountPassword(AccountPassword);
                Request = REQUEST_Login;
                if (StartOnlineService()) {
                    FString Progress = FString::Printf(
                        Localize(L"AUTHENTICATION", L"LoginProgressCaption", L"Localization\\PreGameMenus", 0, 0, 1),
                        UserName->GetText().c_str());
                    ((CMenuManagerProgress *)Manager)->ShowProgress(true, *Progress, 0);
                }
            }
            bLoginTried = true;
            bRequested = true;
            return true;
        }
    }
    return false;
}

// CLoginPage::OnMouseUp: a name of the list fills the boxes, the name is invented
bool CLoginPage::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Widget.GetId() == LastLoginList) {
        INT Line = LastLogins->FindPart(Event.position);
        if (Line < 0)
            return false;
        LastLogins->Select(Line, false, false);
        INT Account = GetLineNumber(LastLogins, Line);
        if (Account >= 0) {
            TCHAR Name[16];
            TCHAR AccountPassword[17];
            Accounts->GetAccount(Account, Name, AccountPassword);
            Name[15] = 0;
            AccountPassword[16] = 0;
            UserName->SetText(Name);
            Password->SetText(AccountPassword);
            bool bRemembered = Accounts->HasPassword(Account);
            bool bAutomatic = Account == Accounts->GetAutoLoginIndex();
            RememberPassword->SetChecked(bRemembered);
            AutomaticLogin->SetChecked(bAutomatic);
        }
        return true;
    }
    if (Widget.GetId() == LoginRememberButton) {
        if (AutomaticLogin->checked) {
            RememberPassword->SetChecked(false);
            return false;
        }
        if (appStrlen(Password->GetText().c_str()) < 1 || appStrlen(UserName->GetText().c_str()) < 1)
            RememberPassword->SetChecked(true);
        return false;
    }
    if (Widget.GetId() == LoginAutomaticButton) {
        if (!AutomaticLogin->checked)
            RememberPassword->SetChecked(true);
        return true;
    }
    return false;
}
