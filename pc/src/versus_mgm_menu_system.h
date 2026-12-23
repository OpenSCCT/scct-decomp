// versus_mgm_menu_system.h -- the open pages and loaded packages of the Magma library
//
// Class and member names are invented unless a comment says otherwise.
#ifndef VERSUS_MGM_MENU_SYSTEM_H
#define VERSUS_MGM_MENU_SYSTEM_H

#include "versus_mgm_areas.h"

class UViewport;

struct MgmPageStackEntry {
    MgmPageStackEntry(MgmPage *InPage, bool bInTopLevel, signed char InPriority);

    MgmPage *Page;
    bool bTopLevel;
    signed char Priority;
};

// The open pages, last one on top. A top-level page hides the ones under it.
class MgmPageStack {
public:
    MgmPageStack(bool bInPlayOnShow, bool bInActive);

    void UpdateTopLevelIndex();
    void PushPage(MgmPage *Page, bool bTopLevel, signed char Priority);
    void PopPage(bool bAll, signed char MaxPriority);
    void Draw();
    bool KeyDown(const MgmKeyEvent &Event);
    bool KeyUp(const MgmKeyEvent &Event);
    void Tick(FLOAT DeltaSeconds);

    std::vector<MgmPageStackEntry> Entries;
    INT TopLevelIndex;
    bool bActive;
    bool bPlayOnShow;
    MgmPoint MousePosition;
};

// The base of FMagmaManager: the list of loaded packages, the page stack and the canvas size.
// Vtable at VA 0x10bf0c54.
class FMagmaManagerBase {
public:
    FMagmaManagerBase();
    virtual ~FMagmaManagerBase();
    virtual MgmPackage *LoadPackage(const char *Directory, const char *Name);
    virtual void UnloadPackage(MgmPackage *&Package);
    virtual void VirtualSlot3(INT, INT) {}
    virtual void VirtualSlot4(INT) {}

    MgmPackageList Packages;
    MgmPageStack Pages;
    INT CanvasWidth;
    INT CanvasHeight;
};

// The engine's menu system. 0x3c bytes; vtable at VA 0x10c0348c.
class FMagmaManager : public FMagmaManagerBase {
public:
    FMagmaManager();
    virtual ~FMagmaManager();

    INT unk_34;
    UViewport *Viewport;
};

extern FMagmaManager *GMgmMenuSystem;

#endif
