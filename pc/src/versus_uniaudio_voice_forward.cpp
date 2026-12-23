// versus_uniaudio_voice_forward.cpp -- voice requests the audio subsystem hands to its device
//
// The device's voice part carries the name its functions are recorded under.

#include "versus_build.h"
#include "unreal_types.h"

class FSoundDeviceVoice {
public:
    void LeaveVoiceChat();              // 0x20d6c0
    void SetVoiceVolume(FLOAT Volume);  // 0x20d860

    BYTE unk_0[0x60];
};

class UUNIAudioSubsystem {
public:
    virtual void LeaveVoiceChat();
    virtual void SetVoiceVolume(FLOAT Volume);

    BYTE unk_4[0x100 - 0x4];
    FSoundDeviceVoice Device;           // +0x100
};

// 0x207580: UUNIAudioSubsystem::SetVoiceVolume
void UUNIAudioSubsystem::SetVoiceVolume(FLOAT Volume)
{
    Device.SetVoiceVolume(Volume);
}

// 0x207b50: UUNIAudioSubsystem::LeaveVoiceChat
void UUNIAudioSubsystem::LeaveVoiceChat()
{
    Device.LeaveVoiceChat();
}

// Scaffolding for the link, not part of the unit.
// Only the vtable holds the functions.
void Escape(UUNIAudioSubsystem *Subsystem);
void Driver_VoiceForward()
{
    UUNIAudioSubsystem Subsystem;
    Escape(&Subsystem);
}
