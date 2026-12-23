// versus_level_local_player.cpp -- ALevelInfo::FindLocalPlayerController
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

enum { NM_DedicatedServer = 1 };

class UViewport : public UObject {
public:
    static UClass PrivateStaticClass;
};

// Engine.Level; only the list of player controllers is named, by its use here.
class ULevel : public UObject {
public:
    BYTE             unk_28[0x6c - 0x28];
    TArray<APlayerController *> PlayerControllers;
};

// ALevelInfo::FindLocalPlayerController: remembers the player controller that has a viewport. A
// dedicated server has none. Name invented.
void ALevelInfo::FindLocalPlayerController()
{
    if (LocalPlayerController || Level->NetMode == NM_DedicatedServer)
        return;
    INT i = 0;
    while (i < XLevel->PlayerControllers.Num()) {
        APlayerController *Controller = XLevel->PlayerControllers(i++);
        if (Controller && Cast<UViewport>((UObject *)Controller->Player)) {
            LocalPlayerController = Controller;
            break;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_FindLocalPlayerController(ALevelInfo *Info) { Info->FindLocalPlayerController(); }
void Driver_FindLocalPlayerController2(ALevelInfo **Info)
{
    Info[0]->FindLocalPlayerController();
    Info[1]->FindLocalPlayerController();
}
