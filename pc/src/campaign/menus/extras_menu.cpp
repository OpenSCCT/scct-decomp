// extras_menu.cpp -- the menu of extras
#include "extras_menu.h"
#include "movie_page.h"
#include "soundtrack_pages.h"
#include "widget_access.h"
#include "../core/app_text.h"

// CExtrasMenu::CExtrasMenu
CExtrasMenu::CExtrasMenu(CMenuManager *InManager)
    : CMenuPage(InManager), Menu(0)
{
    Composer = new(L"Menus") CComposerPage(InManager);
    Songs = new(L"Menus") CSongListPage(InManager);
    Movies = new(L"Menus") CMoviesPage(InManager);
}

// CExtrasMenu::SetTexts
void CExtrasMenu::SetTexts()
{
    SetWidgetText(Page, "L_Title", L"MenuExtras", L"Title", L"Localization\\PreGame_PC", true);
    Menu->AddLine(Localize(L"MenuExtras", L"Soundtrack", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuExtras", L"BioAmonTobin", L"Localization\\PreGame_PC", 0, 0, 1), 0);
    Menu->AddLine(Localize(L"MenuExtras", L"MovieTeaser", L"Localization\\PreGame_PC", 0, 0, 1), 0);
}

// CExtrasMenu::Close
bool CExtrasMenu::Close()
{
    if (bOpened) {
        CMenuPage::Close();
        Composer->Close();
        Songs->Close();
        Menu = 0;
    }
    return true;
}

// CExtrasMenu::~CExtrasMenu
CExtrasMenu::~CExtrasMenu()
{
    Close();
    delete Composer;
    delete Songs;
    delete Movies;
    Composer = 0;
    Songs = 0;
    Movies = 0;
}

// CExtrasMenu::Open
bool CExtrasMenu::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    bool bResult = false;
    if (CMenuPage::Open(InPackage)) {
        Composer->Open(InPackage);
        Songs->Open(InPackage);
        Movies->Open(InPackage);
        Menu->selectsHovered = true;
        bResult = true;
    }
    bOpened = bResult;
    return bResult;
}

// CExtrasMenu::OnActivate
bool CExtrasMenu::OnActivate(magma::Widget &Widget)
{
    if (CMenuPage::OnActivate(Widget))
        return true;
    magma::Id Id = Widget.id;
    if (Id == ExtrasList) {
        switch (Menu->selected) {
        case 0:
            Songs->Show(true);
            break;
        case 1:
            Composer->Show(true);
            break;
        case 2:
            Movies->SetMovie(CMoviesPage::Teaser);
            Movies->Show(true);
            break;
        }
    }
    Manager->bKeyHandled = false;
    return false;
}

// CExtrasMenu::OnPageActivated
bool CExtrasMenu::OnPageActivated(magma::Page *InPage)
{
    if (InPage->GetId() == ::ExtrasPage) {
        Manager->Movies->SetPage(Page);
        return true;
    }
    return false;
}

// CExtrasMenu::FindWidgets
bool CExtrasMenu::FindWidgets()
{
    Page = (magma::Page *)Package->FindArea(::ExtrasPage);
    if (!Page)
        return false;
    magma::Child *Child = Page->FindChild(ExtrasList);
    if (!Child)
        return false;
    Menu = (magma::List *)Child->content;
    return true;
}
