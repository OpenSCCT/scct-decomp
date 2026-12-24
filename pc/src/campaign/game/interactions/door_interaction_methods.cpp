// door_interaction_methods.cpp -- AEDoorInteraction: everything a character can do with a door
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../core/app_text.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/noise.h"
#include "../ai/ai_controller.h"
#include "../mission/echelon_game_info.h"
#include "../objects/pick_lock_system.h"
#include "../objects/sliding_door.h"
#include "../objects/swinging_door.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "door_interaction.h"

// AEDoorInteraction::IsLocked: overrides the function of AEInteractObject. The optic cable does not
// occupy the door.
UBOOL AEDoorInteraction::IsLocked()
{
    return (MyOpener && MyActionType != DACT_Optic) ? true : false;
}

// AEDoorInteraction::SetActionIdx: overrides the function of AEInteractObject.
void AEDoorInteraction::SetActionIdx(BYTE actionIdx)
{
    MyActionType = actionIdx;
}

// AEDoorInteraction::GetEndLocation: where a character stands after it went through the door.
FVector AEDoorInteraction::GetEndLocation(APawn *interactPawn) const
{
    FVector EndLocation = Owner->Location;
    FCoords Coords = GMath.UnitCoords / Owner->Rotation;
    if (MyDoor->GetLocationSide(interactPawn->Location) != eSide_Front)
        Coords.YAxis = -Coords.YAxis;
    EndLocation -= Coords.YAxis * 42.0f;
    EndLocation -= Coords.XAxis * 45.5f;
    return EndLocation;
}

// AEDoorInteraction::PostBeginPlay: overrides the function of AEInteractObject. The owner is a
// handle or a knob of the door.
void AEDoorInteraction::PostBeginPlay()
{
    AEInteractObject::PostBeginPlay();
    StaticLoadObject(AEGameplayObject::StaticClass(), 0, L"EchelonIngredient.EPickLockSystem", 0,
        LOAD_NoFail, 0);
    MyDoor = Cast<AESwingingDoor>(Owner->Owner);
}

// AEDoorInteraction::IsAvailable: overrides the function of AEInteractObject. The player stands at
// the height of the door, and nothing is between them. The other player does not use the door.
UBOOL AEDoorInteraction::IsAvailable()
{
    if (Abs(InteractionPlayerController->Pawn->Location.Z
            - InteractionPlayerController->Pawn->CollisionHeight + 95.0f - Location.Z) > 15.0f)
        return 0;
    FLOAT Side = MyDoor->GetLocationSide(InteractionPlayerController->Pawn->Location) == eSide_Front
        ? -1.0f : 1.0f;
    FVector HitLocation, HitNormal;
    AActor *HitActor = TraceCheck(HitLocation, HitNormal,
        InteractionPlayerController->Pawn->Location,
        Owner->ToWorld(Side * FVector(0, 15.0f, 0)), GDefaultVector, 0, 3, 1, 0, 0);
    if (Level->bMultiplayerMap) {
        if (MyDoor->eStatus == DST_Closed
            && !InteractionPlayerController->Pawn->FastPointCheck(
                GetEndLocation(InteractionPlayerController->Pawn),
                FVector(35.0f, 35.0f, 60.0f), 1, 0))
            return 0;
        for (INT i = 0; i < ((AEchelonGameInfo *)Level->Game)->pPlayerList.Num(); i++) {
            if (((AEchelonGameInfo *)Level->Game)->pPlayerList(i) != InteractionPlayerController
                && ((AEchelonGameInfo *)Level->Game)->pPlayerList(i)->Interaction
                && ((AEchelonGameInfo *)Level->Game)->pPlayerList(i)->Interaction == this)
                return 0;
        }
    }
    return (HitActor && HitActor != InteractionPlayerController->Pawn) ? 0 : 1;
}

