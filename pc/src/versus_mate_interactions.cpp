// versus_mate_interactions.cpp -- when a player can take a spy bullet off a team mate
#define VERSUS_ROTATOR_VECTOR_CALLED
#include "versus_sbase_items_helpers.h"

extern "C" double __cdecl sqrt(double);

inline DOUBLE appSqrt(DOUBLE Value)
{
    return sqrt(Value);
}

// FVector::Normalize
inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// ASRemoveSpyBulletInteraction::CanUse
UBOOL ASRemoveSpyBulletInteraction::CanUse(ASPlayerController *TheController)
{
    if (!TheController || !TheController->Pawn)
        return 0;
    for (INT i = 0; i < GetLevel()->Actors.Num(); i++) {
        ASBasePawn *Other = (ASBasePawn *)GetLevel()->Actors(i);
        if (Other && Other->Health > 0 && !Other->bLyingOnGround) {
            FVector Direction, Facing;
            Direction = Other->Location - TheController->Pawn->Location;
            Direction.Normalize();
            Facing = Other->Rotation.Vector();
            Facing.Normalize();
            FCheckResult Hit(1.0f, 0);
            if (Other != TheController->Pawn && Other->bSpyBulletOn
                && Other->SPawnType == ((ASBasePawn *)TheController->Pawn)->SPawnType
                && (Other->Location - TheController->Pawn->Location).Size() < 200.0f
                && (Direction | TheController->Pawn->Rotation.Vector()) > 0.75
                && -(Facing | TheController->Pawn->Rotation.Vector()) > 0.75
                && GetLevel()->SingleLineCheck(Hit, this, Other->Location,
                                           TheController->Pawn->Location, 0x86, GMath_Zero)) {
                if (Mate != Other) {
                    Mate = Other;
                    eventReplicateMate(Other);
                }
                return 1;
            }
        }
    }
    return 0;
}
