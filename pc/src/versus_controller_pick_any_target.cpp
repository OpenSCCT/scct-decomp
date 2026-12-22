// versus_controller_pick_any_target.cpp -- AController::PickAnyTarget, a script native
#define CONTROLLER_MEMBERS \
    UBOOL LineOfSightTo(AActor *Other, INT bUseLOSFlag); \
    void execPickAnyTarget(FFrame &Stack, RESULT_DECL);
#include "versus_controller_layout.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// AController::PickAnyTarget: the visible target, not a pawn, that is nearest to the aim. A better
// aim than bestAim and the target's distance are given back.
void AController::execPickAnyTarget(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(bestAim);
    P_GET_FLOAT_REF(bestDist);
    P_GET_VECTOR(FireDir);
    P_GET_VECTOR(projStart);
    P_FINISH;

    AActor *BestTarget = 0;
    for (INT iActor = 0; iActor < XLevel->Actors.Num(); iActor++) {
        AActor *Actor = XLevel->Actors(iActor);
        if (Actor && Actor->bProjTarget && !Actor->IsA(APawn::StaticClass())) {
            FLOAT NewAim = FireDir | (Actor->Location - projStart);
            if (NewAim > 0.f) {
                FLOAT FireDist = (Actor->Location - projStart).SizeSquared();
                if (FireDist < 4000000.f) {
                    FireDist = (FLOAT)sqrt(FireDist);
                    NewAim = NewAim / FireDist;
                    if (NewAim > *bestAim && LineOfSightTo(Actor, 0)) {
                        BestTarget = Actor;
                        *bestAim = NewAim;
                        *bestDist = FireDist;
                    }
                }
            }
        }
    }
    *(AActor **)Result = BestTarget;
}

// Scaffolding for the link, not part of the unit.
typedef void (AController::*ControllerNative)(FFrame &, RESULT_DECL);
ControllerNative Driver_PickAnyTarget() { return &AController::execPickAnyTarget; }
