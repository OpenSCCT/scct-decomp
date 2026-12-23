// versus_pawn_fall_link.cpp -- the functions the falling and ladder physics call, linked in as
// context
//
// Never a unit of its own. The events have their units elsewhere; the copies here are written on
// this header's classes, so that the link gives the callers the registers retail uses.
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "versus_pawn_fall_layout.h"

struct AController_eventStickyBlast_Parms {
    AActor *Attached;
};

__declspec(noinline) void AController::eventStickyBlast(AActor *Attached)
{
    AController_eventStickyBlast_Parms Parms;
    Parms.Attached = Attached;
    ProcessEvent(FindFunctionChecked(NAME_StickyBlast, 0), &Parms, 0);
}

struct AController_eventDropAttack_Parms {
    ASBasePawn *PawnToAttack;
};

__declspec(noinline) void AController::eventDropAttack(ASBasePawn *PawnToAttack)
{
    AController_eventDropAttack_Parms Parms;
    Parms.PawnToAttack = PawnToAttack;
    ProcessEvent(FindFunctionChecked(NAME_DropAttack, 0), &Parms, 0);
}

struct AController_eventMyNotifyLanded_Parms {
    FVector HitNormal;
    FLOAT   TimeLeft;
    AActor *LandedOn;
    UBOOL   ReturnValue;
};

__declspec(noinline) UBOOL AController::eventMyNotifyLanded(FVector HitNormal, FLOAT TimeLeft,
                                                            AActor *LandedOn)
{
    AController_eventMyNotifyLanded_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.HitNormal = HitNormal;
    Parms.TimeLeft = TimeLeft;
    Parms.LandedOn = LandedOn;
    ProcessEvent(FindFunctionChecked(NAME_MyNotifyLanded, 0), &Parms, 0);
    return Parms.ReturnValue;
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
