// lan_menu_page.cpp -- the page to join or to create a cooperative session
#include "lan_menu_page.h"
#include "session_list_page.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "session_calls.h"

// CLanMenuPage::CLanMenuPage
CLanMenuPage::CLanMenuPage(CMenuManager *InManager)
    : CMenuPage(InManager), Sessions(new(L"Menus") CSessionListPage(InManager)), Menu(0), unk_48(2)
{
}

// CLanMenuPage::SetTexts
void CLanMenuPage::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"CoopCommon", L"MainTitleLan", L"Localization\\PreGame_PC", true);
    Menu->AddLine(Localize(L"CoopCommon", L"JoinCaption", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"CoopCommon", L"CreateCaption", L"Localization\\PreGame_PC", 0, 0, 1), 0);
}

// CLanMenuPage::Close
bool CLanMenuPage::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Menu = 0;
        Sessions->Close();
    }
    return true;
}

// CLanMenuPage::OnMessageAccepted
void CLanMenuPage::OnMessageAccepted(INT Message)
{
}

// CLanMenuPage::OnPageActivated
bool CLanMenuPage::OnPageActivated(magma::Page *InPage)
{
    if (IsSessionRequested())
        Sessions->Show(true);
    return false;
}

// CLanMenuPage::~CLanMenuPage
CLanMenuPage::~CLanMenuPage()
{
    Close();
    delete Sessions;
    Sessions = 0;
}

// CLanMenuPage::FindWidgets
bool CLanMenuPage::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::LanMenuPage);
    if (!Page)
        return false;
    Menu = (magma::List *)FindContent(Page, LanMenuList);
    return Menu ? true : false;
}

// CLanMenuPage::Open
bool CLanMenuPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    if (!CMenuPage::Open(InPackage))
        return false;
    Menu->selectsHovered = true;
    Sessions->Open(InPackage);
    bOpened = true;
    return true;
}

// CLanMenuPage::OnActivate
bool CLanMenuPage::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    bool bHandled = false;
    magma::Id Id = Widget.id;
    if (Id == LanMenuList) {
        switch (Menu->selected) {
        case 0:
            Sessions->Show(true);
            bHandled = true;
            break;
        case 1:
            Sessions->SetCreatesSession();
            Sessions->Show(true);
            bHandled = true;
            break;
        }
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}
