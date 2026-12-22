// versus_sbase_pawn_reinit.cpp -- puts a pawn back on its feet
#include "versus_sbase_items_helpers.h"

struct ASBasePawn_eventEvSetWeaponLoaded_Parms {
    INT num;
};

// EvSetWeaponLoaded
inline void ASBasePawn::eventEvSetWeaponLoaded(INT num)
{
    ASBasePawn_eventEvSetWeaponLoaded_Parms Parms;
    Parms.num = num;
    ProcessEvent(FindFunctionChecked(NAME_EvSetWeaponLoaded, 0), &Parms, 0);
}

// ASBasePawn::ReinitBecauseOfDivergences: server and client disagree about the pawn; it drops
// what it was doing and walks.
void ASBasePawn::ReinitBecauseOfDivergences()
{
    fBlendTimeWithC0 = 0.0f;
    BlendChangeTime = 0.25f;
    BTW = 0;
    if (SPawnType == SPAWNDEFENSE)
        IK_Type = 0;
    else
        IK_Type = 1;
    bNoRunAnimation = 0;
    bIsRolling = 0;
    bBeginSpecial12Anim = 0;
    IK_TypeBeforeDamage = 1;
    fBlendTimeWithC0 = 0.0f;
    PipHFire = 0;
    fTimeOfFeetLedge = 0.0f;
    Crouch(0);
    bWeaponTransit = 0;
    setPhysics(PHYS_Walking, 0, GMath_UnitZ);
    UnkFunc_109b04d0(1, 25, 1.0f);
    if (SPawnType == SPAWNDEFENSE) {
        eventEvSetWeaponLoaded(2);
        PlayWalkingAction(76);
    } else {
        eventEvSetWeaponLoaded(0);
        PlayWalkingAction(75);
    }
    SetCollision(1, 0, 0);
    m_AttackTarget = 0;
    m_AttackedBy = 0;
    bLyingOnGround = 0;
    bCollideWorld = 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_PawnReinit(ASBasePawn *Pawn, INT Action)
{
    if (Action == 2)
        Pawn->ReinitBecauseOfDivergences();
    else
        Pawn->PlayWalkingAction(Action);
}
void Driver_PawnReinit2(ASBasePawn *Pawn)
{
    Pawn->ReinitBecauseOfDivergences();
}
