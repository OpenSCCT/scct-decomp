// keypad_menu.cpp -- the page with the keypad of a door
#include "keypad_menu.h"
#include "menu_manager_views.h"

// CKeypadMenu::Close -- lets go of the page. All names of the class are invented.
bool CKeypadMenu::Close()
{
    if (bOpened) {
        bShown = false;
        Page = 0;
        bOpened = false;
    }
    return true;
}

// CKeypadMenu::IsShown -- whether the page is on the screen or about to be. The name is invented.
bool CKeypadMenu::IsShown()
{
    return Manager->IsTopPage(Page) || bShown;
}

// CKeypadMenu::OnPageActivated -- gives the player a pointer in the middle of the screen. The name is invented.
bool CKeypadMenu::OnPageActivated(magma::Page *InPage)
{
    APlayerController *Controller = Manager->GetController();
    Controller->bUseCursor = 1;
    ((CMenuManagerView *)Manager)->CenterCursor();
    return false;
}

// CKeypadMenu::OnPageDeactivated -- takes the pointer away. The name is invented.
bool CKeypadMenu::OnPageDeactivated(magma::Page *InPage)
{
    APlayerController *Controller = Manager->GetController();
    Controller->bUseCursor = 0;
    return false;
}

// CKeypadMenu::OnMouseDown -- leaves the mouse to the keypad itself. The name is invented.
bool CKeypadMenu::OnMouseDown(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    return false;
}

// CKeypadMenu::OnMouseUp -- leaves the mouse to the keypad itself. The name is invented.
bool CKeypadMenu::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    return false;
}

// CKeypadMenu::OnMouseMove -- leaves the mouse to the keypad itself. The name is invented.
bool CKeypadMenu::OnMouseMove(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    return false;
}

// CKeypadMenu::Hide -- takes the page off the screen. The name is invented.
void CKeypadMenu::Hide()
{
    if (Manager->IsTopPage(Page) || bShown)
        Manager->ShowPage(Page, false, true, 0);
    bShown = false;
}

// CKeypadMenu::CKeypadMenu -- knows no page yet. The name is invented.
CKeypadMenu::CKeypadMenu(CMenuManager *InManager) : Manager(InManager), Page(0), bOpened(false), bShown(false)
{
}

// CKeypadMenu::~CKeypadMenu -- closes the page. The name is invented.
CKeypadMenu::~CKeypadMenu()
{
    Close();
}

// CKeypadMenu::Open -- finds the page and listens to it. The name is invented.
bool CKeypadMenu::Open(magma::Package *Package)
{
    if (bOpened)
        return true;
    Page = (magma::Page *)Package->FindArea(KeyPadPage);
    if (!Page)
        return false;
    bShown = false;
    Manager->AddCursor(Page);
    Page->PushWidgetHandler(CWidgetListener::Handler);
    Page->PushHandler(CPageListener::Handler);
    bOpened = true;
    return true;
}
