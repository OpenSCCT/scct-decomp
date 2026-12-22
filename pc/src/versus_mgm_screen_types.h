// versus_mgm_screen_types.h -- a Magma screen: a page of a package and the input handlers it installs
#ifndef VERSUS_MGM_SCREEN_TYPES_H
#define VERSUS_MGM_SCREEN_TYPES_H

#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_mgm_page_stack.h"
#include "versus_mgm_reference.h"

// Names are invented unless versus_mgm_hud_pages.h or a unit already gives them.
class MgmPackage;
class MgmPageVisitor;

// Hears about the events of a page or a widget.
struct MgmHandler {
    MgmHandler()
    {
        bActive = 1;
        references = 1;
    }
    virtual ~MgmHandler() {}
    virtual bool ScreenEvent1(INT);
    virtual bool ScreenEvent2(INT);
    virtual bool ScreenEvent3(INT, INT);
    virtual bool ScreenEvent4(INT, INT);

    unsigned references;
    bool bActive;
};

typedef MgmReference<MgmHandler> MgmHandlerReference;

class MgmPage {
public:
    MgmHandlerReference PopHandler();
    void PushHandler(MgmHandlerReference Handler);
};

class MgmWidget {
public:
    MgmHandlerReference PopHandler();
};

class MgmScreen : public MgmHandler {
public:
    enum { MaxWidgetHandlers = 30 };

    MgmScreen(const FString &InPackageName, const FString &InPageName);
    virtual bool UpdateScreen(INT, INT);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual bool ScreenQuery8();
    virtual INT ScreenQuery9(INT, INT);
    virtual bool ScreenEvent10(INT, INT, INT);
    virtual void ScreenEvent11(INT);

    void PushPageHandler(MgmHandlerReference Handler);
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

// The library's menu system
struct MgmMenuSystem {
    virtual void MenuSystemSlot0();
    virtual MgmPackage *LoadPackage(const ANSICHAR *Path, const ANSICHAR *Name);
    virtual void UnloadPackage(MgmPackage **Package);

    BYTE unk_4[0x10 - 0x4];
    MgmPageStack PageStack;
};
extern MgmMenuSystem *GMgmMenuSystem;

extern MgmScreen *GMgmScreens[];
extern INT GMgmScreenIndex;

MgmScreen *GetMgmScreen(INT Index);
INT GetMgmScreenIndex();
bool CloseMgmScreen();
void OpenMgmScreen(MgmScreen *Screen, INT TopLevel, INT DeleteOnClose);

#endif
