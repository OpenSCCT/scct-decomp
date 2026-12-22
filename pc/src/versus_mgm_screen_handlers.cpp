// versus_mgm_screen_handlers.cpp -- MgmScreen: construction, input handlers and closing
#include "versus_mgm_screen_types.h"

// The library's page visitor. Only the slots a page calls are named by number.
class MgmPageVisitor {
public:
    virtual ~MgmPageVisitor() {}
    virtual void VisitorSlot1();
    virtual void VisitorSlot2();
    virtual void VisitorSlot3();
    virtual void VisitorSlot4();
    virtual void VisitorSlot5();
    virtual void VisitorSlot6();
    virtual void VisitorSlot7();
    virtual void VisitorSlot8();

    void VisitPage(MgmPage *Page);
};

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
    Visitor.VisitPage(GMgmScreens[GMgmScreenIndex]->Page);
    if (GMgmScreens[GMgmScreenIndex]->DeleteOnClose)
        delete GMgmScreens[GMgmScreenIndex];
    GMgmScreens[GMgmScreenIndex] = 0;
    GMgmScreenIndex--;
    GMgmMenuSystem->PageStack.PopPage(false, 0);
    return true;
}

// MgmScreen::PushPageHandler
void MgmScreen::PushPageHandler(MgmHandlerReference Handler)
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

// MgmScreen::MgmScreen (the compiler writes the destructor)
MgmScreen::MgmScreen(const FString &InPackageName, const FString &InPageName)
    : PackageName(InPackageName), PageName(InPageName), Package(0), Page(0), DeleteOnClose(0), TopLevel(1),
      NumWidgetHandlers(0), NumPageHandlers(0)
{
    for (INT i = 0; i < MaxWidgetHandlers; i++)
        HandledWidgets[i] = 0;
}

// MgmScreen::InitResources
void MgmScreen::InitResources()
{
    PushPageHandler(this);
}
