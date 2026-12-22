// versus_level_move_delta_link.cpp -- bodies for ULevel's move functions, linked in as context
//
// They tell the link what a caller of the retail functions can rely on: the check result is filled
// in and its address is not kept, while the addresses of the move and the rotation go on to code
// the link cannot see. versus_level_checks_users.cpp holds them to the ordinary member convention.
#include "versus_pawn_physics_layout.h"

void ActorMoved(AActor *Actor, const FVector *Delta, const FRotator *Rotation);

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
    ActorMoved(Actor, &Delta, &NewRotation);
    return Hit.Time > 0.f;
}

// FAKEMATCH: the original is ULevel::FarMoveActor, 0x11b4b0
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bAttachedMove)
{
    if (!bTest && !bNoCheck && !bAttachedMove)
        Actor->Location = Destination;
    ActorMoved(Actor, &Destination, 0);
    return Actor->Location.X > 0.f;
}
