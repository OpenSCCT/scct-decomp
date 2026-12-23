// game_screen.cpp -- MgmScreen: construction, input handlers and closing
#include "../build.h"
#include "../core/containers.h"
#include "mgm_screen_types.h"
#include "mgm_menu_system.h"
#include "../magma/children.h"
#include "../magma/page_visitor.h"
#include "mgm_hud_context.h"
#include "../magma/files.h"
#include "../core/ansi_fstring.h"
#include "mgm_hud_pages.h"

void SelectDefaultWidget(MgmArea *Page);

// GetMgmScreen
MgmScreen *GetMgmScreen(INT Index)
{
    return GMgmScreens[Index];
}

// GetMgmScreenIndex
INT GetMgmScreenIndex()
{
    return GMgmScreenIndex;
}

// FindMgmArea
MgmArea *FindMgmArea(MgmPackage *Package, MgmId Id)
{
    return Package->FindArea(Id);
}

// FindMgmChild
MgmChild *FindMgmChild(MgmArea *Area, MgmId Id)
{
    return Area->FindChild(Id);
}

// FindMgmArea
MgmArea *FindMgmArea(MgmPackage *Package, const ANSICHAR *Name)
{
    return FindMgmArea(Package, MgmNameId(Name));
}

// FindMgmChild
MgmChild *FindMgmChild(MgmArea *Area, const ANSICHAR *Name)
{
    return FindMgmChild(Area, MgmNameId(Name));
}

// MgmScreen::PopWidgetHandler
void MgmScreen::PopWidgetHandler(MgmWidget *Widget)
{
    Widget->PopHandler();
    for (INT i = MaxWidgetHandlers - 1; i >= 0; i--) {
        if (HandledWidgets[i] == Widget) {
            HandledWidgets[i] = 0;
            break;
        }
    }
    NumWidgetHandlers--;
}

// GetMgmViewport
UViewport *GetMgmViewport()
{
    return GMgmMenuSystem->Viewport;
}

// MgmScreen::PopWidgetHandlers
void MgmScreen::PopWidgetHandlers()
{
    for (INT i = MaxWidgetHandlers - 1; i >= 0; i--) {
        if (HandledWidgets[i]) {
            GMgmScreens[GMgmScreenIndex]->PopWidgetHandler(HandledWidgets[i]);
            HandledWidgets[i] = 0;
        }
    }
}

// CloseMgmScreen: closes the front screen
bool CloseMgmScreen()
{
    if (GMgmScreenIndex == -1)
        return false;
    GMgmScreens[GMgmScreenIndex]->CloseScreen();
    MgmPageVisitor Visitor;
    Visitor.VisitPage(*GMgmScreens[GMgmScreenIndex]->Page);
    if (GMgmScreens[GMgmScreenIndex]->DeleteOnClose)
        delete GMgmScreens[GMgmScreenIndex];
    GMgmScreens[GMgmScreenIndex] = 0;
    GMgmScreenIndex--;
    GMgmMenuSystem->Pages.PopPage(false, 0);
    return true;
}

// MgmScreen::PushPageHandler
void MgmScreen::PushPageHandler(MgmPageHandlerReference Handler)
{
    Page->PushHandler(Handler);
    NumPageHandlers++;
}

// MgmScreen::PopPageHandler
void MgmScreen::PopPageHandler()
{
    Page->PopHandler();
    NumPageHandlers--;
}

// MgmScreen::MgmScreen
MgmScreen::MgmScreen(const FString &InPackageName, const FString &InPageName)
    : PackageName(InPackageName), PageName(InPageName), Package(0), Page(0), DeleteOnClose(0), TopLevel(1),
      NumWidgetHandlers(0), NumPageHandlers(0)
{
    for (INT i = 0; i < MaxWidgetHandlers; i++)
        HandledWidgets[i] = 0;
}

// MgmScreen::ScreenEvent10
bool MgmScreen::ScreenEvent10(INT, INT, INT)
{
    return false;
}

// MgmScreen::InitResources
void MgmScreen::InitResources()
{
    PushPageHandler(this);
}

// MgmGameScreen::MgmGameScreen
MgmGameScreen::MgmGameScreen(const FString &PackageName, const FString &PageName)
    : MgmScreen(PackageName, PageName)
{
}

// MgmHudPage::InitResources
void MgmHudPage::InitResources()
{
    MgmGameScreen::InitResources();
    SelectDefaultWidget(Page);
}

// MgmHudPage::OnActivate
bool MgmHudPage::OnActivate(MgmPage *Shown)
{
    return true;
}

// MgmHudPage::MgmHudPage
MgmHudPage::MgmHudPage(const FString &PackageName, const FString &PageName)
    : MgmGameScreen(PackageName, PageName)
{
}

// MgmInteractionPage::MgmInteractionPage
MgmInteractionPage::MgmInteractionPage(const FString &PackageName, const FString &PageName)
    : MgmHudPage(PackageName, PageName)
{
}
