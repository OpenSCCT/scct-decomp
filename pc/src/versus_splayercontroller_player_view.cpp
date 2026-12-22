// versus_splayercontroller_player_view.cpp -- picks the view of the player from the state of its
// controller
#define VERSUS_VECTOR_CALL __declspec(noinline)   // retail calls FVector::operator- here
#include "versus_splayer_moves.h"

// SBase.SWeaponAttaque, as far as the views use it
class ASWeaponAttaque : public AActor {
public:
    static UClass PrivateStaticClass;
    void UpdateLaser();
};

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
