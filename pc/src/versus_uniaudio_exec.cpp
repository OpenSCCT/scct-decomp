// versus_uniaudio_exec.cpp -- the console commands of the UNIAudio subsystem
#include "versus_uniaudio_subsystem.h"

extern "C" __declspec(dllimport) INT __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
extern "C" __declspec(dllimport) INT __cdecl _wtoi(const TCHAR *Text);
UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);   // RVA 0x125e0
double appAtof(const TCHAR *Text);                              // RVA 0xf550
FLOAT ClampFloat(FLOAT X, FLOAT Min, FLOAT Max);                // RVA 0x4f040

extern FLOAT GAudioDefaultRadius;

// The original wrote L"" twice. Each literal has its own address in the executable, and the link
// tool cannot tell two unnamed empty literals apart, so they are declared by address here.
extern const TCHAR EmptyRadius[];                               // RVA 0x391d20
extern const TCHAR EmptyRollOff[];                              // RVA 0x391d24

// UUNIAudioSubsystem::Exec
UBOOL UUNIAudioSubsystem::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    const TCHAR *Str = Cmd;
    INT i;
    if (ParseCommand(&Str, L"GETEAXSTATUS")) {
        return Device.EAX != 0;
    } else if (ParseCommand(&Str, L"SETEAXSTATUS")) {
        SetEAX(ParseCommand(&Str, L"TRUE"));
        return 1;
    } else if (ParseCommand(&Cmd, L"RESETSOUNDS")) {
        SetEAX(Device.EAX != 0);
        return 1;
    } else if (ParseCommand(&Str, L"PAUSESOUNDS")) {
        for (i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).SlotId) {
                Device.Sources(i).unk_60 = 1;
                Device.PauseSource(&Device.Sources(i));
            }
        }
        return 1;
    } else if (ParseCommand(&Str, L"UNPAUSESOUNDS")) {
        for (i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).SlotId) {
                Device.Sources(i).unk_60 = 0;
                Device.ResumeSource(&Device.Sources(i));
            }
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"STOPSOUNDS")) {
        for (i = 0; i < Device.Sources.Num(); i++) {
            if (!(Device.Sources(i).Flags & SOURCE_Music))
                StopSource(i);
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"FADEOUT")) {
        FadeOut();
        return 1;
    } else if (ParseCommand(&Cmd, L"FADEIN")) {
        Mute();
        return 1;
    } else if (ParseCommand(&Cmd, L"WEAPONRADIUS")) {
        if (wcscmp(Cmd, EmptyRadius))
            GAudioDefaultRadius = appAtof(Cmd);
        return 1;
    } else if (ParseCommand(&Cmd, L"ROLLOFF")) {
        if (wcscmp(Cmd, EmptyRollOff)) {
            RollOff = appAtof(Cmd);
            Device.SetRolloffFactor(RollOff);
            StopSound(0, 0);
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"MUSICVOLUME")) {
        MusicVolume = ClampFloat(appAtof(Cmd), MIN_VOLUME, MAX_VOLUME);
        for (i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).Flags & SOURCE_Music)
                Device.Sources(i).Volume = MusicVolume;
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"SOUNDVOLUME")) {
        SoundVolume = ClampFloat(appAtof(Cmd), MIN_VOLUME, MAX_VOLUME);
        return 1;
    } else if (ParseCommand(&Cmd, L"AUDIOZOOM")) {
        SetZoom(appAtof(Cmd));
        return 1;
    } else if (ParseCommand(&Cmd, L"KILLSOUNDS")) {
        StopSound(0, 0);
        return 1;
    } else if (ParseCommand(&Cmd, L"WEIRDSOUNDS")) {
        SetWeirdSounds(appAtof(Cmd));
        return 1;
    } else if (ParseCommand(&Cmd, L"VOICELOOPBACK")) {
        OpenOwnVoice(_wtoi(Cmd));
        return 1;
    } else if (ParseCommand(&Cmd, L"VOICEMASK")) {
        SetVoiceMask(_wtoi(Cmd));
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_Exec(UUNIAudioSubsystem *Audio, const TCHAR *Cmd, FOutputDevice &Ar)
{
    return Audio->UUNIAudioSubsystem::Exec(Cmd, Ar) + Audio->UUNIAudioSubsystem::Exec(Cmd, Ar);
}