// AEDoorInteraction::InitInteract: overrides the function of AEInteractObject. Starts what the
// character chose.
void AEDoorInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    if (MyOpener && MyOpener != instigator && MyOpener->Pawn && MyOpener->Pawn->bIsNPCPawn)
        return;
    if (instigator->Pawn && instigator->Pawn->bIsNPCPawn)
        bLock = 1;
    instigator->Interaction = this;
    MyOpener = instigator;
    AEPawn *EPawn = (AEPawn *)instigator->Pawn;
    bLeftSide = MyDoor->GetLocationSide(EPawn->Location) == eSide_Front;
    AEPlayerController *EPC = 0;
    if (instigator->bIsPlayer)
        EPC = (AEPlayerController *)instigator;
    ((AEPawn *)instigator->Pawn)->bLeftSideDoor = bLeftSide;

    static FName s_FirstPersonTargeting(L"s_FirstPersonTargeting", FNAME_Intrinsic);
    static FName s_OpenDoor(L"s_OpenDoor", FNAME_Intrinsic);
    static FName s_Interpolating(L"s_Interpolating", FNAME_Intrinsic);
    static FName s_OpticCable(L"s_OpticCable", FNAME_Intrinsic);
    static FName s_PickLock(L"s_PickLock", FNAME_Intrinsic);
    static FName s_BreakLock(L"s_BreakLock", FNAME_Intrinsic);
    static FName s_OpenDoorStealth(L"s_OpenDoorStealth", FNAME_Intrinsic);
    static FName s_Carry(L"s_Carry", FNAME_Intrinsic);
    static FName s_BackToFirstPerson(L"BackToFirstPerson", FNAME_Intrinsic);
    static FName s_BeginStealth(L"BeginStealth", FNAME_Intrinsic);
    static FName s_Locked(L"Locked", FNAME_Intrinsic);
    static FName s_UnLocked(L"UnLocked", FNAME_Intrinsic);
    static FName s_SlideOpen(L"SlideOpen", FNAME_Intrinsic);
    static FName s_SlideOpenLocked(L"SlideOpenLocked", FNAME_Intrinsic);
    static FName s_SlideOpenForceStand(L"SlideOpenForceStand", FNAME_Intrinsic);
    static FName s_SlideClose(L"SlideClose", FNAME_Intrinsic);
    static FName s_Open(L"Open", FNAME_Intrinsic);
    static FName s_Close(L"Close", FNAME_Intrinsic);
    static FName s_BashLocked(L"BashLocked", FNAME_Intrinsic);
    static FName s_BashUnLocked(L"BashUnLocked", FNAME_Intrinsic);
    static FName s_BashStealth(L"BashStealth", FNAME_Intrinsic);
    static FName s_PickStand(L"PickStand", FNAME_Intrinsic);
    static FName s_DoPick(L"DoPick", FNAME_Intrinsic);

    UBOOL bCarry = EPC && EPC->IsInState(s_Carry);
    MyDoor->beeingBashed = 0;
    MyActionType = actionIdx;
    switch (actionIdx) {
    case DACT_Open:
        if (EPC) {
            if (EPC->IsInState(s_FirstPersonTargeting))
                EPC->JumpLabel = s_BackToFirstPerson;
            if (MyDoor->IsLocked(EPawn) || !MyDoor->Usable) {
                eventActorGotoState(instigator, bCarry ? s_Carry : s_OpenDoor, s_Locked);
                break;
            }
        }
        if (MyDoor->eStatus == DST_Closed) {
            eventActorGotoState(instigator, bCarry ? s_Carry : s_OpenDoor, s_UnLocked);
        } else if (MyDoor->eStatus == DST_Closing) {
            if (!Level->bMultiplayerMap) {
                EPC->JumpLabel = NAME_None;
                MyDoor->eventMakeGroupReturn(MyDoor);
                MyOpener = 0;
                return;
            }
            if (MyDoor->Instigator == instigator->Pawn && instigator->Pawn->bIsPlayerPawn) {
                EPC->JumpLabel = NAME_None;
                MyDoor->eventMakeGroupReturn(MyDoor);
                MyOpener = 0;
            }
            PostInteract(instigator);
            return;
        } else if (EPC) {
            if (!EPC->eventFinishDoorOpening(1))
                return;
        }
        break;
    case DACT_OpenSlide: {
        AESlidingDoor *Sliding = Cast<AESlidingDoor>(MyDoor);
        if (EPC && (MyDoor->IsLocked(EPawn) || !MyDoor->Usable)) {
            eventActorGotoState(instigator, bCarry ? s_Carry : s_OpenDoor, s_SlideOpenLocked);
        } else {
            MyDoor->MoveTime = MyDoor->DrawScale3D.X * MyDoor->DrawScale * 1.3f;
            MyDoor->GlideType = 1;
            eventActorGotoState(instigator, bCarry ? s_Carry : s_OpenDoor,
                Sliding && Sliding->bForceStand ? s_SlideOpenForceStand : s_SlideOpen);
        }
        break;
    }
    case DACT_Stealth:
        if (!MyDoor->IsLocked(EPawn) && MyDoor->Usable) {
            bStealthForceClose = 0;
            MyDoor->Instigator = instigator->Pawn;
            eventActorGotoState(instigator, s_OpenDoorStealth, s_BeginStealth);
        } else {
            MyActionType = DACT_Open;
            eventActorGotoState(instigator, s_OpenDoor, s_Locked);
        }
        break;
    case DACT_Bash:
        if (EPC && EPC->IsInState(s_FirstPersonTargeting))
            EPC->JumpLabel = s_BackToFirstPerson;
        MyDoor->beeingBashed = 1;
        if (!MyDoor->IsLocked(EPawn) && MyDoor->Usable) {
            if (MyDoor->eStatus == DST_Closed) {
                if (EPC && EPC->IsInState(s_FirstPersonTargeting) && EPC->bIsPlayer)
                    EPC->bInTransition = 1;
                eventActorGotoState(instigator, s_OpenDoor, s_BashUnLocked);
            } else {
                EPC->bInTransition = 1;
                eventActorGotoState(EPC, s_OpenDoorStealth, s_BashStealth);
            }
        } else {
            MyActionType = DACT_Open;
            if (EPC && EPC->IsInState(s_FirstPersonTargeting) && EPC->bIsPlayer)
                EPC->bInTransition = 1;
            eventActorGotoState(instigator, s_OpenDoor, s_BashLocked);
        }
        break;
    case DACT_Break:
        eventActorGotoState(instigator, s_BreakLock, NAME_None);
        break;
    case DACT_Close:
        MyDoor->StayOpenTime = 1.0f;
        MyDoor->Close(EPawn);
        PostInteract(instigator);
        if (Level->bMultiplayerMap)
            return;
        break;
    case DACT_CloseSlide:
        MyDoor->MoveTime = MyDoor->DrawScale3D.X * MyDoor->DrawScale * 1.3f;
        MyDoor->GlideType = 1;
        eventActorGotoState(instigator, bCarry ? s_Carry : s_OpenDoor, s_SlideClose);
        break;
    case DACT_Pick: {
        AESwingingDoor *Swinging = (AESwingingDoor *)MyDoor;
        MyOpener = 0;
        AEPickLockSystem *LockSystem =
            (AEPickLockSystem *)EPC->GetHandledObject(EOBJTYPE_Lockpick,
                AEPickLockSystem::StaticClass());
        LockSystem->Init(EPC, Swinging, Swinging->PickLockSetting, 0);
        if (!bCarry) {
            eventActorGotoState(instigator, s_PickLock, NAME_None);
        } else {
            eventActorGotoState(instigator, s_Carry, s_DoPick);
            instigator->Interaction->InitInteract(instigator, 0);
        }
        break;
    }
    case DACT_Optic:
        MyOpener = 0;
        TargetParam = 0;
        OccFading = 1;
        eventActorGotoState(instigator, s_OpticCable, NAME_None);
        break;
    }
    AEInteractObject::InitInteract(instigator, actionIdx);
}

