// versus_mgm_screen_types.h -- a Magma screen: a page of a package and the input handlers it installs
#ifndef VERSUS_MGM_SCREEN_TYPES_H
#define VERSUS_MGM_SCREEN_TYPES_H

#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_mgm_menu_system.h"

// Names are invented.

// A page handler that the game owns: it holds one reference itself, which keeps the library from
// deleting it.
class MgmOwnedPageHandler : public MgmPageHandler {
public:
    MgmOwnedPageHandler() { AddReference(); }
};

// A page of a menu file with what the game does on it. It hears about the events of its page.
class MgmScreen : public MgmOwnedPageHandler {
public:
    enum { MaxWidgetHandlers = 30 };

    MgmScreen(const FString &InPackageName, const FString &InPageName);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual bool ScreenQuery8();
    virtual INT ScreenQuery9(INT, INT);
    virtual bool ScreenEvent10(INT, INT, INT);
    virtual void ScreenEvent11(INT);

    void PushPageHandler(MgmPageHandlerReference Handler);
    void PopPageHandler();
    void PopWidgetHandler(MgmWidget *Widget);
    void PopWidgetHandlers();

    FString PackageName;
    FString PageName;
    MgmPackage *Package;
    MgmPage *Page;
    UBOOL DeleteOnClose;
    UBOOL TopLevel;
    INT NumWidgetHandlers;
    INT NumPageHandlers;
    MgmWidget *HandledWidgets[MaxWidgetHandlers];
};

extern MgmScreen *GMgmScreens[];
extern INT GMgmScreenIndex;

MgmScreen *GetMgmScreen(INT Index);
INT GetMgmScreenIndex();
bool CloseMgmScreen();
void OpenMgmScreen(MgmScreen *Screen, INT TopLevel, INT DeleteOnClose);

#endif
