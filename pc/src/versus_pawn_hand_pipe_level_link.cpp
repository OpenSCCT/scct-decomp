// versus_pawn_hand_pipe_level_link.cpp -- the level's move and line check, linked in as context
//
// They tell the link what a caller of the retail functions can rely on: the check result is filled
// in, and neither its address nor those of the move, the rotation and the line's end are kept.
// versus_pawn_hand_pipe_level_users.cpp holds both to the ordinary member convention. Never a unit.
#include "versus_pawn_hand_pipe_layout.h"

void ActorTouched(const void *Object, const FVector *Start, const FVector *Extent);

// FAKEMATCH: the original is ULevel::MoveActor, 0x11b780
__declspec(noinline) UBOOL ULevel::MoveActor(AActor *Actor, const FVector &Delta,
                                             const FRotator &NewRotation, FCheckResult &Hit,
                                             UBOOL Test, UBOOL IgnorePawns, UBOOL IgnoreBases,
                                             UBOOL NoFail, UBOOL Unused)
{
    Hit.Actor = Actor;
    Hit.Location = Delta;
    Hit.Normal = Delta;
    Hit.Time = Delta.X;
    Hit.Item = NewRotation.Yaw + Test + IgnorePawns + IgnoreBases + NoFail + Unused;
    ActorTouched(Actor, 0, 0);
    return Hit.Time > 0.f;
}

// FAKEMATCH: the original is ULevel::SingleLineCheck, 0x11d200
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    FCheckResult Test;
    Test.Time = End.X + TraceFlags;
    ActorTouched(SourceActor, &Start, &Extent);
    ActorTouched(&Test, 0, 0);
    Hit = Test;
    return Test.Time > 1.f;
}
