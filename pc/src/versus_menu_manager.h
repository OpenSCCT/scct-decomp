// versus_menu_manager.h -- UMenuManager, the engine's way into the Magma menus and HUD pages
#ifndef VERSUS_MENU_MANAGER_H
#define VERSUS_MENU_MANAGER_H

#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_mgm_screen_types.h"
#include "versus_mgm_menu_system.h"
#include "versus_malloc.h"
#include "versus_core_exec.h"
#include "versus_core_names.h"

class UClass;

// Core.Object and Core.Subsystem as this package sees them: ConditionalDestroy is a call here, where
// unreal_object.h has the body Core's own destructors expand.
class UObject {
public:
    UObject();
    virtual DWORD __stdcall QueryInterface(const struct FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual ~UObject();
    virtual void ProcessEvent(class UFunction *Function, void *Parms, void *Result);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    INT ConditionalDestroy();
    static UClass PrivateStaticClass;
    static FName StaticConfigName() { return NAME_System; }
    void StaticConstructor();

    BYTE unk_4[0x28 - 0x4];
};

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
