// versus_uniaudio_restart.cpp -- turning the EAX effects on and off
#include "versus_uniaudio_subsystem.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);

// UUNIAudioSubsystem::SetEAX
void UUNIAudioSubsystem::SetEAX(UBOOL bEnable)
{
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
    if (Effect) {
        Effect = 0;
        Device.SetEffect(0);
    }
    Device.EnableEAX(bEnable);
    if (Music)
        PlayMusic(Music, 1.f);
}

// Scaffolding for the link, not part of the unit.
void Driver_Restart(UUNIAudioSubsystem *Audio, UBOOL bEnable)
{
    Audio->SetEAX(bEnable);
    Audio->SetEAX(1);
    Audio->StopSource(1);
    Audio->StopSource(bEnable);
}
