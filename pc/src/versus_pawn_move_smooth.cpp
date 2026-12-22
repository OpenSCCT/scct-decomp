// versus_pawn_move_smooth.cpp -- wall-sliding pawn move used by simulated clients
#include "versus_pawn_physics_layout.h"

// ASBasePawn::moveSmooth. Moves by Delta. When a surface stops the move early, the remainder is
// slid along that surface. The name is descriptive.
void ASBasePawn::moveSmooth(const FVector &Delta)
{
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    if (Hit.Time < 1.f) {
        FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
        if ((Slide | Delta) >= 0.f)
            GetLevel()->MoveActor(this, Slide, Rotation, Hit);
    }
}

// ASBasePawn::execClientDistantMoveSmooth
void ASBasePawn::execClientDistantMoveSmooth(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Delta);
    P_GET_INT(Yaw);
    P_FINISH;
    Rotation.Yaw = Yaw;
    moveSmooth(Delta);
}

// Scaffolding for the link, not part of the unit. Natives are called through a table.
void RegisterNative(Native Function);
void Driver_MoveSmooth(ASBasePawn *Pawn, FVector *Delta)
{
    Pawn->moveSmooth(*Delta);
    RegisterNative((Native)&ASBasePawn::execClientDistantMoveSmooth);
}
