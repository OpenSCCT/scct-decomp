// player_view.cpp -- picks the view of the player from the state of its
// controller

#include "splayer_moves.h"

// SBase.SWeaponAttaque, as far as the views use it
class ASWeaponAttaque : public AActor {
public:
    static UClass PrivateStaticClass;
    void UpdateLaser();
};

// ASPlayerController::GetPlayerView: picks the view for the state the controller is in, then moves
// the lasers of the attackers' weapons once for each frame. Name invented.
void ASPlayerController::GetPlayerView(AActor *&OutActor, FVector &OutLocation,
                                       FRotator &OutRotation, UBOOL bUpdate)
{
    FName State = StateFrame->StateNode->GetFName();
    if (State == NAME_s_UseObject_Mirador) {
        GetMiradorView(OutActor, OutLocation, OutRotation, bUpdate);
    } else if (State == NAME_s_UseObject_StickyCam_SmoothToPosition) {
        GetApproachCamView(OutActor, OutLocation, OutRotation, bUpdate);
    } else if (State == NAME_s_UseObject_StickyCam || State == NAME_s_UseObject_CamNetwork) {
        GetUsedCamView(OutActor, OutLocation, OutRotation, bUpdate);
    } else if (State == NAME_s_MultiSpectating || State == NAME_s_Spectating_Visitor
               || State == NAME_s_MultiSpectating_WhenKilled) {
        GetSpectatorView(OutActor, OutLocation, OutRotation, bUpdate);
    } else if (State == NAME_s_PlayerFalling_OutOfWorld && SPawnType == 0) {
        ValidateViewTarget();
        OutActor = ViewTarget;
        OutLocation = vCamLocWhenFallingDead;
        if (Pawn)
            OutRotation = (Pawn->Location - vCamLocWhenFallingDead).Rotation();
    } else {
        GetBaseView(OutActor, OutLocation, OutRotation, bUpdate);
    }
    vCamLocation = OutLocation;
    rCamRotation = OutRotation;
    static FLOAT LastLaserTime;
    if (bUpdate && LastLaserTime != Level->TimeSeconds) {
        LastLaserTime = Level->TimeSeconds;
        for (INT i = 0; i < XLevel->Actors.Num(); i++) {
            ASBasePawn *Other = Cast<ASBasePawn>(XLevel->Actors(i));
            if (Other && Other->SPawnType == 0) {
                ASWeaponAttaque *Weapon = Cast<ASWeaponAttaque>(((ASPawnAttaque *)Other)->WeaponDummy);
                if (Weapon)
                    Weapon->UpdateLaser();
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerViewFunction)(AActor *&, FVector &, FRotator &, UBOOL);
void EscapeView(PlayerViewFunction);
void Driver_GetPlayerView()
{
    EscapeView(&ASPlayerController::GetPlayerView);
}

// The recorded source, game/player/approach_view.cpp, takes its arguments in other
// registers in this link than in retail. This form takes them where retail does. Not a unit.

// The link reads the functions below as context. Other sources record them.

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
