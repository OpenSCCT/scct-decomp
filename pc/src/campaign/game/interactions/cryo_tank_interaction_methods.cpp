// cryo_tank_interaction_methods.cpp -- AECryoTankInteraction: a player mixes the antidote at his
// side of the cryo tank
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../mission/inventory.h"
#include "../objects/cryo_blood_vial.h"
#include "../objects/cryo_tank.h"
#include "../objects/cryo_tank_side.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "cryo_tank_interaction.h"

// AECryoTankInteraction::Interact: overrides the function of AEInteractObject. The antidote is
// ready.
void AECryoTankInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    PostInteract(instigator);
    XLevel->DestroyActor(this);
}

// AECryoTankInteraction::PostInteract: overrides the function of AEInteractObject. The player
// leaves his side.
void AECryoTankInteraction::PostInteract(AController *instigator)
{
    AEPopObjectInteraction::PostInteract(instigator);
    if (MainCryoTank) {
        if (MainCryoTank->TankSideA == PlayerCryoSide)
            MainCryoTank->TankSideA = 0;
        else if (MainCryoTank->TankSideB == PlayerCryoSide)
            MainCryoTank->TankSideB = 0;
        if (!MainCryoTank->bMixCompleted && PlayerCryoSide->Mixer)
            PlayerCryoSide->Mixer->eventAltComCancel(1);
    }
}

// AECryoTankInteraction::InitInteract: overrides the function of AEInteractObject. The first player
// inserts the blood.
void AECryoTankInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    if (!MainCryoTank->bBloodInserted) {
        static FName s_ECryoBloodVial(L"ECryoBloodVial", FNAME_Intrinsic);
        AECryoBloodVial *Vial = (AECryoBloodVial *)EPC->EPawn->FullInventory->GetItemByClass(
            s_ECryoBloodVial);
        if (!Vial)
            return;
        Vial->eventProcessUseItem();
        Vial->bHidden = 0;
        Vial->Base->DetachFromBone(Vial);
        Vial->SetBase(CryoConsole, FVector(0, 0, 1));
        Vial->SetRelativeLocation(FVector(-16.6f, 23, -1.8f));
        Vial->SetRelativeRotation(FRotator(0, 32767, 0));
        if (Vial->eMonkeyBloodType != MainCryoTank->eAntidoteBlood)
            return;
        MainCryoTank->bBloodInserted = 1;
    }

    PlayerCryoSide = (AECryoTankSide *)EPC->GetHandledObject(EOBJTYPE_CryoTank,
        AECryoTankSide::StaticClass());
    PlayerCryoSide->LinkToTank(MainCryoTank, this, EPC);
    PopObject = PlayerCryoSide;
    AEPopObjectInteraction::InitInteract(EPC, actionIdx);
    if (MainCryoTank->TankSideB == PlayerCryoSide) {
        PopObject->SetRelativeRotation(PopObject->RelativeRotation + FRotator(0, 32767, 0));
    }
    static FName s_InteractWithObject(L"s_InteractWithObject", FNAME_Intrinsic);
    eventActorGotoState(EPC, s_InteractWithObject, NAME_None);
}

// AECryoTankInteraction::KeyEvent: overrides the function of AEInteractObject. Chooses a vial and
// mixes it. In a co-op game both players must be ready.
UBOOL AECryoTankInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta,
    INT iKey, UBOOL bAuto)
{
    UBOOL bResult = AEPopObjectInteraction::KeyEvent(key, action, delta, iKey, bAuto);
    if (PlayerCryoSide && !MainCryoTank->bResetting && action == IST_Press) {
        if (key == L"AnalogUp" || key == L"MoveForward") {
        } else if (key == L"AnalogDown" || key == L"MoveBackward") {
        } else if (key == L"AnalogLeft" || key == L"StrafeLeft") {
            PlayerCryoSide->SelectVial(0);
        } else if (key == L"AnalogRight" || key == L"StrafeRight") {
            PlayerCryoSide->SelectVial(1);
        } else if (key == L"Interaction") {
            if (!PlayerCryoSide->Mixer->Level->HeadsetPresent()) {
                UBOOL bPeerReady =
                    ((AEPlayerController *)PlayerCryoSide->Mixer->GetPeerEPC())->bAltComReady;
                if (!PlayerCryoSide->Mixer->bAltComReady
                        && MainCryoTank->IsValidVial(PlayerCryoSide))
                    PlayerCryoSide->Mixer->eventAltComReady(!bPeerReady);
                if (PlayerCryoSide->Mixer->bAltComReady && bPeerReady) {
                    PlayerCryoSide->Mixer->eventPlayAltComGo();
                    MainCryoTank->TankSideA->MixVial();
                    MainCryoTank->TankSideB->MixVial();
                }
            } else {
                PlayerCryoSide->MixVial();
            }
        }
    }
    return bResult;
}

// AECryoTankInteraction::GetDescription: overrides the function of AEInteractObject.
void AECryoTankInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    if (MainCryoTank)
        AddAction(actions, Localize(L"Interaction", L"Cryo", L"Localization\\HUD", 0, 0, 1));
}
