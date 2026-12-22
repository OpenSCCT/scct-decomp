// versus_sbase_pawn_action_helper_users.cpp -- callers of versus_sbase_pawn_action_helpers.cpp
//
// Scaffolding for the link, not part of a unit: the calls give the helpers the register
// conventions their retail callers use.
#include "versus_sbase_pawn_moves.h"
#include "versus_sbase_pawn_actions.h"

void Escape(void *);
void Driver_StartActionRootMotion(ASBasePawn *A, FVector V, FLOAT Yaw)
{
    Escape(&GMath_UnitZPtr);
    if (A->StartActionRootMotion(3, V, Yaw))
        A->StartActionRootMotion(SA_TOPLEDGE, V, 0.f);
}
void Driver_UpdateLeftPart(ASBasePawn *A, ASBasePawn *B) { A->UpdateLeftPart(); B->UpdateLeftPart(); }
ASGadget *Driver_FindGadgetOfClass(ASBasePawn *A, UClass *C)
{
    ASGadget *Gadget = A->FindGadgetOfClass(C);
    return Gadget ? Gadget : A->FindGadgetOfClass(&ASGadget::PrivateStaticClass);
}
