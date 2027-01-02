// manage_game_page.cpp -- the page on which the host changes the options of a match
#include "manage_game_page.h"
#include "match_settings.h"
#include "session_calls.h"
#include "widget_access.h"

// CManageGamePage::CManageGamePage: the class is named after the title of the page
CManageGamePage::CManageGamePage(CMenuManager *InManager)
    : CMenuPage(InManager), bOnline(false), OptionList(new CMatchOptionList(InManager))
{
}

// CManageGamePage::~CManageGamePage: the class is named after the title of the page
CManageGamePage::~CManageGamePage()
{
    delete OptionList;
    OptionList = 0;
}

// CManageGamePage::Open: the name is invented
bool CManageGamePage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CMenuPage::Open(InPackage))
        return false;
    bOpened = true;
    return true;
}

// CManageGamePage::SetTexts: the keys are those of the localization files, the name is invented
void CManageGamePage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"ManageGame", L"ManageTitle", L"Localization\\PreGame_PC", true);
    SetWidgetText(Page, ManageGameAcceptButton, L"CoopCommon", L"AcceptCaption", L"Localization\\PreGame_PC", true);
}

// CManageGamePage::Show: fills the list when the page appears, the name is invented
void CManageGamePage::Show(bool bShow)
{
    if ((bShow && !IsShown()) || (!bShow && IsShown()))
        OptionList->Show(bShow, bOnline, false, false);
    CMenuPage::Show(bShow);
    magma::SelectDefaultWidget(Page);
}

// CManageGamePage::FindWidgets: the names of the widgets are the program's, that of the method is invented
bool CManageGamePage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(ManageGamePage);
    if (!Page)
        return false;
    return OptionList->FindWidgets(Page);
}

// CManageGamePage::OnActivate: gives the running match the new options, the name is invented
bool CManageGamePage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled;
    if (ManageGameAcceptButton == Widget.GetId()) {
        if (IsCoopSessionRunning() && IsMatchHost()) {
            FMatchSettings Settings;
            if (GetMatchSettings(&Settings)) {
                OptionList->Store(&Settings);
                SetMatchSettings(&Settings);
                Show(false);
                if (bOnline)
                    PublishMatchSettings(&Settings);
            }
        }
        bHandled = true;
    } else {
        bHandled = OptionList->OnActivate(Widget);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CManageGamePage::OnPageActivated: shows the options of the running match, the name is invented
bool CManageGamePage::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == ManageGamePage) {
        FMatchSettings Settings;
        if (GetMatchSettings(&Settings))
            OptionList->Load(&Settings);
    }
    return false;
}
