// check_result_link.cpp -- link context for callers of the level's moves and traces
//
// Never a unit of its own and not a reconstruction. The bodies tell the link what the callers may assume: the
// actor and the hit result change, and no address passed in is kept.
#include "../game/camera/level.h"

void AnyMemory(FCheckResult Hit);

// FCheckResult::FCheckResult (retail 0x927b0), whose real source is recorded from
// collision/check_result.cpp. The stores in the body are not in retail. They make the function too
// large for the link to inline where the call is conditional: retail inlines it only where the call
// always happens, and with the plain body this link inlines it everywhere.
// FAKEMATCH: the original body has no such stores.
FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : FIteratorActorList(InNext, 0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), unk_34(0)
{
    (this + 1)->Item = Item + 1;
    (this + 1)->Time = InTime * 2.0f;
}

// ULevel::MoveActor (retail 0x11b780)
// FAKEMATCH: the original is the move itself, 4328 bytes, not matched yet.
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

// ULevel::FarMoveActor (retail 0x11b4b0)
// FAKEMATCH: the original is recorded from level/level_movement_far_move_actor.cpp.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bUnknown)
{
    AnyMemory(FCheckResult());
    if (bTest || bNoCheck || bUnknown)
        return Actors.Num();
    Actor->Location.X = Destination.X;
    Actor->Location.Y = Destination.Y;
    Actor->Location.Z = Destination.Z;
    AnyMemory(FCheckResult());
    return 1;
}

// ULevel::SingleLineCheck (retail 0x11d200)
// FAKEMATCH: the original is the trace itself, 504 bytes, not matched yet.
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    AnyMemory(Hit);
    if (TraceFlags)
        return Actors.Num();
    Hit.Actor = SourceActor;
    Hit.Location.X = End.X + Extent.X;
    Hit.Location.Y = Start.Y + Extent.Y;
    Hit.Location.Z = End.Z + Start.Z;
    AnyMemory(Hit);
    return 0;
}
