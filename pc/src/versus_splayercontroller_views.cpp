// versus_splayercontroller_views.cpp -- where the player of an ASPlayerController looks from
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

// SBase.SProjoFixe
class ASProjoFixe : public ASOrientableObject {
public:
    FVector CameraOffset;
};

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
    Player->GetUsedCamView(Actors[1], Locations[1], Rotations[1], Flags[1]);
    Player->GetMiradorView(Actors[2], Locations[2], Rotations[2], Flags[2]);
    Player->GetSpectatorView(Actors[3], Locations[3], Rotations[3], Flags[3]);
}
