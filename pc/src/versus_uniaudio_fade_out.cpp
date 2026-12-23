// versus_uniaudio_fade_out.cpp -- fading every sound out and stopping it, before a level change
#include "versus_uniaudio_packages.h"
#include "versus_core_math_functions.h"
#include "versus_app_memzero.h"

extern "C" double log(double Value);
extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);

// FAKEMATCH: the original is FSoundDevice::SetVolume, which the link inlined into the function
// below. The recorded copy that other callers use is linked in too, so this one needs a name.
inline void SetSourceVolume(FSoundSource *Source, FLOAT Volume)
{
    IDirectSoundBuffer *Buffer = Source->Buffer;
    INT Level = (INT)(868.589f * log(Volume));
    if (Level < DSBVOLUME_MIN)
        Level = DSBVOLUME_MIN;
    else if (Level > DSBVOLUME_MAX)
        Level = DSBVOLUME_MAX;
    Buffer->SetVolume(Level);
}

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
                    SetSourceVolume(&Device.Sources(i), MusicVolume);
                else
                    SetSourceVolume(&Device.Sources(i),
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