// AEDoorInteraction::Interact: overrides the function of AEInteractObject. The door moves.
void AEDoorInteraction::Interact(AController *instigator)
{
    FVector Direction(0, 0, 0);
    static FName s_Bash(L"Bash", FNAME_Intrinsic);
    switch (MyActionType) {
    case DACT_OpenSlide:
        if (!instigator->bIsPlayer)
            MyDoor->MoveTime *= 1.5f;
        MyDoor->StayOpenTime = 0;
    case DACT_Open:
        if (MyDoor->IsLocked((AEPawn *)instigator->Pawn) && instigator->bIsPlayer)
            break;
        if (!instigator->bIsPlayer)
            MyDoor->MoveTime *= 0.8f;
        MyDoor->eventTrigger(instigator->Pawn, instigator->Pawn, NAME_None);
        break;
    case DACT_Stealth:
        MyDoor->SetPhysics(PHYS_Trailer, 0, FVector(0, 0, 1), 0);
        MyDoor->eStatus = DST_Opening;
        MyDoor->PlayActorSound(MyDoor->OpeningStealthSound, 0, 0, 0, 0, 0);
        break;
    case DACT_Bash:
        MyDoor->MoveTime *= 0.3f;
        MyDoor->eventTrigger(instigator->Pawn, instigator->Pawn, s_Bash);
        UAudioSubsystem *Audio;
        if (instigator->bIsPlayer && (Audio = XLevel->Engine->Audio) != 0) {
            Audio->PlaySound(MyDoor, MyDoor->BashSound, 8, 0, 0, 70.0f, 0);
            AEBaseDoor *&Door = MyDoor;
            MyDoor->MakeNoise(GetNoiseRadius(70.0f), AI_HEAR_DOOR, Door->Location, instigator->Pawn,
                Direction, 0, 1);
        } else {
            MyDoor->PlayActorSound(MyDoor->BashSound, 0, 0, 0, 0, 0);
        }
        break;
    case DACT_Break:
        MyDoor->bBrokenLock = 1;
        MyDoor->Unlock();
        MyDoor->MoveTime *= 2.0f;
        MyDoor->eventTrigger(instigator->Pawn, instigator->Pawn, NAME_None);
        break;
    case DACT_CloseSlide:
        MyDoor->Close(0);
        break;
    }
    if (MyDoor->IsLocked((AEPawn *)instigator->Pawn))
        MyDoor->PlayActorSound(MyDoor->LockedSound, 0, 0, 0, 0, 0);
    AEInteractObject::Interact(instigator);
}

