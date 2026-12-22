// versus_pawn_modes_link.cpp -- level queries the pawn movement calls, linked in as context
//
// Never a unit of its own and not a reconstruction. The bodies tell the link what the callers may
// assume: the actor, the level and the hit result change, and no address passed in is kept.
#include "versus_pawn_modes_layout.h"

void AnyMemory(FCheckResult Hit);

// ULevel::MoveActor (retail 0x11b780)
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

// FixedTurnTo (retail 0x53200), as in versus_vd3_item_0212.cpp but with its parameters in the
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
