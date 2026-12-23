// versus_uniaudio_volumes.cpp -- the volumes and other settings of the UNIAudio subsystem
#include "versus_uniaudio_subsystem.h"
#include "versus_core_math_functions.h"

// UUNIAudioSubsystem::GetViewport
UViewport *UUNIAudioSubsystem::GetViewport()
{
    return Viewport;
}

// UUNIAudioSubsystem::GetCurrentMusic
USound *UUNIAudioSubsystem::GetCurrentMusic()
{
    if (MusicSource != 0)
        return Device.Sources(MusicSource - 1).Sound;
    return 0;
}

// UUNIAudioSubsystem::GetSoundVolume
FLOAT UUNIAudioSubsystem::GetSoundVolume()
{
    if (MuteState == 0)
        return SoundVolume;
    return TargetSoundVolume;
}

// UUNIAudioSubsystem::IsEAXEnabled
UBOOL UUNIAudioSubsystem::IsEAXEnabled()
{
    return Device.EAX != 0;
}

// UUNIAudioSubsystem::GetVoiceVolume
FLOAT UUNIAudioSubsystem::GetVoiceVolume()
{
    return Device.VoiceVolume;
}

// UUNIAudioSubsystem::SetSoundVolume
void UUNIAudioSubsystem::SetSoundVolume(FLOAT Volume)
{
    TargetSoundVolume = SoundVolume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
}

// UUNIAudioSubsystem::GetMusicVolume
FLOAT UUNIAudioSubsystem::GetMusicVolume()
{
    if (MuteState == 0)
        return MusicVolume;
    return TargetMusicVolume;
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

// UUNIAudioSubsystem::GetAmbientVolume
FLOAT UUNIAudioSubsystem::GetAmbientVolume()
{
    return AmbientVolume;
}

// UUNIAudioSubsystem::SetAmbientVolume
void UUNIAudioSubsystem::SetAmbientVolume(FLOAT Volume)
{
    AmbientVolume = Clamp(Volume, MIN_VOLUME, MAX_VOLUME);
}

// UUNIAudioSubsystem::Mute
void UUNIAudioSubsystem::Mute()
{
    if (MuteState != MUTE_FadingIn) {
        MusicVolume = TargetMusicVolume;
        SoundVolume = MIN_VOLUME;
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).Flags & SOURCE_Music)
                Device.Sources(i).Volume = MusicVolume;
        }
        MuteState = MUTE_FadingIn;
    }
}

// UUNIAudioSubsystem::FadeOut
void UUNIAudioSubsystem::FadeOut()
{
    if (MuteState != MUTE_FadingOut)
        MuteState = MUTE_FadingOut;
}

// UUNIAudioSubsystem::SetVoiceChatterId
void UUNIAudioSubsystem::SetVoiceChatterId(BYTE Id)
{
    Device.ChatterId = Id;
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

// UUNIAudioSubsystem::SetSwitch: the surface that the next sound with a choice by surface takes.
void UUNIAudioSubsystem::SetSwitch(BYTE Surface)
{
    Device.ForcedSurface = Surface;
}

// UUNIAudioSubsystem::IsLowQualitySound
UBOOL UUNIAudioSubsystem::IsLowQualitySound()
{
    return LowQualitySound;
}