// AEDoorInteraction::PostInteract: overrides the function of AEInteractObject. A door that was
// opened slowly opens or closes the rest of the way.
void AEDoorInteraction::PostInteract(AController *instigator)
{
    AEPlayerController *EPC = 0;
    if (instigator->bIsPlayer)
        EPC = (AEPlayerController *)instigator;
    MyDoor->TurnHandle((AEPawn *)instigator->Pawn, 0);
    if (!MyDoor->IsLocked((AEPawn *)instigator->Pawn) && MyDoor->Usable) {
        MyDoor->MoveTime = ((AEBaseDoor *)MyDoor->GetClass()->Defaults.Data)->MoveTime;
        switch (MyActionType) {
        case DACT_Open:
            if (MyDoor->Physics != PHYS_Trailer)
                break;
        case DACT_Stealth: {
            static FName s_Interpolating(L"s_Interpolating", FNAME_Intrinsic);
            static FName s_Open(L"Open", FNAME_Intrinsic);
            static FName s_Close(L"Close", FNAME_Intrinsic);
            MyDoor->DontPlaySound = 1;
            eventActorGotoState(MyDoor, s_Interpolating, bStealthForceClose ? s_Close : s_Open);
            break;
        }
        }
    }
    static FName s_OpticCable(L"s_OpticCable", FNAME_Intrinsic);
    if (MyActionType == DACT_Optic || (EPC && EPC->GetStateName() == s_OpticCable))
        EPC->eventReturnFromInteraction();
    instigator->Interaction = 0;
    MyOpener = 0;
    if (!instigator->Pawn->bIsPlayerPawn && !MyDoor->bLockedToNPC)
        bLock = 0;
    AEInteractObject::PostInteract(instigator);
}

// AEDoorInteraction::SetInteractLocation: overrides the function of AEInteractObject. The character
// stands before the door and looks at it.
void AEDoorInteraction::SetInteractLocation(APawn *interactPawn)
{
    FCoords Coords = GMath.UnitCoords / Owner->Rotation;
    FLOAT Radius = interactPawn->bIsNPCPawn ? 35.0f : interactPawn->CollisionRadius;
    if (interactPawn->bIsNPCPawn)
        bLeftSide =
            MyDoor->GetLocationSide(
                ((AEAIController *)interactPawn->Controller)->vDoorSideLocation) == eSide_Front;
    if (!bLeftSide)
        Coords.YAxis = -Coords.YAxis;
    FVector MovePos = Owner->Location;
    MovePos -= Radius * 1.2f * Coords.YAxis;
    ((AEPawn *)interactPawn)->m_orientationEnd = Coords.YAxis.Rotation();
    MovePos -= Radius * 1.3f * Coords.XAxis;
    eventAdjustPawnPosition(interactPawn, MovePos);
}

// AEDoorInteraction::KeyEvent: overrides the function of AEInteractObject. The keys that work while
// the player opens the door slowly.
UBOOL AEDoorInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
    UBOOL bAuto)
{
    if (key == L"STEALTHOpen") {
        bStealthForceClose = 0;
    } else if (key == L"STEALTHClose") {
        bStealthForceClose = 1;
    } else if (key == L"STEALTHRelease") {
        static FName s_Interpolating(L"s_Interpolating", FNAME_Intrinsic);
        static FName s_Open(L"Open", FNAME_Intrinsic);
        eventActorGotoState(MyDoor, s_Interpolating, s_Open);
    } else if (key == L"Handle") {
        MyDoor->TurnHandle(MyOpener ? (AEPawn *)MyOpener->Pawn : 0, action == IST_Press);
    } else if (key == L"Interrupted") {
    }
    return 0;
}
