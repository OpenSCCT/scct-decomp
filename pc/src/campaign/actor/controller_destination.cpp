// controller_destination.cpp -- AController: waits until the pawn stands where MoveToDestination sent it
#include "../level/check_result.h"
#include "../level/level.h"
#include "../math/nearness.h"
#include "../script/script_frame.h"
#include "controller_destination.h"
#include "level_infos.h"
#include "pawns.h"

// AController::execPollMoveToDestination: the work of the latent MoveToDestination in each frame. It goes on until the
// pawn is there or stands still, turns it to its last direction and tells the script how it went. The name follows that
// of execPollFinishAnim.
void AControllerDestination::execPollMoveToDestination(FFrame &Stack, RESULT_DECL)
{
    FLOAT Speed = bWalkingBehaviour ? Pawn->Velocity.SizeSquared2D() : Pawn->Velocity.SizeSquared();
    if (!Pawn->Controller || !IsPawnMoving(Pawn) || Pawn->LinearSpeed * 0.02f > Speed) {
        Pawn->Acceleration = GDefaultVector;
        if (!AnglesAreNear(Pawn->Rotation.Yaw, Pawn->m_orientationEnd.Yaw)) {
            FCheckResult Hit(1.0f);
            FRotator NewRotation = Pawn->Rotation;
            NewRotation.Yaw = InterpolateRotatorValue(Pawn->AngularSpeed * Level->m_dT, NewRotation.Yaw,
                Pawn->m_orientationEnd.Yaw);
            Pawn->XLevel->MoveActor(Pawn, FVector(0.0f, 0.0f, 0.0f), NewRotation, Hit);
        } else {
            StateFrame->LatentAction = 0;
            const FVector &End = Pawn->m_locationEnd;
            const FVector &Place = Pawn->Location;
            if (!FPointsAreNear(Place, End, 0.01f) && !(bWalkingBehaviour && PointsAreNear2D(Place, End, 0.01f)))
                eventMoveToDestinationFailed();
            else
                eventMoveToDestinationSucceeded();
            Pawn->AnimBlendToAlpha(10, 0.0f, 0.1f);
            bWalkingBehaviour = 0;
        }
    }
}
