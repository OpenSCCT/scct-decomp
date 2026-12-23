// menu_manager.cpp -- UMenuManager: menu packages and the screens on display
#include "menu_manager.h"
#include "../core/memory_operators.h"
#include "../object/class_registration.h"

ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Destination);
enum EInternal { EC_Internal };
inline void *operator new(unsigned int Size, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

// UMenuManager::InternalConstructor
void UMenuManager::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UMenuManager;
}

// RegisterMenusClasses
void RegisterMenusClasses()
{
    REGISTER_CLASS(UMenuManager, 0x54, 0x4, UMenuManagerSubsystem, UObject,
                   NAME_MenuManager, NAME_Menus);
}

// UMenuManager::CloseAllScreens
void UMenuManager::CloseAllScreens()
{
    while (GetMgmScreenIndex() != -1)
        CloseMgmScreen();
}

// UMenuManager::SendScreenEvent
UBOOL UMenuManager::SendScreenEvent(INT A, INT B, INT C)
{
    if (GetMgmScreenIndex() != -1 && GetMgmScreen(GetMgmScreenIndex()))
        return GetMgmScreen(GetMgmScreenIndex())->ScreenEvent10(A, B, C);
    return 0;
}

// UMenuManagerSubsystem::~UMenuManagerSubsystem
UMenuManagerSubsystem::~UMenuManagerSubsystem()
{
    ConditionalDestroy();
}

// MgmPackageStack::Load
void MgmPackageStack::Load(const FString &Path, const FString &Name)
{
    FMagmaManager *Menu = GMgmMenuSystem;
    MgmPackage *Package = Menu->LoadPackage(appToAnsi(*Path, 0), appToAnsi(*Name, 0));
    Packages[++Top] = Package;
}

// UMenuManager::LoadMenuPackage
void UMenuManager::LoadMenuPackage(const FString &Name)
{
    Packages.Load(MenuPath, Name);
}

// UMenuManager::UnloadMenuPackage
void UMenuManager::UnloadMenuPackage()
{
    Packages.Unload();
}

// UMenuManager::QueryScreens: asks each top-level screen from the front until one answers
void UMenuManager::QueryScreens(INT A, INT B)
{
    for (INT i = GetMgmScreenIndex(); i >= 0; i--) {
        if (GetMgmScreen(i)->TopLevel && GetMgmScreen(i)->ScreenQuery9(A, B))
            break;
    }
}

// MgmPackageStack::~MgmPackageStack
MgmPackageStack::~MgmPackageStack()
{
    while (Num() > 0)
        Unload();
    if (Packages)
        GMalloc->Free(Packages);
}

// UMenuManager::UMenuManager
UMenuManager::UMenuManager() : MenuPath("..\\Menus"), unk_48(0), unk_4c(0)
{
}

// UMenuManager::~UMenuManager
UMenuManager::~UMenuManager()
{
    ConditionalDestroy();
}
