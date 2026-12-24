// missile_interaction_methods.cpp -- AEMissileInteraction: a player cuts a wire in the head of a
// cruise missile
#include "../../core/app_text.h"
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../objects/cruise_missile.h"
#include "../objects/cruise_missile_head.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "missile_interaction.h"

// AEMissileInteraction::Interact: overrides the function of AEInteractObject.
void AEMissileInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
}

// AEMissileInteraction::IsAvailable: overrides the function of AEInteractObject. The player stands
// in front.
UBOOL AEMissileInteraction::IsAvailable()
{
    FVector Direction = InteractionPlayerController->Pawn->Location;
    Direction.Z = Location.Z;
    Direction = (Direction - Location).SafeNormal();
    const FVector &Facing = (GMath.UnitCoords / Rotation).XAxis;
    if (Facing.X * Direction.X + Facing.Y * Direction.Y + Facing.Z * Direction.Z < -0.2f)
        return 0;
    return 1;
}

// AEMissileInteraction::PostInteract: overrides the function of AEInteractObject. The player leaves
// the head.
void AEMissileInteraction::PostInteract(AController *instigator)
{
    AEPopObjectInteraction::PostInteract(instigator);
    if (Missile) {
        if (Missile->MissileHeadA == MissileHead)
            Missile->MissileHeadA = 0;
        else if (Missile->MissileHeadB == MissileHead)
            Missile->MissileHeadB = 0;
        if (!Missile->bDefused && MissileHead->Defuser)
            MissileHead->Defuser->eventAltComCancel(1);
    }
    MissileHead->Defuser = 0;
}

// AEMissileInteraction::InitInteract: overrides the function of AEInteractObject. Shows the head
// from close by.
void AEMissileInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    MissileHead = (AECruiseMissileHead *)EPC->GetHandledObject(EOBJTYPE_MissileHead,
        AECruiseMissileHead::StaticClass());
    MissileHead->LinkToMissile(Missile, this, EPC);
    PopObject = MissileHead;
    EPC->eventAltComCancel(0);
    AEPopObjectInteraction::InitInteract(EPC, actionIdx);
    if (bInverted) {
        FVector InvertedLocation = PopObject->RelativeLocation;
        InvertedLocation.Y = -InvertedLocation.Y;
        PopObject->SetRelativeLocation(InvertedLocation);
        FRotator InvertedRotation = PopObject->RelativeRotation;
        InvertedRotation.Pitch = -InvertedRotation.Pitch;
        InvertedRotation.Yaw = 3000;
        PopObject->SetRelativeRotation(InvertedRotation);
    }
    static FName s_InteractWithObject(L"s_InteractWithObject", FNAME_Intrinsic);
    eventActorGotoState(EPC, s_InteractWithObject, NAME_None);
}

// AEMissileInteraction::KeyEvent: overrides the function of AEInteractObject. Chooses a wire and
// cuts it. In a co-op game both players must be ready.
UBOOL AEMissileInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
    UBOOL bAuto)
{
    UBOOL bResult = AEPopObjectInteraction::KeyEvent(key, action, delta, iKey, bAuto);
    if (MissileHead && action == IST_Press) {
        if (key == L"AnalogUp" || key == L"MoveForward") {
            MissileHead->SelectWire(0);
        } else if (key == L"AnalogDown" || key == L"MoveBackward") {
            MissileHead->SelectWire(1);
        } else if (key == L"AnalogLeft" || key == L"StrafeLeft") {
        } else if (key == L"AnalogRight" || key == L"StrafeRight") {
        } else if (key == L"Interaction") {
            if (!MissileHead->Defuser->Level->HeadsetPresent()) {
                UBOOL bPeerReady =
                    ((AEPlayerController *)MissileHead->Defuser->GetPeerEPC())->bAltComReady;
                if (!MissileHead->Defuser->bAltComReady
                    && MissileHead->iSelectedWire == Missile->GetChosenWire(MissileHead))
                    MissileHead->Defuser->eventAltComReady(!bPeerReady);
                if (MissileHead->Defuser->bAltComReady && bPeerReady) {
                    MissileHead->Defuser->eventPlayAltComGo();
                    Missile->Defuse(Missile->MissileHeadA);
                    Missile->Defuse(Missile->MissileHeadB);
                }
            } else {
                Missile->Defuse(MissileHead);
            }
        }
    }
    return bResult;
}

// AEMissileInteraction::GetDescription: overrides the function of AEInteractObject.
void AEMissileInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"Missile", L"Localization\\HUD", 0, 0, 1));
}
