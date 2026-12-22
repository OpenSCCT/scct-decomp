// versus_sbase_pawn_stand_up.cpp -- a grabbed pawn gets free
#include "versus_sbase_items_helpers.h"

// ASBasePawn::StandUp: the victim of a grab walks again. Name invented.
void ASBasePawn::StandUp()
{
    setPhysics(PHYS_Walking, 0, GMath_UnitZ);
    bActionsSendByServerMove = 0;
    m_AttackedBy = 0;
    SetCollision(1, 1, 1);
    bCollideWorld = 1;
    PlayAnim(0, NAME_GrbdStAlEd0, 1.0f, 0.0f, 0, 0, 0, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_StandUp(ASBasePawn *Pawn)
{
    Pawn->StandUp();
}
