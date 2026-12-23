// versus_sbase_weapon_defense_link.cpp -- the level's moves and the result of a trace, linked in as
// context for the tick of the guards' weapons. Never a unit of its own.
#include "versus_sbase_defense_layout.h"

void AnyMemory(FCheckResult Hit);

// FCheckResult::FCheckResult (0x927b0, recorded from versus_check_result.cpp)
__declspec(noinline) FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(*GMath_Zero), Normal(*GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0)
{
    *(UBOOL *)unk_34 = 0;
}

// ULevel::MoveActor (0x11b780)
// FAKEMATCH: the original is the move itself, 4328 bytes, 0x11b780.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, FVector *Refused)
{
    AnyMemory(Hit);
    if (bTest || bNoFail || bIgnorePawns || bIgnoreBases || Refused)
        return Actors.Num();
    Hit.Time = 1.0f;
    Actor->Location.X += Delta.X;
    Actor->Location.Y += Delta.Y;
    Actor->Location.Z += Delta.Z;
    Actor->Rotation = NewRotation;
    AnyMemory(Hit);
    return 1;
}

// ULevel::FarMoveActor (0x11b4b0)
// FAKEMATCH: the original is recorded from versus_vd6_item_0383.cpp, 0x11b4b0.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnk5)
{
    AnyMemory(FCheckResult());
    if (bTest || bNoCheck || bUnk5)
        return Actors.Num();
    Actor->Location.X = Destination.X;
    Actor->Location.Y = Destination.Y;
    Actor->Location.Z = Destination.Z;
    AnyMemory(FCheckResult());
    return 1;
}
