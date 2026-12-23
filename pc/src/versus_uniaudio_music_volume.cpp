// versus_uniaudio_music_volume.cpp -- the UNIAudio subsystem's music volume, applied at once
#include "versus_uniaudio_subsystem.h"
#include "versus_core_math_functions.h"

extern "C" double log(double Value);

#include "versus_sound_device_source_levels.inl"

// UUNIAudioSubsystem::UpdateMusicVolume
void UUNIAudioSubsystem::UpdateMusicVolume()
{
    if (CurrentMusic && MusicVolume > 0.f)
        PlayMusic(CurrentMusic, 0.f);
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).Flags & SOURCE_Music) {
            Device.Sources(i).Volume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
            Device.SetVolume(&Device.Sources(i), Device.Sources(i).Volume);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_MusicVolume(UUNIAudioSubsystem *Audio)
{
    Audio->UpdateMusicVolume();
    Audio->UpdateMusicVolume();
}
