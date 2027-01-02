// settings_base_page.cpp -- what the pages of the settings have in common
#include "settings_base_page.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"

// CSettingsPage::CSettingsPage: nothing is changed at first; the class name is invented
CSettingsPage::CSettingsPage(CMenuManager *InManager) : CMenuPage(InManager)
{
    bChanged = false;
}

// CSettingsPage::~CSettingsPage: closes the page; the class name is invented
CSettingsPage::~CSettingsPage()
{
    if (bOpened)
        CSettingsPage::Close();
}

// CSettingsPage::Open: opens the page once; class and method names are invented
bool CSettingsPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage))
        bResult = true;
    return bResult;
}

// CSettingsPage::OnMessageAccepted: saves the settings and leaves the page; class and method names are invented
void CSettingsPage::OnMessageAccepted(INT Message)
{
    if (Message == MESSAGE_SaveSettings) {
        GetSettings()->SaveSettings();
        Show(false);
    }
}

// CSettingsPage::OnMessageCanceled: takes the changes back and leaves the page; class and method names are invented
void CSettingsPage::OnMessageCanceled(INT Message)
{
    if (Message == MESSAGE_SaveSettings) {
        GetSettings()->RestoreSettings();
        Show(false);
    }
}

// CSettingsPage::OnEscape: asks whether to save when something is changed; class and method names are invented
bool CSettingsPage::OnEscape(magma::Widget &Widget)
{
    if (GetSettings()->AreSettingsChanged()) {
        ShowMessage(MESSAGE_SaveSettings,
                    Localize(L"MenuSettings", L"SaveBeforeQuitTitle", L"Localization\\PreGame_PC", 0, 0, 1),
                    Localize(L"MenuSettings", L"SaveBeforeQuitMsg", L"Localization\\PreGame_PC", 0, 0, 1), 8, 1);
        return true;
    }
    CMenuPage::OnEscape(Widget);
    return true;
}
