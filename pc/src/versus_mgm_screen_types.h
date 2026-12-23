// versus_mgm_screen_types.h -- a Magma screen: a page of a package and the input handlers it installs
#ifndef VERSUS_MGM_SCREEN_TYPES_H
#define VERSUS_MGM_SCREEN_TYPES_H

#include "versus_build.h"
#include "versus_mgm_areas.h"

class USound;

// Names are invented. The strings are the engine's: a file includes its container header first.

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

    BYTE IsPageVisible() const;
    void PlaySound(USound *Sound);
    MgmChild *FindChild(const FString &Name);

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

// A screen of the running game: it brings the match settings into the lobby and back.
class MgmGameScreen : public MgmScreen {
public:
    MgmGameScreen(const FString &InPackageName, const FString &InPageName);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void ApplyPlayerSettings();
    virtual void ReadPlayerSettings();
};

// A page over the running game.
class MgmHudPage : public MgmGameScreen {
public:
    MgmHudPage(const FString &InPackageName, const FString &InPageName);
    virtual bool OnActivate(MgmPage *Shown);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual INT FindBoundKey(const TCHAR *Command);
};

extern MgmScreen *GMgmScreens[];
extern INT GMgmScreenIndex;

MgmScreen *GetMgmScreen(INT Index);
INT GetMgmScreenIndex();
bool CloseMgmScreen();
void OpenMgmScreen(MgmScreen *Screen, INT TopLevel, INT DeleteOnClose);

#endif
