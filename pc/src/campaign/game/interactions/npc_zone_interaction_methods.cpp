// npc_zone_interaction_methods.cpp -- AENpcZoneInteraction: seizing, questioning and releasing a
// character
#include <math.h>
#include "../../actor/level_infos.h"
#include "../../core/app_text.h"
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../ai/ai_controller.h"
#include "../mission/speech_dispatcher.h"
#include "../ai/pattern.h"
#include "../pawn/ai_pawn.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "npc_zone_interaction.h"

// AENpcZoneInteraction::GetDescription: overrides the function of AEInteractObject.
void AENpcZoneInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    static FName s_Grabbed(L"s_Grabbed", FNAME_Intrinsic);
    switch (eInteractionState) {
    case eNpcInt_ReadyToGrab:
        AddAction(actions, Localize(L"Interaction", L"NpcZone1", L"Localization\\HUD", 0, 0, 1));
        break;
    case eNpcInt_ReadyToTalk:
        if (npc->Controller->GetStateName() == s_Grabbed)
            AddAction(actions, Localize(L"Interaction", L"NpcZone2", L"Localization\\HUD", 0, 0,
                1));
        else
            AddAction(actions, Localize(L"Interaction", L"NpcZone3", L"Localization\\HUD", 0, 0,
                1));
        break;
    case eNpcInt_Talking:
        AddAction(actions, Localize(L"Interaction", L"NpcZone5", L"Localization\\HUD", 0, 0, 1));
        break;
    case eNpcInt_Inert:
        AddAction(actions, Localize(L"Interaction", L"NpcZone6", L"Localization\\HUD", 0, 0, 1));
        break;
    }
}

// AENpcZoneInteraction::HasSpeech: whether the character has something to say.
// The C++ block of the script class declares it.
UBOOL AENpcZoneInteraction::HasSpeech(const eSpeechType &type) const
{
    if (Speech)
        return 1;
    if (!npc->SpeechDispatcher)
        return 0;
    return npc->SpeechDispatcher->SpeechAvailable(type);
}

// AENpcZoneInteraction::execHasSpeech: script native. Whether the character has something to say.
void AENpcZoneInteraction::execHasSpeech(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(UBOOL *)Result = HasSpeech(eSPEECH_Both);
}

// AENpcZoneInteraction::execEnteredState: script native. The interaction has entered a state.
void AENpcZoneInteraction::execEnteredState(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(NewState);
    P_FINISH;

    EnteredState((eNpcInteractionState)NewState);
}

// AENpcZoneInteraction::execRelease: script native. The player lets the character go.
void AENpcZoneInteraction::execRelease(FFrame &Stack, void *const Result)
{
    P_FINISH;

    SetCollision(1);
    eventActorGotoState(this, GetValidState(1), NAME_None);
}

// AENpcZoneInteraction::execNpcGrabbed: script native. The player has seized the character. One
// that can speak begins to.
void AENpcZoneInteraction::execNpcGrabbed(FFrame &Stack, void *const Result)
{
    P_FINISH;

    static FName SpeechState(L"s_NpcSpeechInteraction", FNAME_Intrinsic);
    if (HasSpeech(eSPEECH_Interrogation))
        eventActorGotoState(this, SpeechState, NAME_None);
}

// AENpcZoneInteraction::execSpeechEnded: script native. The character has nothing more to say.
void AENpcZoneInteraction::execSpeechEnded(FFrame &Stack, void *const Result)
{
    P_FINISH;

    Speech = 0;
    if (eInteractionState != 4)
        GotoState(GetValidState());
}

// AENpcZoneInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player
// stands where the other character is and looks at its side.
void AENpcZoneInteraction::SetInteractLocation(APawn *interactPawn)
{
    FVector MovePos = npc->Location;
    FRotator Direction = npc->Rotation;
    eventAdjustPawnPosition(interactPawn, MovePos);
    ((AEPawn *)interactPawn)->m_orientationEnd.Yaw = Direction.Yaw + 16000;
    ((AEPawn *)interactPawn)->m_orientationEnd.Pitch = 0;
    ((AEPawn *)interactPawn)->m_orientationEnd.Roll = 0;
}

// AENpcZoneInteraction::PostBeginPlay: overrides the function of AEInteractObject.
void AENpcZoneInteraction::PostBeginPlay()
{
    AEInteractObject::PostBeginPlay();
    npc = Cast<AEPawn>(Owner);
    InitialState = GetValidState();
}

// AENpcZoneInteraction::Interact: overrides the function of AEInteractObject. The other player
// wakes the character.
void AENpcZoneInteraction::Interact(AController *instigator)
{
    if (eInteractionState == eNpcInt_Disabled && !instigator->bIsPlayer)
        ((AEAIController *)npc->Controller)->eventRevive(instigator->Pawn);
}

// AENpcZoneInteraction::PostInteract: overrides the function of AEInteractObject.
void AENpcZoneInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    switch (eInteractionState) {
    case eNpcInt_Talking:
        RefreshState();
        break;
    }
}

// AENpcZoneInteraction::RefreshState: goes to the state that suits the character now.
// The C++ block of the script class declares it.
void AENpcZoneInteraction::RefreshState()
{
    if (eInteractionState != eNpcInt_Inert)
        GotoState(GetValidState());
}

// AENpcZoneInteraction::GetValidState: the state that suits the character now. The C++ block of the
// script class declares it.
FName AENpcZoneInteraction::GetValidState(const UBOOL &bByPassGrabCheck) const
{
    static FName s_NpcGrabInteraction(L"s_NpcGrabInteraction", FNAME_Intrinsic);
    static FName s_NpcSpeechInteraction(L"s_NpcSpeechInteraction", FNAME_Intrinsic);
    static FName s_Disabled(L"s_Disabled", FNAME_Intrinsic);
    static FName s_Grabbed(L"s_Grabbed", FNAME_Intrinsic);
    UBOOL bGrabbed = npc->GetStateName() == s_Grabbed;
    if (!bGrabbed && HasSpeech(eSPEECH_Conversation))
        return s_NpcSpeechInteraction;
    if (!bByPassGrabCheck && bGrabbed) {
        if (HasSpeech(eSPEECH_Interrogation))
            return s_NpcSpeechInteraction;
        return s_Disabled;
    }
    return s_NpcGrabInteraction;
}

// AENpcZoneInteraction::SetStandingSize: surrounds the standing character. The C++ block of the
// script class declares it.
void AENpcZoneInteraction::SetStandingSize()
{
    SetCollision(1);
    SetBase(0);
    SetLocation(npc->Location);
    SetCollisionSize(npc->CollisionRadius + 30.0f, npc->CollisionHeight * 0.6f, 0);
    SetBase(Owner);
}
