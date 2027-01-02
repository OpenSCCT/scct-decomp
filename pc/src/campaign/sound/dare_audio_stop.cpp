// dare_audio_stop.cpp -- UDareAudioSubsystem: ends sounds
#include "forget_sound.h"

// UDareAudioSubsystem::StopSound: ends a sound of an actor and tells whether it played
UBOOL UDareAudioSubsystem::StopSound(AActor *Actor, USound *Sound, FLOAT FadeTime, INT FadeType)
{
    UBOOL bFound = 0;
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->Actor == Actor && Info->Sound == Sound) {
            if (Info->Slot != SLOT_SFX && Info->Slot != SLOT_Voice && Info->Slot != SLOT_Barks
                && Info->Slot != SLOT_BarksSync)
                StopEventWithFade(Info->Id, FadeTime, (SND_tdeFadeType)FadeType);
            else
                DPSP_StopEvent(Info->Id, FadeTime, (SND_tdeFadeType)FadeType);
            bFound = 1;
            ForgetSound(Info);
            break;
        }
    }
    return bFound;
}

// UDareAudioSubsystem::StopSoundWith: ends the sound that the other machine knows by this number. The name is invented.
UBOOL UDareAudioSubsystem::StopSoundWith(INT Number, FLOAT FadeTime, INT FadeType)
{
    UBOOL bFound = 0;
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->unk_30 == Number) {
            if (Info->Slot != SLOT_BarksSync) {
                if (Info->Slot != SLOT_SFX && Info->Slot != SLOT_Voice && Info->Slot != SLOT_Barks)
                    StopEventWithFade(Info->Id, FadeTime, (SND_tdeFadeType)FadeType);
                else
                    DPSP_StopEvent(Info->Id, FadeTime, (SND_tdeFadeType)FadeType);
            }
            bFound = 1;
            ForgetSound(Info);
            break;
        }
    }
    return bFound;
}

// UDareAudioSubsystem::StopAllVoicesActor: ends the speech of an actor, and its barks when asked
UBOOL UDareAudioSubsystem::StopAllVoicesActor(AActor *Actor, UBOOL bBarks)
{
    UBOOL bFound = 0;
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->Actor == Actor
            && (Info->Slot == SLOT_Voice || Info->Slot == SLOT_VoiceHQ
                || (bBarks && (Info->Slot == SLOT_Barks || Info->Slot == SLOT_BarksSync)))) {
            if (Info->Slot == SLOT_VoiceHQ)
                StopEventNow(Info->Id);
            else
                DPSP_StopEvent(Info->Id, 0.0f, (SND_tdeFadeType)0);
            ForgetSound(Info);
            i--;
            bFound = 1;
        }
    }
    return bFound;
}

// UDareAudioSubsystem::StopAllSoundsType: ends all sounds of a slot
void UDareAudioSubsystem::StopAllSoundsType(BYTE Type)
{
    for (INT i = 0; i < Sounds.Num(); i++) {
        FDareSoundInfo *Info = Sounds(i);
        if (Info->Slot == Type) {
            if (Type != SLOT_SFX && Type != SLOT_Voice && Type != SLOT_Barks && Type != SLOT_BarksSync)
                StopEventNow(Info->Id);
            else
                DPSP_StopEvent(Info->Id, 0.0f, (SND_tdeFadeType)0);
            ForgetSound(Info);
            i--;
        }
    }
}

// UDareAudioSubsystem::AddMaskingFadeOut: an actor masks others a while longer
void UDareAudioSubsystem::AddMaskingFadeOut(AActor *Actor)
{
    FMaskingFade *Fade = new FMaskingFade;
    Fade->Actor = Actor;
    Fade->dbValue = GetdBValueFromIntensity(Actor->MaskingIntensity);
    Fade->StartTime = EngineSeconds();
    MaskingFades.AddItem(Fade);
}
