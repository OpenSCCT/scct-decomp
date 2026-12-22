// versus_splayercontroller_views.cpp -- where the player of an ASPlayerController looks from
#include "versus_splayer_moves.h"

// SBase.SProjoFixe
class ASProjoFixe : public ASOrientableObject {
public:
    FVector CameraOffset;
};

// The rotation that looks along a direction, in 65536 parts of a circle. Name invented.
inline FRotator GetRotation(const FVector &Direction)
{
    FRotator Rotation;
    Rotation.Yaw = (INT)((FLOAT)atan2(Direction.Y, Direction.X) * 10430.219f);
    Rotation.Pitch = (INT)((FLOAT)atan2(Direction.Z, appSqrt(Direction.X * Direction.X
                                                             + Direction.Y * Direction.Y))
                           * 10430.219f);
    Rotation.Roll = 0;
    return Rotation;
}

// Watches the pawn, or the controller itself without one, once what it watched is gone. Name
// invented.
__forceinline void ASPlayerController::ValidateViewTarget()
{
    if (!Pawn || !ViewTarget || ViewTarget->bDeleteMe) {
        if (Pawn && !Pawn->bDeleteMe)
            SetViewTarget(Pawn);
        else
            SetViewTarget(this);
    }
}

// ASPlayerController::GetBaseView: the view of the camera that follows the pawn. Name invented.
void ASPlayerController::GetBaseView(AActor *&OutActor, FVector &OutLocation,
                                     FRotator &OutRotation, UBOOL bUpdate)
{
    ValidateViewTarget();
    OutActor = ViewTarget;
    OutLocation = ViewTarget->Location;
    if (m_camera) {
        if (bBehindView && !bFirstPersonWithPawn) {
            if (m_camera->StateFrame->StateNode->GetFName() == NAME_s_Following)
                m_camera->GetDebugView((UBOOL)ViewTarget, OutLocation, OutRotation, bUpdate);
        } else {
            m_camera->GetView(OutLocation, OutRotation);
        }
    }
    m_camera->m_PrevPosition = OutLocation;
    vCamLocation = OutLocation;
    rCamRotation = OutRotation;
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

// ASPlayerController::GetUsedCamView: the view of the sticky camera or network camera the pawn
// uses. Name invented.
void ASPlayerController::GetUsedCamView(AActor *&OutActor, FVector &OutLocation,
                                        FRotator &OutRotation, UBOOL bUpdate)
{
    ValidateViewTarget();
    OutActor = ViewTarget;
    if (((ASBasePawn *)Pawn)->UsedObject) {
        OutActor = ((ASBasePawn *)Pawn)->UsedObject;
        ASOrientableObject *Camera = (ASOrientableObject *)((ASBasePawn *)Pawn)->UsedObject;
        FVector Forward;
        {
            FRotator Constraint;
            Constraint.Pitch = (INT)Camera->PitchConstraint.X;
            Constraint.Yaw = (INT)Camera->YawConstraint.X;
            Constraint.Roll = (INT)Camera->RollConstraint.X;
            Forward = Constraint.Vector();
        }
        OutLocation = ((ASBasePawn *)Pawn)->UsedObject->Location + Forward * 3.f;
        if (StateFrame->StateNode->GetFName() == NAME_s_UseObject_CamNetwork)
            OutLocation += ((ASBasePawn *)Pawn)->UsedObject->Rotation.Vector() * 5.f;
        OutRotation = ((ASBasePawn *)Pawn)->UsedObject->Rotation;
    } else {
        GetBaseView(OutActor, OutLocation, OutRotation, bUpdate);
    }
    vCamLocation = OutLocation;
    rCamRotation = OutRotation;
}

// ASPlayerController::GetMiradorView: the view from the watchtower projector the pawn uses. Name
// invented.
void ASPlayerController::GetMiradorView(AActor *&OutActor, FVector &OutLocation,
                                        FRotator &OutRotation, UBOOL bUpdate)
{
    ValidateViewTarget();
    OutActor = ViewTarget;
    if (((ASBasePawn *)Pawn)->UsedObject) {
        OutActor = ((ASBasePawn *)Pawn)->UsedObject;
        FCoords Axes = GMath.UnitCoords / ((ASBasePawn *)Pawn)->UsedObject->Rotation;
        ASProjoFixe *Projector = (ASProjoFixe *)((ASBasePawn *)Pawn)->UsedObject;
        OutLocation = Projector->Location + Axes.XAxis * Projector->CameraOffset.X
                      + Axes.YAxis * Projector->CameraOffset.Y
                      + Axes.ZAxis * Projector->CameraOffset.Z;
        OutRotation = ((ASBasePawn *)Pawn)->UsedObject->Rotation;
    } else {
        GetBaseView(OutActor, OutLocation, OutRotation, bUpdate);
    }
    vCamLocation = OutLocation;
    rCamRotation = OutRotation;
}

// ASPlayerController::GetSpectatorView: the view of a player who watches another one. Name
// invented.
void ASPlayerController::GetSpectatorView(AActor *&OutActor, FVector &OutLocation,
                                          FRotator &OutRotation, UBOOL bUpdate)
{
    if (ViewTarget) {
        OutActor = ViewTarget;
        OutLocation = ViewTarget->Location;
        bBehindView = 1;
        if (m_camera->StateFrame->StateNode->GetFName() == NAME_s_Following)
            m_camera->GetDebugView((UBOOL)ViewTarget, OutLocation, OutRotation, bUpdate);
        m_camera->m_PrevPosition = OutLocation;
    }
    vCamLocation = OutLocation;
    rCamRotation = OutRotation;
}

// Scaffolding for the link, not part of the unit.
void Driver_Views(ASPlayerController *Player, AActor **Actors, FVector *Locations,
                  FRotator *Rotations, UBOOL *Flags)
{
    Player->GetBaseView(Actors[0], Locations[0], Rotations[0], Flags[0]);
    Player->GetApproachCamView(Actors[1], Locations[1], Rotations[1], Flags[1]);
    Player->GetUsedCamView(Actors[2], Locations[2], Rotations[2], Flags[2]);
    Player->GetMiradorView(Actors[3], Locations[3], Rotations[3], Flags[3]);
    Player->GetSpectatorView(Actors[4], Locations[4], Rotations[4], Flags[4]);
}
