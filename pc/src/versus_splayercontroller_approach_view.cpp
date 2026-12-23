// versus_splayercontroller_approach_view.cpp -- the view while the camera flies to a sticky camera
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

// The angle of a direction, in radians. Name invented.
inline FLOAT ArcTan2(FLOAT Y, FLOAT X) { return ((FLOAT)atan2(Y, X)); }

// The rotation that looks along a direction, in 65536 parts of a circle. Name invented.
inline FRotator GetRotation(const FVector &Direction)
{
    FRotator Rotation;
    Rotation.Yaw = (INT)(ArcTan2(Direction.Y, Direction.X) * 10430.219f);
    Rotation.Pitch = (INT)(ArcTan2(Direction.Z, appSqrt(Direction.X * Direction.X
                                                       + Direction.Y * Direction.Y))
                           * 10430.219f);
    Rotation.Roll = 0;
    return Rotation;
}

// ASPlayerController::GetApproachCamView: the view while the camera flies to the sticky camera or
// network camera the pawn uses. Name invented.
void ASPlayerController::GetApproachCamView(AActor *&OutActor, FVector &OutLocation,
                                            FRotator &OutRotation, UBOOL bUpdate)
{
    ValidateViewTarget();
    OutActor = ViewTarget;
    if (((ASBasePawn *)Pawn)->UsedObject) {
        OutRotation = GetRotation(Pawn->Location - ((ASBasePawn *)Pawn)->UsedObject->Location);
        FCoords Axes = GMath.UnitCoords / Rotation;
        OutLocation = ((ASBasePawn *)Pawn)->UsedObject->Location + Axes.XAxis * 30.f;
        FLOAT Step = Clamp<FLOAT>((m_camera->m_PrevPosition - OutLocation).Size(), 0.f,
                                  Level->m_dT * 2000.f);
        OutLocation = m_camera->m_PrevPosition
                      - (m_camera->m_PrevPosition - OutLocation).SafeNormal() * Step;
        m_camera->m_PrevPosition = OutLocation;
        if ((OutLocation - ((ASBasePawn *)Pawn)->UsedObject->Location).Size() < 80.f)
            eventChangeState(NAME_s_UseObject_StickyCam, NAME_None, 1);
    } else {
        GetBaseView(OutActor, OutLocation, OutRotation, bUpdate);
    }
    vCamLocation = OutLocation;
    rCamRotation = OutRotation;
}

// Scaffolding for the link, not part of the unit.
void Driver_ApproachView(ASPlayerController *Player, AActor **Actors, FVector *Locations,
                         FRotator *Rotations, UBOOL *Flags)
{
    Player->GetApproachCamView(Actors[0], Locations[0], Rotations[0], Flags[0]);
    Player[1].GetApproachCamView(Actors[1], Locations[1], Rotations[1], Flags[1]);
}
