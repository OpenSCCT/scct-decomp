// smoke_tick.cpp -- the smoke cloud looks for the local player

#include "smoke_tick.h"

// ASSmokeEmitter::Tick: keeps the sound of the cloud on, and tells the script when the player of
// this machine stands in the smoke without a gas mask, unless the pawn is shocked by a sticky
// shocker or lies on the ground.
UBOOL ASSmokeEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEmitter::Tick(DeltaTime, TickType))
        return 0;

    if (SoundOn && AmbientSound != SoundEffect)
        AmbientSound = SoundEffect;

    Level->FindLocalPlayerController();
    if (Level->LocalPlayerController
        && ((ASPlayerController *)Level->LocalPlayerController)->SBPawn
        && !((ASPlayerController *)Level->LocalPlayerController)->SBPawn->bStickyShocking
        && !((ASPlayerController *)Level->LocalPlayerController)->SBPawn->bGasMask
        && !((ASPlayerController *)Level->LocalPlayerController)->SBPawn->bLyingOnGround
        && (((ASPlayerController *)Level->LocalPlayerController)->SBPawn->Location - Location).Size()
               < ((ASPlayerController *)Level->LocalPlayerController)->SBPawn->CollisionRadius
                     + RadiusEffect)
        eventDetectedSPlayerController((ASPlayerController *)Level->LocalPlayerController);
    return 1;
}

// The link reads the functions below as context. Other sources record them.

struct ASSmokeEmitter_eventDetectedSPlayerController_Parms {
    ASPlayerController *Target;
};

// ASSmokeEmitter::eventDetectedSPlayerController, 0x19a210
void ASSmokeEmitter::eventDetectedSPlayerController(ASPlayerController *Target)
{
    ASSmokeEmitter_eventDetectedSPlayerController_Parms Parms;
    Parms.Target = Target;
    ProcessEvent(FindFunctionChecked(NAME_DetectedSPlayerController, 0), &Parms, 0);
}
