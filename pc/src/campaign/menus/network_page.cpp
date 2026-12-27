// network_page.cpp -- the page that chooses between the local network and the internet
#include "network_page.h"
#include "lan_menu_page.h"
#include "login_page.h"
#include "session_calls.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// COnlinePage::COnlinePage
COnlinePage::COnlinePage(CMenuManager *InManager)
    : CMenuPage(InManager), NoticePage(0), ProfileText(0), Menu(0), LanPage(new(L"Menus") CLanMenuPage(InManager)),
      LoginPage(new(L"Menus") CLoginPage(InManager)), bFirst(true), bVideoStarted(false), bNoticeShown(false)
{
}

// COnlinePage::Close
bool COnlinePage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Menu = 0;
        ProfileText = 0;
        LanPage->Close();
        LoginPage->Close();
        bVideoStarted = false;
    }
    return true;
}

// COnlinePage::Show
void COnlinePage::Show(bool bShow)
{
    bVideoStarted = false;
    CMenuPage::Show(bShow);
}

// COnlinePage::OnPageDeactivated
bool COnlinePage::OnPageDeactivated(magma::Page *InPage)
{
    if (bFirst)
        bVideoStarted = false;
    return false;
}

// COnlinePage::~COnlinePage
COnlinePage::~COnlinePage()
{
    Close();
    delete LanPage;
    delete LoginPage;
}

// COnlinePage::Open
bool COnlinePage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CMenuPage::Open(InPackage))
        return false;
    Menu->selectsHovered = true;
    if (!LanPage->Open(InPackage))
        return false;
    if (!LoginPage->Open(InPackage))
        return false;
    bOpened = true;
    return true;
}

// COnlinePage::OnPageTick: the notice makes way for the login
bool COnlinePage::OnPageTick(magma::Page *InPage, FLOAT Seconds)
{
    if (bNoticeShown == true) {
        if (0.0f < NoticeSeconds) {
            NoticeSeconds -= Seconds;
        } else {
            Manager->ShowPage(NoticePage, false, false, 0);
            bNoticeShown = false;
            bFirst = false;
            GOnlineSession = 1;
            LoginPage->Show(true);
        }
    }
    return false;
}

// COnlinePage::ShowLogin
void COnlinePage::ShowLogin()
{
    bFirst = false;
    GOnlineSession = 1;
    LoginPage->Show(true);
}

// COnlinePage::FindWidgets
bool COnlinePage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::OnlinePage);
    if (!Page)
        return false;
    NoticePage = (magma::Page *)FindArea(Package, RatingNoticePage);
    if (!NoticePage)
        return false;
    ProfileText = (magma::Text *)FindContent(Page, NetworkProfileNameText);
    if (!ProfileText)
        return false;
    Menu = (magma::List *)FindContent(Page, NetworkMenu);
    if (Menu)
        return true;
    return false;
}

// COnlinePage::OnActivate
bool COnlinePage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    if (Widget.GetId() == NetworkMenu) {
        switch (Menu->selected) {
        case LocalNetwork:
            GOnlineSession = 0;
            bFirst = false;
            LanPage->Show(true);
            bHandled = true;
            break;
        case Internet:
            ShowLogin();
            break;
        case Settings:
            bFirst = false;
            Manager->ShowSettings(true);
            bHandled = true;
            break;
        case Profiles:
            bFirst = false;
            ((CPreGameMenuManager *)Manager)->ShowProfiles(true);
            bHandled = true;
            break;
        }
    }
    return bHandled;
}

// COnlinePage::SetTexts
void COnlinePage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MainMenuCoop", L"MainMenuCoopTitle", L"Localization\\PreGame_PC", true);
    FString Label(Localize(L"Misc", L"CurrentProfile", L"Localization\\PreGame_PC", 0, 0, 1));
    Label += L":";
    ((magma::Text *)FindContent(Page, "L_ProfileName"))->SetText(*Label);
    Menu->AddLine(Localize(L"MainMenuCoop", L"LanCaption", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MainMenuCoop", L"OnlineCaption", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MainMenuCoop", L"SettingsCaption", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuSolo", L"ProfileManagement", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    SetWidgetText(NoticePage, "L_Title", L"ESRB", L"Title", L"Localization\\PreGame_PC", true);
    SetWidgetText(NoticePage, "L_ESRB_Notice", L"ESRB", L"Notice", L"Localization\\PreGame_PC", true);
}

// COnlinePage::OnPageActivated: goes straight on when another program asked for a session
bool COnlinePage::OnPageActivated(magma::Page *InPage)
{
    bFirst = true;
    if (InPage->GetId().value && Page->GetId().value) {
        if (IsSessionRequested()) {
            if (!IsSessionInvited() && !((CPreGameMenuManager *)Manager)->IsHostRequested() &&
                !((CPreGameMenuManager *)Manager)->IsConnectRequested(0)) {
                bFirst = false;
                LanPage->Show(true);
            } else {
                bFirst = false;
                GOnlineSession = 1;
                LoginPage->Show(true);
            }
        } else if (IsOnlineServiceActive()) {
            LeaveOnlineService();
        }
        if (!bVideoStarted) {
            Manager->GetEngine()->bCanStopVideo = 0;
            Manager->ShowBackVideo(false);
            {
                CMenuManager *Menus = Manager;
                FString Name(L"back_menu_PC_Coop.bik");
                Menus->Movies->Play(Name, false, true, true, false);
            }
            Manager->Movies->SetPage(Page);
            bVideoStarted = true;
        }
        if (ProfileText) {
            FString Name = Manager->ProfileName.Caps();
            ProfileText->SetText(*Name);
        }
    }
    if (!IsCoopSessionRunning())
        StartCoopSession(Manager->GetEngine(), 1);
    return false;
}
