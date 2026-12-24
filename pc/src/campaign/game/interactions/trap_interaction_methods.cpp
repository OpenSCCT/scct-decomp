// trap_interaction_methods.cpp -- AETrapInteraction: the player opens a trapdoor, picks its lock or
// looks under it
#include <math.h>
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/pick_lock_system.h"
#include "../objects/trap_mover.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "trap_interaction.h"

// AETrapInteraction::IsAvailable: overrides the function of AEInteractObject. The trapdoor is
// closed. In a co-op game it is only shown when something stands on it.
UBOOL AETrapInteraction::IsAvailable()
{
    if (Level->bMultiplayerMap && InteractionPlayerController) {
        APawn *PlayerPawn = InteractionPlayerController->Pawn;
        if (Trap->FastPointCheck(Trap->ToWorld(
                FVector(Trap->OpenOffset.X * 0.5, 0, PlayerPawn->CrouchHeight + 10.0f)),
                FVector(Abs(Trap->OpenOffset.X * 0.5), Abs(Trap->OpenOffset.X * 0.5),
                    PlayerPawn->CrouchHeight), 1, 0))
            bDisplayOnly = 0;
        else
            bDisplayOnly = 1;
    }
    if (Trap->bClosed && AEInteractObject::IsAvailable())
        return 1;
    return 0;
}

// AETrapInteraction::PostInteract: overrides the function of AEInteractObject.
void AETrapInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    instigator->Interaction = 0;
    switch (MyActionType) {
    case TACT_Open:
        Trap->StopRigidBody();
        if (!Trap->Locked && Trap->bTriggerOnceOnly)
            XLevel->DestroyActor(this);
        break;
    case TACT_Optic:
        ((AEPlayerController *)instigator)->eventReturnFromInteraction();
        break;
    }
}

// AETrapInteraction::PostBeginPlay: overrides the function of AEInteractObject. Lies on the
// trapdoor.
void AETrapInteraction::PostBeginPlay()
{
    AEInteractObject::PostBeginPlay();
    LoadObject<AEGameplayObject>(0, L"EchelonIngredient.EPickLockSystem", 0, 1, 0);
    Trap = Cast<AETrapMover>(Owner);
    if (!Trap->bUseOpenWindowLowAnim)
        Trap->MoveTime = Trap->KeyRot[1].Pitch * (-1.46f / 16383.0f);
    SetCollisionSize(fabs(Trap->OpenOffset.X),
        ((AActor *)GetClass()->Defaults.Data)->CollisionHeight, 0);
    SetLocation(Trap->ToWorld(FVector(Trap->OpenOffset.X * 0.5f, 0, 0)));
}

// AETrapInteraction::InitInteract: overrides the function of AEInteractObject. A player on a ladder
// does it from there.
void AETrapInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    AEInteractObject::InitInteract(EPC, actionIdx);
    static FName s_NarrowLadder(L"s_NarrowLadder", FNAME_Intrinsic);
    static FName s_OpenWindow(L"s_OpenWindow", FNAME_Intrinsic);
    static FName s_OpenTrap(L"OpenTrap", FNAME_Intrinsic);
    static FName s_OpenTrapAsWindow(L"OpenTrapAsWindow", FNAME_Intrinsic);
    static FName s_PickTrap(L"PickTrap", FNAME_Intrinsic);
    static FName s_OpticTrap(L"OpticTrap", FNAME_Intrinsic);
    static FName s_OpticCable(L"s_OpticCable", FNAME_Intrinsic);
    static FName s_PickLock(L"s_PickLock", FNAME_Intrinsic);
    static FName s_PickCrouched(L"PickCrouched", FNAME_Intrinsic);
    EPC->Interaction = this;
    MyActionType = actionIdx;
    UBOOL bOnLadder = EPC->GetStateName() == s_NarrowLadder;
    switch (MyActionType) {
    case TACT_Open:
        if (bOnLadder) {
            EPC->bInTransition = 1;
            eventActorGotoState(EPC, s_NarrowLadder, s_OpenTrap);
        } else if (Trap->bUseOpenWindowLowAnim) {
            eventActorGotoState(EPC, s_OpenWindow, s_OpenTrapAsWindow);
        } else {
            eventActorGotoState(EPC, s_OpenWindow, s_OpenTrap);
        }
        break;
    case TACT_Pick:
        {
            AEPickLockSystem *LockSystem =
                (AEPickLockSystem *)EPC->GetHandledObject(EOBJTYPE_Lockpick,
                    AEPickLockSystem::StaticClass());
            LockSystem->Init(EPC, Trap, Trap->PickLockSetting);
        }
        if (!bOnLadder) {
            eventActorGotoState(EPC, s_PickLock, s_PickCrouched);
        } else {
            eventActorGotoState(EPC, s_NarrowLadder, s_PickTrap);
            EPC->Interaction->InitInteract(EPC, 0);
        }
        break;
    case TACT_Optic:
        if (!bOnLadder)
            eventActorGotoState(EPC, s_OpticCable, NAME_None);
        else
            eventActorGotoState(EPC, s_NarrowLadder, s_OpticTrap);
        break;
    }
}

// AETrapInteraction::Interact: overrides the function of AEInteractObject. The trapdoor opens.
void AETrapInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    Trap->eventTrigger(instigator->Pawn, instigator->Pawn, NAME_None);
    if (Trap->OpenEvent.PatternID != NAME_None && Trap->OpenEvent.PatternLabel != NAME_None)
        ((AEchelonLevelInfo *)Level)->sendPatternEvent(Trap->OpenEvent.PatternID,
            Trap->OpenEvent.PatternLabel, 0);
    AddChangedActor((AIEventType)62);
}

// AETrapInteraction::GetDescription: overrides the function of AEInteractObject.
void AETrapInteraction::GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc)
{
    if (Trap->bOpenAvailable) {
        if (!Trap->Locked)
            AddAction(actions, Localize(L"Interaction", L"Trap", L"Localization\\HUD", 0, 0, 1),
                TACT_Open);
        else
            AddAction(actions, Localize(L"Interaction", L"TrapPick", L"Localization\\HUD", 0, 0, 1),
                TACT_Pick);
    }
    if (!Trap->bNoOpticCable)
        AddAction(actions, Localize(L"Interaction", L"TrapOptic", L"Localization\\HUD", 0, 0, 1),
            TACT_Optic);
}

// AETrapInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player
// stands before the trap and looks at it.
void AETrapInteraction::SetInteractLocation(APawn *interactPawn)
{
    AEPawn *InteractEPawn = (AEPawn *)interactPawn;
    FCoords Coords = GMath.UnitCoords / Trap->Rotation;
    FVector MovePos = Trap->OpenOffset;
    MovePos.X -= InteractEPawn->CollisionRadius + 1.0f;
    InteractEPawn->m_locationStart = InteractEPawn->Location;
    InteractEPawn->m_orientationStart = InteractEPawn->Rotation;
    InteractEPawn->m_locationEnd = Trap->ToWorld(MovePos);
    InteractEPawn->m_orientationEnd = Coords.XAxis.Rotation();
}
