// versus_level_checks_link.cpp -- bodies for ULevel's move functions, linked in as context
//
// Not a reconstruction and never a unit. The bodies only tell the link what a caller of the retail
// functions can rely on: they fill in the check result, may change anything the actor can reach,
// and do not keep the address of an argument. versus_level_checks_users.cpp holds them to the
// ordinary member convention.
#include "versus_pawn_physics_layout.h"

void ActorMoved(AActor *Actor);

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

__declspec(noinline) UBOOL ULevel::FarMoveActor(AActor *Actor, const FVector &Destination,
                                                UBOOL bTest, UBOOL bNoCheck, UBOOL bAttachedMove)
{
    if (!bTest && !bNoCheck && !bAttachedMove)
        Actor->Location = Destination;
    ActorMoved(Actor);
    return Actor->Location.X > 0.f;
}
