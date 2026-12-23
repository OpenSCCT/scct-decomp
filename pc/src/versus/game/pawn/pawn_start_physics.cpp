// pawn_start_physics.cpp -- the choice of a pawn's movement mode
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"

// ASBasePawn::startNewPhysics
void ASBasePawn::startNewPhysics(FLOAT DeltaTime, INT Iterations)
{
    if (DeltaTime < 0.0003f || Iterations > 7)
        return;

    switch (Physics) {
    case PHYS_Walking:
        physWalking(DeltaTime, Iterations);
        break;
    case PHYS_Falling:
        physFalling(DeltaTime, Iterations);
        break;
    case PHYS_Flying:
        physFlying(DeltaTime, Iterations);
        break;
    case PHYS_RootMotion:
        physRootMotion(DeltaTime);
        break;
    case PHYS_OnPipe:
        physOnPipe(DeltaTime);
        break;
    case PHYS_Linear:
        physLinear(DeltaTime, 0);
        break;
    case PHYS_OnVerticalPlane:
        physOnVerticalPlane(DeltaTime, 0);
        break;
    case PHYS_Ledge:
        physLedge(DeltaTime, 0);
        break;
    case PHYS_Vandamme:
        physVandamme(DeltaTime, 0);
        break;
    case PHYS_Repositionnal:
        physRepositionnal(DeltaTime);
        break;
    case PHYS_FollowParent:
        physFollowParent(DeltaTime, Iterations, 0);
        break;
    case PHYS_OnLadder:
        physOnLadder(DeltaTime);
        break;
    case PHYS_OnPipeH:
        physOnPipeH(DeltaTime);
        break;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_StartNewPhysics(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Pawn->ASBasePawn::startNewPhysics(DeltaTime, 0);
}
