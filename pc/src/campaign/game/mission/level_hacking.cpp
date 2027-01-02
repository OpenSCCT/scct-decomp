// level_hacking.cpp -- AEchelonLevelInfo: the devices that have been hacked
#include "../../object/class.h"
#include "../objects/hacking_gameplay.h"
#include "../player/echelon_player_controller.h"
#include "echelon_level_info.h"

// AEchelonLevelInfo::IncrementHackingLevel: makes the next hack of a device harder. The C++ block of the script
// class declares it.
void AEchelonLevelInfo::IncrementHackingLevel(AEGameplayObject *device)
{
    FstHackedDevice *Found = 0;
    for (INT i = 0; i < HackedDevices.Num(); i++) {
        Found = &HackedDevices(i);
        if (Found->device == device)
            break;
        Found = 0;
    }
    Found->increment++;
}

// AEchelonLevelInfo::GetHackingInstance: gives a player the hacking of a device. The C++ block of the script class
// declares it.
void AEchelonLevelInfo::GetHackingInstance(AEPlayerController *epc, AEGameplayObject *device,
                                           const UBOOL &bAddDiffLevel)
{
    FstHackedDevice *Found = 0;
    for (INT i = 0; i < HackedDevices.Num(); i++) {
        Found = &HackedDevices(i);
        if (Found->device == device)
            break;
        Found = 0;
    }
    if (!Found) {
        Found = &HackedDevices(HackedDevices.AddZeroed());
        Found->device = device;
        Found->increment = 0;
    }
    AEHackingGameplay *Hacking =
        (AEHackingGameplay *)epc->GetHandledObject(EOBJTYPE_Hacking, AEHackingGameplay::StaticClass());
    Hacking->Setup(epc, Found, bAddDiffLevel);
}
