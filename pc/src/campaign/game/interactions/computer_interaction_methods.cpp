// computer_interaction_methods.cpp -- AEComputerInteraction: the player boots, uses, hacks or shuts
// down a computer
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../core/app_text.h"
#include "../../level/check_result.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/computer_system.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "computer_interaction.h"

// AEComputerInteraction::IsAvailable: overrides the function of AEInteractObject. The player stands
// before the screen, and nothing is between them.
UBOOL AEComputerInteraction::IsAvailable()
{
    if (InteractionPlayerController
            && ((AEPlayerController *)InteractionPlayerController)->bStripped)
        return 0;
    if (!Computer->bAlwaysInteractive) {
        if (InteractionPlayerController->Pawn->Location.Z - Location.Z > 20.0f)
            return 0;
        FVector Direction = InteractionPlayerController->Pawn->Location;
        Direction.Z = Location.Z;
        Direction = (Direction - Location).SafeNormal();
        FVector Facing = Rotation.Vector();
        if ((Facing | Direction) < 0.3f)
            return 0;
    } else if (Computer->Base) {
        return 0;
    }
    FVector HitLocation, HitNormal;
    AActor *HitActor = TraceCheck(HitLocation, HitNormal,
        InteractionPlayerController->Pawn->Location,
        FVector(Location.X, Location.Y, Location.Z + 10.0f), GDefaultVector, 0, 3, 1, 0, 0);
    if (HitActor && HitActor != InteractionPlayerController->Pawn) {
        FVector Side(Location.X, Location.Y, Location.Z + 10.0f);
        HitActor = TraceCheck(HitLocation, HitNormal, InteractionPlayerController->Pawn->ToWorld(
            InteractionPlayerController->Pawn->CollisionHeight * 0.7f * FVector(0, 0, 1)), Side,
                GDefaultVector, 0, 3, 1, 0, 0);
        if (HitActor && HitActor != InteractionPlayerController->Pawn)
            return 0;
    }
    return 1;
}

// AEComputerInteraction::PostInteract: overrides the function of AEInteractObject.
void AEComputerInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    instigator->Interaction = 0;
    if (EPC)
        EPC->eventReturnFromInteraction();
    EPC = 0;
}

// AEComputerInteraction::SetInteractLocation: overrides the function of AEInteractObject. The
// player stands before the computer and looks at it. He stands further off with a hostage.
void AEComputerInteraction::SetInteractLocation(APawn *interactPawn)
{
    AEPawn *InteractEPawn = (AEPawn *)interactPawn;
    FCoords Coords = GMath.UnitCoords / Rotation;
    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    static FName s_Computer(L"s_Computer", FNAME_Intrinsic);
    FVector MovePos = Location;
    MovePos += Coords.XAxis * 30.0f;
    if (InteractEPawn->Controller->GetStateName() == s_Computer) {
        FLOAT Distance = InteractEPawn->CollisionRadius * 0.9f;
        MovePos += Coords.XAxis * Distance;
    } else if (InteractEPawn->Controller->GetStateName() == s_Grab) {
        FLOAT Distance = InteractEPawn->CollisionRadius * 1.7f;
        MovePos += Coords.XAxis * Distance;
        MovePos -= Coords.YAxis * 10.0f;
    }
    MovePos.Z = InteractEPawn->Location.Z;
    InteractEPawn->m_locationStart = InteractEPawn->Location;
    InteractEPawn->m_orientationStart = InteractEPawn->Rotation;
    InteractEPawn->m_locationEnd = MovePos;
    InteractEPawn->m_orientationEnd = (-Coords.XAxis).Rotation();
    if (Computer && Computer->bAlwaysInteractive) {
        InteractEPawn->m_locationEnd = InteractEPawn->Location;
        InteractEPawn->m_orientationEnd = (Computer->Location - InteractEPawn->Location).Rotation();
    }
}

// AEComputerInteraction::PostBeginPlay: overrides the function of AEInteractObject. The interaction
// surrounds the keyboard.
void AEComputerInteraction::PostBeginPlay()
{
    AEInteractObject::PostBeginPlay();
    Computer = Cast<AEComputerSystem>(Owner);
    if (Computer->keyboard) {
        SetCollisionSize(Computer->keyboard->CollisionRadius + 50.0f,
            Computer->keyboard->CollisionHeight + 50.0f, 0);
        SetBase(Computer->keyboard);
        SetRelativeLocation(GDefaultVector);
        SetRelativeRotation(FRotator(0, 0, 0));
    }
}

