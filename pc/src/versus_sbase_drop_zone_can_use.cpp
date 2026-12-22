// versus_sbase_drop_zone_can_use.cpp -- whether the drop zone of a flag and an object to pick up
// can be used by a player
#include "versus_sbase_defense_engine.h"

// Asks the flag's script whether A is where the flag can be put down.
inline UBOOL CheckDropZone(ASFlag *Flag, AActor *A)
{
    ASFlag_eventCheckDropZone_Parms Parms;
    Parms.A = A;
    Parms.ReturnValue = 0;
    Flag->ProcessEvent(Flag->FindFunctionChecked(NAME_CheckDropZone, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASFlagDropZoneInteraction::CanUse: only a player who carries a flag that belongs here
UBOOL ASFlagDropZoneInteraction::CanUse(ASPlayerController *TheController)
{
    if (TheController->SBPawn->CarriedFlag
        && CheckDropZone(TheController->SBPawn->CarriedFlag, MyOwner))
        return 1;
    return 0;
}

// ASPickupInteraction::CanUse: not from the views over the shoulder
UBOOL ASPickupInteraction::CanUse(ASPlayerController *TheController)
{
    if (Cast<ASPlayerController>(TheController)->m_camera->m_camMode == ECM_SecondPerson
        || Cast<ASPlayerController>(TheController)->m_camera->m_camMode == ECM_SecondPersonCr)
        return 0;
    if (bCanPickup && ASInteractObject::CanUse(TheController))
        return 1;
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_CanUse(ASFlagDropZoneInteraction *Zone, ASPickupInteraction *Pickup,
                    ASPlayerController *Player)
{
    return Zone->ASFlagDropZoneInteraction::CanUse(Player)
        && Pickup->ASPickupInteraction::CanUse(Player);
}
