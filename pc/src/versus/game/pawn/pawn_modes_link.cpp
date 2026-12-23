// pawn_modes_link.cpp -- level queries the pawn movement calls, linked in as context
//
// Never a unit of its own. MoveActor is a stand-in: it tells the link that the actor, the level and
// the hit result change and that no address passed in is kept. FixedTurnTo follows the executable.
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"

void AnyMemory(FCheckResult Hit);

// ULevel::MoveActor
// FAKEMATCH: the original is ULevel::MoveActor (0x11b780), 4328 bytes, not reconstructed.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnused)
{
    AnyMemory(Hit);
    if (bTest || bNoFail || bIgnorePawns || bIgnoreBases || bUnused)
        return Ticked;
    Hit.Time = 1.f;
    Actor->Location.X += Delta.X;
    Actor->Location.Y += Delta.Y;
    Actor->Location.Z += Delta.Z;
    Actor->Rotation = NewRotation;
    AnyMemory(Hit);
    return 1;
}

// FixedTurnTo (retail 0x53200), as in math/interpolation.cpp but with its parameters in the
// order the callers' argument evaluation shows
__declspec(noinline) INT FixedTurnTo(FLOAT Rate, INT Current, INT Desired)
{
    Current &= 0xFFFF;
    Desired &= 0xFFFF;
    INT Result = 0;
    if (Current == Desired)
        Result = Current;
    if (Current > Desired)
    {
        INT Delta = Current - Desired;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
    }
    else if (Desired > Current)
    {
        INT Delta = Desired - Current;
        if (Delta < 0x8000)
        {
            if (Delta > Rate)
                Result = (INT)(Current + Rate);
            else
                Result = Desired;
        }
        else
        {
            if (0x10000 - Delta > Rate)
                Result = (INT)(Current - Rate);
            else
                Result = Desired;
        }
    }
    return Result & 0xFFFF;
}
