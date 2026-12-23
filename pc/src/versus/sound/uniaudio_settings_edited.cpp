// uniaudio_settings_edited.cpp -- holding the volume settings to their ranges
#include "uniaudio_playback.h"
#include "../math/core_math_functions.h"

// UUNIAudioSubsystem::VirtualSlot16, called after a property was edited
void UUNIAudioSubsystem::PostEditChange()
{
    SoundVolume = Clamp(SoundVolume, 0.f, MAX_VOLUME);
    AmbientVolume = Clamp(AmbientVolume, 0.f, MAX_VOLUME);
    MusicVolume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
    UpdateMusicVolume();
}

// Scaffolding for the link, not part of the unit.
void Driver_SettingsEdited(UUNIAudioSubsystem *Audio)
{
    Audio->UUNIAudioSubsystem::PostEditChange();
    Audio->UUNIAudioSubsystem::PostEditChange();
}
