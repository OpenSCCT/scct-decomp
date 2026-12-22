// versus_splayercontroller_level_move_link.cpp -- a body for ULevel::MoveActor, linked in as context
//
// It tells the link what ASPlayerController::ServerMove can rely on: the check result is filled in
// and the rotation is read, neither address is kept, while the address of the move goes on to code
// the link cannot see. versus_level_move_users.cpp holds it to the ordinary member convention.
#include "versus_pawn_physics_layout.h"

void ActorMoved(AActor *Actor, const FVector *Delta);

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
    Hit.Item = NewRotation.Pitch + NewRotation.Yaw + NewRotation.Roll
               + Test + IgnorePawns + IgnoreBases + NoFail + Unused;
    ActorMoved(Actor, &Delta);
    return Hit.Time > 0.f;
}
