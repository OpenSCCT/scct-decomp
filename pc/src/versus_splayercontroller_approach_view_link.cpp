// versus_splayercontroller_approach_view_link.cpp -- the view of an approaching camera, as context
// of versus_splayercontroller_player_view.cpp
//
// The recorded source, versus_splayercontroller_approach_view.cpp, takes its arguments in other
// registers in this link than in retail. This form takes them where retail does. Not a unit.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

// ASPlayerController::GetApproachCamView. Name invented.
// FAKEMATCH: the original is GetApproachCamView, 0x1b01e0
void ASPlayerController::GetApproachCamView(AActor *&OutActor, FVector &OutLocation,
                                            FRotator &OutRotation, UBOOL bUpdate)
{
    ValidateViewTarget();
    OutActor = ViewTarget;
    if (((ASBasePawn *)Pawn)->UsedObject) {
        FVector Direction = Pawn->Location - ((ASBasePawn *)Pawn)->UsedObject->Location;
        INT Yaw = (INT)((FLOAT)atan2(Direction.Y, Direction.X) * 10430.219f);
        INT Pitch = (INT)((FLOAT)atan2(Direction.Z, sqrt(Direction.X * Direction.X
                                                  + Direction.Y * Direction.Y)) * 10430.219f);
        OutRotation = FRotator(Pitch, Yaw, 0);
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
