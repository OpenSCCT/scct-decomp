// versus_uniaudio_restart_device.cpp -- opening the UNIAudio sound device with other settings
#include "versus_uniaudio_subsystem.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);

// FAKEMATCH: these are methods of FSoundDevice itself; Device is a plain FSoundDevice and is cast
// to this class to reach them. The class and the names of all its methods are invented.
class FSoundDeviceVoice : public FSoundDevice {
public:
    UBOOL CreateVoice();                                // RVA 0x20d480
    void SetDistance(FLOAT Factor) { Listener->SetDistanceFactor(Factor, DS3D_DEFERRED); }
    void SetRolloff(FLOAT Factor) { Listener->SetRolloffFactor(Factor, DS3D_DEFERRED); }
    void SetDoppler(FLOAT Factor) { Listener->SetDopplerFactor(Factor, DS3D_DEFERRED); }
};

// UUNIAudioSubsystem::Restart
void UUNIAudioSubsystem::Restart(UBOOL bInUseEAX, UBOOL bInUseHardware)
{
    UseEAX = bInUseEAX;
    UseHardwareMixing = bInUseHardware;
    USound *Music = 0;
    if (MusicSource)
        Music = Device.Sources(MusicSource - 1).Sound;
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).unk_5c)
            StopSource(i);
    }
    while (Device.HasBusyStreams()) {
        Device.CloseUnusedStreams();
        Sleep(10);
    }
    MusicSource = 0;
    Device.Reset(UseHardwareMixing, Viewport->GetWindow(), Channels, &UseEAX);
    static_cast<FSoundDeviceVoice &>(Device).CreateVoice();
    static_cast<FSoundDeviceVoice &>(Device).SetDistance(0.0127f);
    static_cast<FSoundDeviceVoice &>(Device).SetRolloff(RollOff);
    static_cast<FSoundDeviceVoice &>(Device).SetDoppler(DopplerFactor);
    if (Music)
        PlayMusic(Music, 1.f);
}

// Scaffolding for the link, not part of the unit.
void Driver_Restart(UUNIAudioSubsystem *Audio, UBOOL bEnable)
{
    Audio->Restart(bEnable, 1);
    Audio->Restart(1, bEnable);
}
