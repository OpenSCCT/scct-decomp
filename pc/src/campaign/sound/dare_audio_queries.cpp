// dare_audio_queries.cpp -- UDareAudioSubsystem: questions about the sounds that play
#include "../object/class.h"
#include "../game/ai/pattern.h"
#include "../game/pawn/echelon_pawn.h"
#include "dare_audio_subsystem.h"

// UDareAudioSubsystem::GetFadedMasking: how loud a sound masks others, while it fades in less than its value. The name
// is invented.
FLOAT UDareAudioSubsystem::GetFadedMasking(FDareSoundInfo *Info)
{
    FLOAT Elapsed = EngineSeconds() - Info->StartTime;
    AActor *Actor = Info->Actor;
    if (Actor->MaskingFadeIn != 0.0f && Elapsed < Actor->MaskingFadeIn)
        return Info->dbValue * (Elapsed / Actor->MaskingFadeIn);
    return Info->dbValue;
}

// UDareAudioSubsystem::IsDestroyed: whether an actor that still sounds went away. The name is invented.
UBOOL UDareAudioSubsystem::IsDestroyed(AActor *Actor, INT *Index)
{
    for (INT i = 0; i < DestroyedActors.Num(); i++) {
        if (DestroyedActors(i)->Actor == Actor) {
            if (Index)
                *Index = i;
            return 1;
        }
    }
    return 0;
}

// UDareAudioSubsystem::ChangeSoundVolume: fades the sounds of an actor to another volume
void UDareAudioSubsystem::ChangeSoundVolume(AActor *Actor, FLOAT Volume, FLOAT FadeTime, INT FadeType)
{
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->Actor == Actor) {
            BYTE Slot = Info->Slot;
            if (Slot == SLOT_SFX)
                DPSP_SetObjectVolume(Info->Actor, EffectType, Volume, FadeTime, (SND_tdeFadeType)FadeType);
            else if (Slot == SLOT_SFXNoOcc)
                FadeVolumeOfObject(Info->Actor, UnoccludedType, Volume, FadeTime, (SND_tdeFadeType)FadeType);
            else if (Slot == SLOT_Music)
                FadeVolumeOfObject(Info->Actor, MusicType, Volume, FadeTime, (SND_tdeFadeType)FadeType);
            else if (Slot == SLOT_Ambient || Slot == SLOT_Interface)
                FadeVolumeOfObject(Info->Actor, AmbientType, Volume, FadeTime, (SND_tdeFadeType)FadeType);
            else if (Slot == SLOT_Voice || Slot == SLOT_Barks || Slot == SLOT_BarksSync)
                DPSP_SetObjectVolume(Info->Actor, VoiceType, Volume, FadeTime, (SND_tdeFadeType)FadeType);
            else if (Slot == SLOT_VoiceHQ)
                FadeVolumeOfObject(Info->Actor, ClearVoiceType, Volume, FadeTime, (SND_tdeFadeType)FadeType);
            else if (Slot == SLOT_40Amb)
                FadeVolumeOfObject(Info->Actor, HumType, Volume, FadeTime, (SND_tdeFadeType)FadeType);
            return;
        }
    }
}

// UDareAudioSubsystem::IsPlayingAnyActor: whether any actor makes this sound
UBOOL UDareAudioSubsystem::IsPlayingAnyActor(USound *Sound)
{
    for (INT i = 0; i < Sounds.Num(); i++) {
        if (Sounds(i)->Sound == Sound)
            return 1;
    }
    return 0;
}

// UDareAudioSubsystem::IsAnotherActorSpeaking: whether someone else than this actor speaks. The name is invented.
UBOOL UDareAudioSubsystem::IsAnotherActorSpeaking(AActor *Actor)
{
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->Actor != Actor && (Info->Slot == SLOT_Voice || Info->Slot == SLOT_VoiceHQ))
            return 1;
    }
    return 0;
}

// UDareAudioSubsystem::IsSpeaking: whether an actor speaks or barks. The name is invented.
UBOOL UDareAudioSubsystem::IsSpeaking(AActor *Actor)
{
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->Actor == Actor
            && (Info->Slot == SLOT_Voice || Info->Slot == SLOT_VoiceHQ || Info->Slot == SLOT_Barks
                || Info->Slot == SLOT_BarksSync))
            return 1;
    }
    return 0;
}

// UDareAudioSubsystem::GetSoundPosition: how long a sound of an actor has played
FLOAT UDareAudioSubsystem::GetSoundPosition(AActor *Actor, USound *Sound)
{
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->Actor == Actor && Info->Sound == Sound) {
            if (Info->Slot == SLOT_Voice || Info->Slot == SLOT_SFX)
                return DPSP_GetPlayingTime(Info->Id);
            return GetPlayingTime(Info->Id);
        }
    }
    return 0.0f;
}

// UDareAudioSubsystem::CheckForConversationInterruption: the speaker of the first conversation reacts when that one may
// be interrupted
void UDareAudioSubsystem::CheckForConversationInterruption(BYTE bStress)
{
    if (!bOnline && Conversations.Num() && Conversations(0).Type == 1
        && ((AEPattern *)Conversations(0).Owner)->InterruptConversation()) {
        bStress ? ((AEPawn *)((AEPattern *)Conversations(0).Owner)->Members[0]->Pawn)->eventPlayCommBarks(2)
                : ((AEPawn *)((AEPattern *)Conversations(0).Owner)->Members[0]->Pawn)->eventPlayCommBarks(1);

    }
}

// UDareAudioSubsystem::CheckForConversationContinuation: lets the first conversation go on
void UDareAudioSubsystem::CheckForConversationContinuation()
{
    if (!bOnline && Conversations.Num() && Conversations(0).Type == 1)
        ((AEPattern *)Conversations(0).Owner)->AllowSpeech();
}

// UDareAudioSubsystem::IsAConversationPlaying: whether a conversation of someone else is the current one
UBOOL UDareAudioSubsystem::IsAConversationPlaying(AActor *Actor)
{
    if (Conversations.Num() && Conversations(0).Owner != Actor)
        return 1;
    return 0;
}
