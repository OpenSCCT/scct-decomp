// pawn_destination.cpp -- the way of a pawn to the place where a state function sent it
#include "../level/check_result.h"
#include "../level/level.h"
#include "controllers.h"
#include "level_infos.h"
#include "pawns.h"

// IsPawnMoving: takes a pawn one frame nearer to its end and turns it. Returns whether it still has a way to go. The
// name is invented.
bool IsPawnMoving(APawn *Pawn)
{
    FVector Way = Pawn->m_locationEnd - Pawn->Location;
    if (Pawn->Controller->bWalkingBehaviour)
        Way.Z = 0.0f;
    FLOAT Distance = Way.Size();
    if (Distance < 0.01f || Pawn->LinearSpeed == 0.0f)
        return false;

    FVector Move = Way.SafeNormal() * (Pawn->Level->m_dT * Pawn->LinearSpeed);
    if (Move.Size() < Distance)
        Pawn->Acceleration = Move / Pawn->Level->m_dT;
    else
        Pawn->Acceleration = Way / Pawn->Level->m_dT;

    FCheckResult Hit(1.0f);
    FRotator NewRotation = Pawn->Rotation;
    NewRotation.Yaw = InterpolateRotatorValue(Pawn->AngularSpeed * Pawn->Level->m_dT, NewRotation.Yaw,
        Pawn->m_orientationEnd.Yaw);
    Pawn->XLevel->MoveActor(Pawn, FVector(0.0f, 0.0f, 0.0f), NewRotation, Hit);
    return true;
}
