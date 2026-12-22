// versus_sbase_objectives.cpp -- virtual functions of the bomb target and computer objectives
#include "versus_sbase_script_events.h"

extern "C" int __cdecl abs(int Value);

// ASBombTargetObjectiveTrigger::Desactivate
void ASBombTargetObjectiveTrigger::Desactivate()
{
    bActive = 0;
    bLocked = 0;
    eventTriggering(0);
    bEMFIsOn = 0;
    bHidden = 1;
    InteractionObj->bUsable = 0;
}

// ASBombTargetObjectiveTrigger::GetProgress: how much of the capture time has passed, in percent
INT ASBombTargetObjectiveTrigger::GetProgress()
{
    if (TriggerTime != 0.0f) {
        INT Percent = (INT)((Level->LocalPlayerController->GameReplicationInfo->ElapsedTime
                             - TriggerTime) * 100.0f / CaptureTime);
        return Percent < 100 ? Percent : 100;
    }
    return 0;
}

// ASBombTargetObjectiveTrigger::Tick: shows the skin state the server last sent
UBOOL ASBombTargetObjectiveTrigger::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (bSkinState != bLocalSkinState) {
        bLocalSkinState = bSkinState;
        if (bLocalSkinState) {
            Skins(0) = 0;
            Skins(1) = 0;
            Skins(2) = 0;
            bAcceptsProjectors = 1;
        } else {
            Skins(0) = AbsentSkin;
            Skins(1) = AbsentSkin;
            Skins(2) = AbsentSkin;
            bAcceptsProjectors = 0;
        }
    }
    return 1;
}

// ASComputerInteraction::CanUse: a computer whose objective is active, for a player at its height
UBOOL ASComputerInteraction::CanUse(ASPlayerController *TheController)
{
    if (ObjectiveTrigger->bActive && abs((INT)(TheController->Pawn->Location.Z - Location.Z)) < 50.0f
        && ASInteractObject::CanUse(TheController))
        return 1;
    return 0;
}
