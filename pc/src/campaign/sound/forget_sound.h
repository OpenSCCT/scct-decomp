// forget_sound.h -- UDareAudioSubsystem::ForgetSound, which each function that ends sounds has in line
#ifndef CAMPAIGN_SOUND_FORGET_SOUND_H
#define CAMPAIGN_SOUND_FORGET_SOUND_H

#include "dare_audio_subsystem.h"

// UDareAudioSubsystem::ForgetSound: takes a sound off the list. One that masked others does so a while longer. The name
// is invented.
__forceinline void UDareAudioSubsystem::ForgetSound(FDareSoundInfo *&Info)
{
    Sounds.RemoveItem(Info);
    if (Info->bCounted)
        CountedSounds--;
    if (Info->bMasking && !IsDestroyed(Info->Actor, 0) && Info->Actor->MaskingFadeOut != 0.0f) {
        FMaskingFade *Fade = new FMaskingFade;
        Fade->Actor = Info->Actor;
        Fade->dbValue = Info->dbValue;
        Fade->StartTime = EngineSeconds();
        MaskingFades.AddItem(Fade);
    }
    delete Info;
}

#endif // CAMPAIGN_SOUND_FORGET_SOUND_H
