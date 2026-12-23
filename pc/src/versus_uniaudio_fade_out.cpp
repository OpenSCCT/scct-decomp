// versus_uniaudio_fade_out.cpp -- fading every sound out and stopping it, before a level change
#include "versus_uniaudio_packages.h"
#include "versus_core_math_functions.h"
#include "versus_app_memzero.h"

extern "C" double log(double Value);
extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);

#include "versus_sound_device_source_levels.inl"

// UUNIAudioSubsystem::FadeOutAndStop
void UUNIAudioSubsystem::FadeOutAndStop()
{
    FLOAT StartSoundVolume = SoundVolume;
    FLOAT StartMusicVolume = MusicVolume;
    while (SoundVolume > MIN_VOLUME || MusicVolume > MIN_VOLUME) {
        SoundVolume = (SoundVolume / StartSoundVolume - 0.02) * StartSoundVolume;
        SoundVolume = Clamp(SoundVolume, MIN_VOLUME, MAX_VOLUME);
        MusicVolume = (MusicVolume / StartMusicVolume - 0.02) * StartMusicVolume;
        MusicVolume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).SlotId) {
                if (Device.Sources(i).Flags & SOURCE_Music)
                    Device.SetVolume(&Device.Sources(i), MusicVolume);
                else
                    Device.SetVolume(&Device.Sources(i),
                                     Clamp(Device.Sources(i).Volume * SoundVolume
                                           / StartSoundVolume, MIN_VOLUME, MAX_VOLUME));
            }
        }
        Sleep(10);
    }
    SoundVolume = TargetSoundVolume;
    MusicVolume = TargetMusicVolume;
    appMemzero(&ListenerRegion, sizeof(ListenerRegion));
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).unk_5c)
            StopSource(i);
    }
    MusicSource = 0;
    while (Device.HasBusyStreams()) {
        Device.CloseUnusedStreams();
        Sleep(10);
    }
    GSoundPackageFiles.UnloadPackages();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Object);
void Driver_FadeOut(UUNIAudioSubsystem *Audio)
{
    Escape(&GMalloc);
    Escape(&GSoundPackageFiles);
    Audio->UUNIAudioSubsystem::FadeOutAndStop();
    Audio->UUNIAudioSubsystem::FadeOutAndStop();
}
