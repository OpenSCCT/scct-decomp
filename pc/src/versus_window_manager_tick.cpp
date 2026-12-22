// versus_window_manager_tick.cpp -- what the window manager does with the existing windows
#include "versus_window_registration.h"

class WManagedWindow {
public:
    virtual void VirtualSlot0();
    virtual ~WManagedWindow();
    virtual void Show(UBOOL bShow);
    virtual void Serialize(FArchive &Ar);
};

extern TArray<WManagedWindow *> GManagedWindows;
extern TArray<WManagedWindow *> GWindowsToDelete;

// UWindowManager::Serialize: the windows refer to objects the collector must keep.
void UWindowManager::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    INT i;
    for (i = 0; i < GManagedWindows.Num(); i++)
        GManagedWindows(i)->Serialize(Ar);
    for (i = 0; i < GWindowsToDelete.Num(); i++)
        GWindowsToDelete(i)->Serialize(Ar);
}

// UWindowManager::Tick: deletes the windows that wait for it. Each takes itself off the list.
void UWindowManager::Tick(FLOAT DeltaTime)
{
    while (GWindowsToDelete.Num())
        delete GWindowsToDelete(0);
}
