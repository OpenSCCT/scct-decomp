// versus_splayercontroller_safe_interaction.cpp -- room to stand in front of an actor to work with
#include "versus_splayer_moves.h"

enum { TRACE_SafeInteraction = 0x80086 };   // the flags of the traces, name invented

// Retail calls this body (0x4f7a0) from functions whose loads around the call show that the
// compiler had it at hand, as for an inline function it chose not to expand.
__declspec(noinline) inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// SBase.SPlayerController.AreaIsSafeToInteract: whether the player's pawn can reach a place 70
// units short of the target, level with the target's feet, and finds ground at most 15 units below
void ASPlayerController::execAreaIsSafeToInteract(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT_REF(AActor, Target);
    P_FINISH;

    FVector Extent(SBPawn->CollisionRadius, Pawn->CollisionRadius, SBPawn->CollisionHeight);
    // One vector in retail: the direction to the target first, then the place in front of it.
    FVector Place = Target->Location - Pawn->Location;
    Place.Normalize();
    Place = Target->Location - Place * 70.0f;
    Place.Z = Target->Location.Z - Target->CollisionHeight + SBPawn->CollisionHeight;

    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, Pawn, Place, Pawn->Location, TRACE_SafeInteraction, Extent);
    if (Hit.Time == 1.0f) {
        FVector Below = Place - GMath_UnitZ * 15.0f;
        GetLevel()->SingleLineCheck(Hit, Pawn, Below, Place, TRACE_SafeInteraction, Extent);
        if (Hit.Time < 1.0f) {
            *(UBOOL *)Result = 1;
            return;
        }
    }
    *(UBOOL *)Result = 0;
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_SafeInteraction()
{
    EscapeNative(&ASPlayerController::execAreaIsSafeToInteract);
}
