// dare_audio_language.cpp -- UDareAudioSubsystem: the language of the voices, the room effect and a random number
#include "../actor/pawns.h"
#include "dare_audio_subsystem.h"

// UDareAudioSubsystem::GetVoiceLanguage: the language of the game, or that of the original voices. The name is invented.
const TCHAR *UDareAudioSubsystem::GetVoiceLanguage()
{
    if (bOriginalVoices)
        return GOriginalLanguage;
    return UObject::GetLanguage();
}

// UDareAudioSubsystem::VirtualSlot91
void UDareAudioSubsystem::VirtualSlot91(INT Option1, INT Option2)
{
    if (!Option2)
        unk_12c = Option1;
}

// UDareAudioSubsystem::SetReverbEffect: the room around the player gets another sound
void UDareAudioSubsystem::SetReverbEffect(INT Effect, AActor *Actor)
{
    if (Player && (!Actor->bIsPlayerPawn || Actor == Player->Pawn)) {
        if (!bSplitScreen)
            CurrentReverb = Effect;
        else
            CurrentReverb = 2;
        StartTheme((void *)CurrentReverb);

    }
}

// GetRandomChoice: a number from 0 to 6, the first one twice as often. The name is invented.
INT GetRandomChoice()
{
    INT Choice = appRand() * 8 / 0x8000;
    if (Choice > 0)
        Choice--;
    return Choice;
}
