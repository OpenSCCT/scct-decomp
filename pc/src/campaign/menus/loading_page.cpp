// loading_page.cpp -- what the player sees while a map is loaded
#include "string_cleanup.h"
#include "loading_page.h"
#include "menu_manager_views.h"
#include "../core/app_text.h"
#include "../engine/game_flow_screens.h"

// The names of the page and its widgets, as numbers.
extern const magma::Id LoadingPageName;             // P_LoadingScreen
extern const magma::Id EventsCatcherName;           // B_EventsCatcher
extern const magma::Id MapView1Name;                // I_MapView_1
extern const magma::Id MapView2Name;                // I_MapView_2
extern const magma::Id MapView3Name;                // I_MapView_3
extern const magma::Id MapImageName;                // I_MapImage
extern const magma::Id LoadingTextName;
extern const magma::Id LocationTextName;            // T_location
extern const magma::Id OverviewTextName;            // T_overview
extern const magma::Id TipTextName;                 // T_Tip
extern const magma::Id KeyTextName;

extern const TCHAR *LoadingTexts;                   // Localization\LoadingScreens

// CLoadingScreen::Close: forgets the widgets; class and method names are invented
void CLoadingScreen::Close()
{
    if (bOpened) {
        Page = 0;
        View1 = 0;
        View2 = 0;
        View3 = 0;
        MapView = 0;
        Image1 = 0;
        Image2 = 0;
        Image3 = 0;
        MapImage = 0;
        LocationText = 0;
        OverviewText = 0;
        TipText = 0;
        KeyText = 0;
    }
}

// CLoadingScreen::IsShown: whether the page is in front; class and method names are invented
bool CLoadingScreen::IsShown()
{
    return Manager->IsTopPage(Page);
}

// CLoadingScreen::Show: shows the page or leaves it, at once or after a key; class and method names are invented
void CLoadingScreen::Show(bool bShow, bool bWait)
{
    if (bShow) {
        if (!IsShown()) {
            bWaiting = false;
            KeyText->SetVisible(false);
            SetWidgetText(Page, LoadingTextName, L"Loading", L"LoadingMsg", L"Localization\\PreGame_PC", true);
            magma::SelectDefaultWidget(Page);
            Manager->ShowPage(Page, true, true, 0);
        }
    } else if (IsShown()) {
        if (bWait) {
            WaitForKey(bWait);
        } else {
            bWaiting = false;
            Manager->ShowPage(Page, false, true, 0);
        }
    }
}

// CLoadingScreen::WaitForKey: asks the player for a key; class and method names are invented
void CLoadingScreen::WaitForKey(bool bWait)
{
    if (bWait)
        SetWidgetText(Page, LoadingTextName, L"Loading", L"LoadingDone", L"Localization\\PreGame_PC", true);
    else
        SetWidgetText(Page, LoadingTextName, L"Loading", L"LoadingMsg", L"Localization\\PreGame_PC", true);
    KeyText->SetVisible(bWait);
    bWaiting = bWait;
}

// CLoadingScreen::OnKeyUp: starts the game when it is ready; class and method names are invented
bool CLoadingScreen::OnKeyUp(magma::Widget &Widget, const magma::KeyEvent &Event)
{
    if (Widget.GetId() == EventsCatcherName) {
        if (bWaiting) {
            GGameFlow->Tick(0x19, 0);
            Manager->ShowPage(Page, false, true, 0);
        }
        return true;
    }
    return false;
}

// CLoadingScreen::OnMouseUp: starts the game when it is ready; class and method names are invented
bool CLoadingScreen::OnMouseUp(magma::Widget &Widget, const magma::MouseEvent &Event)
{
    if (Widget.GetId() == EventsCatcherName) {
        if (bWaiting) {
            GGameFlow->Tick(0x19, 0);
            Manager->ShowPage(Page, false, true, 0);
        }
        return true;
    }
    return false;
}

// CLoadingScreen::OnPageDeactivated: lets the game go on after the key; class and method names are invented
bool CLoadingScreen::OnPageDeactivated(magma::Page *InPage)
{
    if (InPage->GetId() == Page->GetId()) {
        if (bWaiting) {
            bWaiting = false;
            CMenuPlayerView *Player = GetMenuPlayer(Manager);
            if (Player) {
                Player->bBlockInput = false;
                Player->PauseGame(false);
                Player->StopRenderWorld(false);
            }
        }
        return true;
    }
    return false;
}

// CLoadingScreen::FindWidgets: looks the widgets of the page up by name; class and method names are invented
bool CLoadingScreen::FindWidgets()
{
    Page = (magma::Page *)FindArea(Package, LoadingPageName);
    if (Page) {
        View1 = FindChild(Page, MapView1Name);
        Image1 = (magma::Image *)View1->content;
        View2 = FindChild(Page, MapView2Name);
        Image2 = (magma::Image *)View2->content;
        View3 = FindChild(Page, MapView3Name);
        Image3 = (magma::Image *)View3->content;
        MapView = FindChild(Page, MapImageName);
        MapImage = (magma::Image *)MapView->content;
        LocationText = (magma::Text *)FindContent(Page, LocationTextName);
        OverviewText = (magma::Text *)FindContent(Page, OverviewTextName);
        TipText = (magma::Text *)FindContent(Page, TipTextName);
        KeyText = FindChild(Page, KeyTextName);
        if (View1 && View2 && View3 && MapView && LocationText && OverviewText && TipText && KeyText)
            return true;
    }
    return false;
}

// CLoadingScreen::CLoadingScreen: remembers the manager; the class name is invented
CLoadingScreen::CLoadingScreen(CMenuManager *InManager)
    : Manager(InManager), Package(0), View1(0), View2(0), View3(0), MapView(0), Image1(0), Image2(0), Image3(0),
      MapImage(0), LocationText(0), OverviewText(0), TipText(0), KeyText(0), bOpened(false), bWaiting(false)
{
}

// CLoadingScreen::~CLoadingScreen: closes the page; the class name is invented
CLoadingScreen::~CLoadingScreen()
{
    Close();
}

// CLoadingScreen::Open: finds the widgets in the package and listens to them; class and method names are invented
void CLoadingScreen::Open(magma::Package *InPackage)
{
    Package = InPackage;
    if (InPackage) {
        bOpened = FindWidgets();
        SetTexts();
        Page->PushWidgetHandler(CWidgetListener::Handler);
        Page->PushHandler(CPageListener::Handler);
    }
}

// CLoadingScreen::SetTip: chooses one of the six tips; class and method names are invented
void CLoadingScreen::SetTip(INT Number)
{
    if (Number < 0 || Number >= 6)
        Number = 0;
    TipName = FString::Printf(L"Tip%i", Number);
}