// AEComputerInteraction::InitInteract: overrides the function of AEInteractObject. Action 99 hacks
// the computer.
void AEComputerInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    static FName s_EEV(L"s_EEV", FNAME_Intrinsic);
    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    static FName s_ComputerLabel(L"Computer", FNAME_Intrinsic);
    static FName s_Keyboard(L"s_keyboard", FNAME_Intrinsic);
    static FName s_Computer(L"s_Computer", FNAME_Intrinsic);
    FName StateName = instigator->GetStateName();
    if (instigator->bIsPlayer) {
        EPC = (AEPlayerController *)instigator;
        if (EPC->EPawn->Health <= 0.0f)
            return;
    }
    if (actionIdx == 99 && instigator->bIsPlayer) {
        ((AEchelonLevelInfo *)Level)->GetHackingInstance((AEPlayerController *)instigator, Computer,
            StateName == s_EEV);
        return;
    }
    AEInteractObject::InitInteract(instigator, actionIdx);
    instigator->Interaction = this;
    MyActionType = actionIdx;
    if (StateName == s_Grab) {
        eventActorGotoState(instigator, s_Grab, s_ComputerLabel);
    } else if (StateName != s_EEV && StateName != s_Computer) {
        switch (actionIdx) {
        case COMPACT_Boot:
        case COMPACT_Shutdown:
            EPC->JumpLabel = s_ComputerLabel;
            EPC->m_Elongation = 0.2f;
            eventActorGotoState(instigator, s_Keyboard, NAME_None);
            break;
        case COMPACT_Use:
            EPC->bInProMove = !Computer->bNoKbrdAnimation
                && (Computer->bIsLaptop || Computer->keyboard);
            eventActorGotoState(instigator, s_Computer, NAME_None);
            break;
        }
    } else {
        MyActionType = COMPACT_Use;
        Interact(instigator);
        EPC->VirtualSlot184(8, 1, (INT)Computer);
    }
}

// AEComputerInteraction::Interact: overrides the function of AEInteractObject.
void AEComputerInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    static FName s_TurnComputerOn(L"TurnComputerOn", FNAME_Intrinsic);
    static FName s_TurnComputerOff(L"TurnComputerOff", FNAME_Intrinsic);
    static FName s_Deactivate(L"Deactivate", FNAME_Intrinsic);
    switch (MyActionType) {
    case COMPACT_Boot:
        if (Computer)
            Computer->eventTrigger(this, instigator->Pawn, s_TurnComputerOn);
        break;
    case COMPACT_Shutdown:
        if (Computer)
            Computer->eventTrigger(this, instigator->Pawn, s_TurnComputerOff);
        break;
    case COMPACT_Use:
        if (Computer)
            Computer->eventTrigger(this, instigator->Pawn, s_Deactivate);
        break;
    }
}

// AEComputerInteraction::KeyEvent: overrides the function of AEInteractObject.
UBOOL AEComputerInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta,
    INT iKey, UBOOL bAuto)
{
    if (key == L"Change")
        EPC->VirtualSlot184(8, 1, (INT)Computer);
    return 0;
}

// AEComputerInteraction::GetDescription: overrides the function of AEInteractObject.
void AEComputerInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    static FName s_Off(L"s_Off", FNAME_Intrinsic);
    static FName s_Boot(L"s_Boot", FNAME_Intrinsic);
    static FName s_Malfunctioning(L"s_Malfunctioning", FNAME_Intrinsic);
    FName StateName = Computer->GetStateName();
    if (StateName == s_Off) {
        AddAction(actions, Localize(L"Interaction", L"ComputerBoot", L"Localization\\HUD", 0, 0, 1),
            COMPACT_Boot);
        return;
    }
    if (StateName != s_Boot && StateName != s_Malfunctioning)
        AddAction(actions, Localize(L"Interaction", L"Computer", L"Localization\\HUD", 0, 0, 1),
            COMPACT_Use);
    if (!Computer->bNoShutDown)
        AddAction(actions, Localize(L"Interaction", L"ComputerShut", L"Localization\\HUD", 0, 0, 1),
            COMPACT_Shutdown);
}
