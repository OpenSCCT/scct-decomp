// versus_uniaudio_settings_edited.cpp -- holding the volume settings to their ranges
#include "versus_uniaudio_playback.h"
#include "versus_core_math_functions.h"

// UUNIAudioSubsystem::VirtualSlot16, called after a property was edited
void UUNIAudioSubsystem::VirtualSlot16()
{
    SoundVolume = Clamp(SoundVolume, 0.f, MAX_VOLUME);
    AmbientVolume = Clamp(AmbientVolume, 0.f, MAX_VOLUME);
    MusicVolume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
    UpdateMusicVolume();
}

// Scaffolding for the link, not part of the unit.
void Driver_SettingsEdited(UUNIAudioSubsystem *Audio)
{
    Audio->UUNIAudioSubsystem::VirtualSlot16();
    Audio->UUNIAudioSubsystem::VirtualSlot16();
}
