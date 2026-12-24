// npc_zone_interaction_methods.cpp -- AENpcZoneInteraction: seizing, questioning and releasing a character
#include "../../script/script_frame.h"
#include "../mission/speech_dispatcher.h"
#include "../pawn/echelon_pawn.h"
#include "npc_zone_interaction.h"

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
