// menu_manager.h -- UMenuManager, the engine's way into the Magma menus and HUD pages
#ifndef VERSUS_MENUS_MENU_MANAGER_H
#define VERSUS_MENUS_MENU_MANAGER_H

#include "../build.h"
#include "../../unreal_containers.h"
#include "mgm_screen_types.h"
#include "mgm_menu_system.h"
#include "../core/memory_allocator.h"
#include "../core/exec.h"
#include "../core/name.h"
#include "../object/object.h"

class UClass;

class USubsystem : public UObject {
public:
    USubsystem();
    virtual ~USubsystem();
    virtual void VirtualSlot22();
};

// Engine.MenuManagerSubsystem: 0x2c bytes. Method names are invented.
class UMenuManagerSubsystem : public USubsystem, public FExec {
public:
    UMenuManagerSubsystem() {}
    virtual ~UMenuManagerSubsystem();
    static UClass PrivateStaticClass;
    virtual void LoadMenuPackage(const FString &Name) = 0;
    virtual void UnloadMenuPackage() = 0;
    virtual void OpenHudPage(INT Page) = 0;
    virtual void CloseScreen() = 0;
    virtual void CloseAllScreens() = 0;
    virtual UBOOL SendScreenEvent(INT A, INT B, INT C) = 0;
    virtual void QueryScreens(INT A, INT B) = 0;
};

// The loaded packages, last one on top. Name invented.
class MgmPackageStack {
public:
    MgmPackageStack() : Max(16), Top(-1) { Packages = (MgmPackage **)GMalloc->Malloc(16 * sizeof(MgmPackage *), L"new"); }
    ~MgmPackageStack();

    INT Num() const { return Top + 1; }
    void Load(const FString &Path, const FString &Name);
    void Unload()
    {
        GMgmMenuSystem->UnloadPackage(Packages[Top]);
        Packages[Top] = 0;
        Top--;
    }

    MgmPackage **Packages;
    INT Max;
    INT Top;
};

// Menus.MenuManager: 0x54 bytes
class UMenuManager : public UMenuManagerSubsystem {
public:
    UMenuManager();
    virtual ~UMenuManager();
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
    virtual void LoadMenuPackage(const FString &Name);
    virtual void UnloadMenuPackage();
    virtual void OpenHudPage(INT Page);
    virtual void CloseScreen();
    virtual void CloseAllScreens();
    virtual UBOOL SendScreenEvent(INT A, INT B, INT C);
    virtual void QueryScreens(INT A, INT B);

    static UClass PrivateStaticClass;
    static void InternalConstructor(void *Storage);

    MgmPackageStack Packages;
    FString MenuPath;
    BYTE unk_44[0x48 - 0x44];
    INT unk_48;
    BYTE unk_4c;
};

extern ANSICHAR MenusFolder[];      // "..\\Menus"
extern BYTE GMgmHudFlag_347f5c;     // cleared before a HUD page opens

#endif
