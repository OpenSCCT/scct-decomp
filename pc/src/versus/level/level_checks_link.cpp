// level_checks_link.cpp -- bodies for ULevel's move functions, linked in as context
//
// Not a reconstruction and never a unit. The bodies only tell the link what a caller of the retail
// functions can rely on: they fill in the check result, may change anything the actor can reach,
// and do not keep the address of an argument. level/level_checks_users.cpp holds them to the
// ordinary member convention.
#include "../game/pawn/pawn_physics_layout.h"

void ActorMoved(AActor *Actor);

// FAKEMATCH: the original is the 4338-byte function at 0x11b780. This body is invented.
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
    ActorMoved(Actor);
    return Hit.Time > 0.f;
}

// FAKEMATCH: the original is the function at 0x11b4b0, matched in
// level/level_movement_far_move_actor.cpp. This body is invented.
__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bAttachedMove)
{
    if (!bTest && !bNoCheck && !bAttachedMove)
        Actor->Location = Destination;
    ActorMoved(Actor);
    return Actor->Location.X > 0.f;
}
