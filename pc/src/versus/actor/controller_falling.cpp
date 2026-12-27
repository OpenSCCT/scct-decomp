// controller_falling.cpp -- whether a controller lets its pawn step off a ledge
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "pawn.h"
#include "controller.h"
#include "../script/frame.h"


enum { LATENT_MoveToward = 503 };   // name inferred: the move whose target is MoveTarget
enum { PHYS_Falling = 2 };

// AController virtual 81 (name invented): whether walking off a ledge is allowed. A pawn on its way
// to a target may not when falling there takes less than its jump.
UBOOL AController::WantsLedgeCheck()
{
    if (!Pawn)
        return 0;
    if (Pawn->bCanJump && MoveTarget && StateFrame->LatentAction == LATENT_MoveToward &&
        MoveTarget->Physics != PHYS_Falling) {
        FVector Velocity = Pawn->SuggestFallVelocity(MoveTarget->Location, Pawn->Location,
                                                     Pawn->GroundSpeed, 0.f, Pawn->JumpZ * 2.f,
                                                     Pawn->GroundSpeed);
        if (Velocity.Z < Pawn->JumpZ)
            return 0;
    }
    return !Pawn->bCanFly;
}

// AController virtual 82 (name invented): gives up the current move unless the pawn may jump and
// does not stop at ledges.
UBOOL AController::AbandonMove()
{
    if (Pawn->bCanJump && !Pawn->bStopAtLedges)
        return 0;
    MoveTimer = -1.f;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
#pragma inline_depth(0)
void Keep_AbandonMove(AController *Object)
{
    Object->AController::AbandonMove();
}
#pragma inline_depth()

#pragma inline_depth(0)
void Keep_WantsLedgeCheck(AController *Object)
{
    Object->AController::WantsLedgeCheck();
}
#pragma inline_depth()

void Driver_Falling(AController *Controller)
{
    Escape((void *)&Keep_AbandonMove);
    Escape((void *)&Keep_WantsLedgeCheck);
    UBOOL (AController::*Functions[2])() = {
        &AController::WantsLedgeCheck, &AController::AbandonMove
    };
    Escape(Functions);
}
