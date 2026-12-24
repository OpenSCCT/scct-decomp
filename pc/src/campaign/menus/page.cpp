// page.cpp -- opening, closing and showing a page of the menus
#include "page.h"
#include "../core/app_text.h"

extern const magma::Id BackButton;  // B_Back
extern const magma::Id ExitButton;  // B_Exit

// CMenuPage::Close
bool CMenuPage::Close()
{
    if (bOpened) {
        Package = 0;
        Page = 0;
    }
    return true;
}

// CMenuPage::Show
void CMenuPage::Show(bool bShow)
{
    if (!Page)
        return;
    if (bShow) {
        if (!IsShown()) {
            magma::SelectDefaultWidget(Page);
            Manager->ShowPage(Page, true, true, 0);
        }
    } else if (IsShown()) {
        Manager->ShowPage(Page, false, true, 0);
    }
}

// CMenuPage::IsShown
bool CMenuPage::IsShown()
{
    return Manager->IsTopPage(Page);
}

// CMenuPage::OnEscape
bool CMenuPage::OnEscape(magma::Widget &)
{
    bool bHandled = false;
    if (IsShown()) {
        Show(false);
        bHandled = true;
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}

// CMenuPage::OnMouseEnter
bool CMenuPage::OnMouseEnter(magma::Widget &Widget)
{
    if (Widget.id == BackButton)
        Hint.SetText(Localize("Misc", "PreviousMenu", L"Localization\\PreGame_PC", 0, 0, 1));
    else if (Widget.id == ExitButton)
        Hint.SetText(Localize("Misc", "ExitGame", L"Localization\\PreGame_PC", 0, 0, 1));
    else
        return false;
    Hint.ShowUnder(Widget);
    return true;
}

// CMenuPage::OnMouseLeave
bool CMenuPage::OnMouseLeave(magma::Widget &Widget)
{
    if (Widget.GetId() == BackButton || Widget.GetId() == ExitButton)
        Hint.Hide();
    return true;
}

// CMenuPage::OnPagePushed
bool CMenuPage::OnPagePushed(magma::Page *InPage, magma::Page *)
{
    if (InPage->id == Page->GetId()) {
        Hint.Hide();
        return true;
    }
    return false;
}

// CMenuPage::OnPagePopped
bool CMenuPage::OnPagePopped(magma::Page *InPage, magma::Page *)
{
    if (InPage->id == Page->GetId()) {
        magma::SelectDefaultWidget(Page);
        return true;
    }
    return false;
}

// CMenuPage::CMenuPage
CMenuPage::CMenuPage(CMenuManager *InManager)
    : Manager(InManager), Hint(InManager), Package(0), Page(0), bOpened(false)
{
}

// CMenuPage::~CMenuPage
CMenuPage::~CMenuPage()
{
    CMenuPage::Close();
}

// CMenuPage::Open
bool CMenuPage::Open(magma::Package *InPackage)
{
    if (bOpened)
        return true;
    Package = InPackage;
    if (!Package)
        return false;
    if (!FindWidgets())
        return false;
    SetTexts();
    Hint.Open(Page);
    Manager->AddCursor(Page);
    Page->PushWidgetHandler(CWidgetListener::Handler);
    Page->PushHandler(CPageListener::Handler);
    Page->PushWidgetHandler(Manager->SoundHandler);
    return true;
}
