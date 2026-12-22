// versus_sound_device_voice_volume.cpp -- the voice volume of the sound device
#include "versus_uniaudio_subsystem.h"

// The voice capture and mixing object, declared in full in versus_ds_audio_voice.h.
class FVoiceChat {
public:
    void SetVolume(FLOAT Volume);           // RVA 0x20a1e0
};

// The voice part of the sound device.
class FSoundDeviceVoice : public FSoundDevice {
public:
    void SetVoiceVolume(FLOAT Volume);
};

// FSoundDevice::SetVoiceVolume
void FSoundDeviceVoice::SetVoiceVolume(FLOAT Volume)
{
    if (Volume < MIN_VOLUME)
        Volume = MIN_VOLUME;
    else if (Volume > MAX_VOLUME)
        Volume = MAX_VOLUME;
    VoiceVolume = Volume;
    if (Voice)
        Voice->SetVolume(Volume);
}
