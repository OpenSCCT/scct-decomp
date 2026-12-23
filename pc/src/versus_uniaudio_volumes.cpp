// versus_uniaudio_volumes.cpp -- the volume settings of the Versus UNIAudio subsystem
#include "versus_uniaudio_subsystem.h"
#include "versus_core_math_functions.h"


// UUNIAudioSubsystem::SetSoundVolume
void UUNIAudioSubsystem::SetSoundVolume(FLOAT Volume)
{
    TargetSoundVolume = SoundVolume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
}

// UUNIAudioSubsystem::SetMusicVolume
void UUNIAudioSubsystem::SetMusicVolume(FLOAT Volume)
{
    MusicVolume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
    if (CurrentMusic && MusicVolume > 0.f)
        PlayMusic(CurrentMusic, 0.f);
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).Flags & SOURCE_Music)
            Device.Sources(i).Volume = MusicVolume;
    }
    TargetMusicVolume = MusicVolume;
}

// UUNIAudioSubsystem::SetAmbientVolume
void UUNIAudioSubsystem::SetAmbientVolume(FLOAT Volume)
{
    AmbientVolume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
}

// UUNIAudioSubsystem::Mute
void UUNIAudioSubsystem::Mute()
{
    if (MuteState != 1) {
        MusicVolume = TargetMusicVolume;
        SoundVolume = MIN_VOLUME;
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).Flags & SOURCE_Music)
                Device.Sources(i).Volume = MusicVolume;
        }
        MuteState = 1;
    }
}

// UUNIAudioSubsystem::IsVoiceChatter
UBOOL UUNIAudioSubsystem::IsVoiceChatter(BYTE Id)
{
    for (INT i = 0; i < Device.Chatters.Num(); i++) {
        if (Device.Chatters(i).ChatterId == Id)
            return Device.Chatters(i).bOpen;
    }
    return 0;
}
