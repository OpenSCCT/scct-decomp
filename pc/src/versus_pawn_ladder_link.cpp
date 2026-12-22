// versus_pawn_ladder_link.cpp -- bodies the climbing pawn calls, linked in as context
//
// The check result's constructor follows the recorded unit at 0x927b0, held out of line. The script
// events follow the recorded units of those events (versus_vd7_item_0049.cpp and
// versus_pawn_script_events.cpp), which declare their own classes. Never a unit.
#define PAWN_ZERO_THROUGH_POINTER
#include "versus_pawn_ladder_layout.h"

__declspec(noinline) FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0), Time(InTime),
      Item(-1), Material(0), bNonBlocking(0)
{
}

extern const FVector *LastDelta;

// FAKEMATCH: the original is ASBasePawn::moveSmooth, 0x1cc770. This body tells the link that the
// address of the move goes on to code the link cannot see.
__declspec(noinline) void ASBasePawn::moveSmooth(const FVector &Delta)
{
    LastDelta = &Delta;
}

UBOOL MoveActorBy(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                  FCheckResult *Hit, UBOOL Flags);

// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780, which is 4328 bytes in retail. This body
// tells the link that it reads the move and the rotation and that it keeps no address of the
// result.
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                                             UBOOL bNoFail, UBOOL bUnused)
{
    FCheckResult Result = Hit;
    FVector Move = Delta;
    FRotator Turned = NewRotation;
    UBOOL bMoved = MoveActorBy(this, Actor, Move, Turned, &Result,
                               bTest + bIgnorePawns + bIgnoreBases + bNoFail + bUnused);
    Hit = Result;
    return bMoved;
}

__declspec(noinline) void AController::eventTopSynchro()
{
    ProcessEvent(FindFunctionChecked(NAME_TopSynchro, 0), 0, 0);
}

struct AController_eventNotifyHitWall_Parms {
    FVector HitNormal;
    AActor *Wall;
    UBOOL   ReturnValue;
};

__declspec(noinline) UBOOL AController::eventNotifyHitWall(FVector HitNormal, AActor *Wall)
{
    AController_eventNotifyHitWall_Parms Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_NotifyHitWall)) {
        Parms.HitNormal = HitNormal;
        Parms.Wall = Wall;
        ProcessEvent(FindFunctionChecked(NAME_NotifyHitWall, 0), &Parms, 0);
    }
    return Parms.ReturnValue;
}
