// versus_uniaudio_music_volume.cpp -- the UNIAudio subsystem's music volume, applied at once
#include "versus_uniaudio_subsystem.h"
#include "versus_core_math_functions.h"

extern "C" double log(double Value);

// FSoundDevice::SetVolume, which the link inlined into the function below. The copy that other
// callers use is in versus_uniaudio_device.cpp.
inline void FSoundDevice::SetVolume(FSoundSource *Source, FLOAT Volume)
{
    IDirectSoundBuffer *Buffer = Source->Buffer;
    INT Level = (INT)(868.589f * log(Volume));
    if (Level < DSBVOLUME_MIN)
        Level = DSBVOLUME_MIN;
    else if (Level > DSBVOLUME_MAX)
        Level = DSBVOLUME_MAX;
    Buffer->SetVolume(Level);
}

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
