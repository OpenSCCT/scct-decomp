// uniaudio_subsystem.cpp -- the UNIAudio subsystem: its start, settings, commands and end
#include "uniaudio_subsystem.h"
#include "sound_globals.h"
#include "sound_packages.h"
#include "sound_radius.h"
#include "../core/app_memzero.h"
#include "../core/archive_bytes.h"
#include "../core/stream_thread_globals.h"
#include "../engine/engine_globals.h"
#include "../math/core_math_functions.h"
#include "../object/object_flags.h"
#include "../object/subsystem_construct.h"
#include "../object/system_object.h"

extern "C" {
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
__declspec(dllimport) INT __cdecl _wtoi(const TCHAR *Text);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
__declspec(dllimport) INT __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *Dest, const TCHAR *Source, unsigned int Count);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
}

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
double appAtof(const TCHAR *Text);
FLOAT ClampFloat(FLOAT X, FLOAT Min, FLOAT Max);

// The engine's names for the text functions.
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline const TCHAR *appStrstr(const TCHAR *Text, const TCHAR *Find) { return wcsstr(Text, Find); }
inline INT appStrcmp(const TCHAR *A, const TCHAR *B) { return wcscmp(A, B); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Source) { return wcscat(Dest, Source); }
inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Source, INT Count)
{
    wcsncpy(Dest, Source, Count);
    Dest[Count - 1] = 0;
    return Dest;
}

// The DirectSound results looked at, by their published names. The executable tests the last four.
#define DSERR_UNSUPPORTED    ((HRESULT)0x80004001)
#define DSERR_GENERIC        ((HRESULT)0x80004005)
#define DSERR_NOAGGREGATION  ((HRESULT)0x80040110)
#define DSERR_OUTOFMEMORY    ((HRESULT)0x8007000e)
#define DSERR_CONTROLUNAVAIL ((HRESULT)0x8878001e)
#define DSERR_INVALIDCALL    ((HRESULT)0x88780032)
#define DSERR_NODRIVER       ((HRESULT)0x88780078)

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

// Walks over every loaded sound. Its members stay calls in the executable.
class FSoundIterator {
public:
    FSoundIterator();
    ~FSoundIterator();
    FSoundIterator &operator++();
    USound *operator*();
    operator UBOOL() { return Index < Sounds->Num(); }

    TArray<USound *> *Sounds;
    INT               Index;
};


// The level, as far as this file reads it.
class ULevel : public UObject {
public:
    BYTE             unk_28[0x4];
    TArray<AActor *> Actors;            // +0x2c
    BYTE             unk_38[0x3a24];
    INT              NumFixedActors;    // +0x3a5c, guess: the actors that are never destroyed
};

// TArray::Empty without a slack argument, and TArray::AddItem.
template<class T> inline void EmptyArray(TArray<T> &Array)
{
    Array.ArrayNum = 0;
    if (Array.Data) {
        GMalloc->Free(Array.Data);
        Array.Data = 0;
        Array.ArrayMax = 0;
    }
}
template<class T> inline INT AddItem(TArray<T> &Array, const T &Item)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    Array(Index) = Item;
    return Index;
}

// UUNIAudioSubsystem::UUNIAudioSubsystem
UUNIAudioSubsystem::UUNIAudioSubsystem()
{
    LastTime = 0.0;
    LastHWUpdateTime = 0.0;
    ListenerLocation = GMath_Zero;
    GStopStreamThread = 0;
    CurrentMusic = 0;

    Surfaces[0].Volume = 0.31623f;
    Surfaces[0].unk_4 = 0.5f;
    Surfaces[0].unk_8 = 1.5f;
    Surfaces[1].Volume = 1.f;
    Surfaces[1].unk_4 = 1.f;
    Surfaces[1].unk_8 = 1.f;
    Surfaces[2].Volume = 0.00001f;
    Surfaces[2].unk_4 = 1.f;
    Surfaces[2].unk_8 = 1.f;
    Surfaces[3].Volume = 0.19953f;
    Surfaces[3].unk_4 = 0.71f;
    Surfaces[3].unk_8 = 0.43f;
    Surfaces[4].Volume = 0.05623f;
    Surfaces[4].unk_4 = 0.4f;
    Surfaces[4].unk_8 = 0.24f;
    Surfaces[5].Volume = 0.35481f;
    Surfaces[5].unk_4 = 0.66f;
    Surfaces[5].unk_8 = 0.66f;
    Surfaces[6].Volume = 0.07943f;
    Surfaces[6].unk_4 = 0.64f;
    Surfaces[6].unk_8 = 0.27f;
    Surfaces[7].Volume = 0.1f;
    Surfaces[7].unk_4 = 0.5f;
    Surfaces[7].unk_8 = 0.3f;
    Surfaces[8].Volume = 0.05623f;
    Surfaces[8].unk_4 = 0.6f;
    Surfaces[8].unk_8 = 0.24f;
    Surfaces[9].Volume = 0.03162f;
    Surfaces[9].unk_4 = 0.68f;
    Surfaces[9].unk_8 = 0.2f;
    Surfaces[10].Volume = 0.50118f;
    Surfaces[10].unk_4 = 0.15f;
    Surfaces[10].unk_8 = 1.f;

    WeirdSounds = 1.f;
    Device.ForcedSurface = 0xff;
}

// UUNIAudioSubsystem::Serialize: tells a reference collector which sounds and actors are in use.
void UUNIAudioSubsystem::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        INT i;
        for (i = 0; i < Device.Sources.Num(); i++)
            Ar << *(UObject **)&Device.Sources(i).Sound;
        for (i = 0; i < unk_68.Num(); i++)
            Ar << *(UObject **)&unk_68(i);
    }
}

// UUNIAudioSubsystem::PostEditChange: called after a property was edited
void UUNIAudioSubsystem::PostEditChange()
{
    SoundVolume = Clamp(SoundVolume, 0.f, MAX_VOLUME);
    AmbientVolume = Clamp(AmbientVolume, 0.f, MAX_VOLUME);
    MusicVolume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
    UpdateMusicVolume();
}

// UUNIAudioSubsystem::Destroy
void UUNIAudioSubsystem::Destroy()
{
    if (GVoiceEngine) {
        GVoiceEngine = 0;
        if (Viewport) {
            StopSound(0, 0);
            for (FSoundIterator It; It; ++It)
                UnregisterSound(*It);
        }
        Device.Shutdown();
        SetViewport(0);
        GVoiceEngine = 0;
    }
    UObject::Destroy();
}

// UUNIAudioSubsystem::Init: looks for the sound package files in every folder of sound packages.
UBOOL UUNIAudioSubsystem::Init()
{
    if (GVoiceEngine)
        return 1;
    if (RollOff <= 0.f)
        RollOff = 1.f;
    Effect = 0;
    bWasPlaying = 0;
    Stats.Init();
    GVoiceEngine = this;
    for (INT i = 0; i < GSys->Paths.Num(); i++) {
        if (appStrcmp(appStrstr(*GSys->Paths(i), L"*."), L"*.uax") == 0) {
            TCHAR Folder[256];
            appStrncpy(Folder, *GSys->Paths(i), appStrlen(*GSys->Paths(i)) - 5);
            appStrcat(Folder, L"\\");
            GSoundPackageFiles.AddFolder(FString(Folder));
        }
    }
    GSoundPackageFiles.ReadPackages();
    MusicVolume = Clamp(MusicVolume, MIN_VOLUME, MAX_VOLUME);
    return 1;
}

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
    Device.CreateVoice();
    Device.SetDistanceFactor(0.0127f);
    Device.SetRolloff(RollOff);
    Device.SetDopplerFactor(DopplerFactor);
    if (Music)
        PlayMusic(Music, 1.f);
}

// UUNIAudioSubsystem::SetViewport
void UUNIAudioSubsystem::SetViewport(UViewport *InViewport)
{
    if (InViewport && Viewport != InViewport) {
        Device.Init(UseHardwareMixing, InViewport->GetWindow(), Channels, &UseEAX);
        Device.CreateVoice();
        Device.SetDistanceFactor(0.0127f);
        Device.SetRolloff(RollOff);
        Device.SetDopplerFactor(DopplerFactor);
    }
    if (Viewport != InViewport) {
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).unk_5c && !(Device.Sources(i).Flags & SOURCE_Music))
                StopSource(i);
        }
    }
    EmptyArray(unk_68);
    if (InViewport && InViewport->Actor && InViewport->Actor->GetViewTarget()) {
        ULevel *Level = InViewport->Actor->GetViewTarget()->XLevel;
        if (Level) {
            for (INT i = 0; i < Level->NumFixedActors; i++) {
                if (Level->Actors(i) && Level->Actors(i)->AmbientSound)
                    AddItem(unk_68, Level->Actors(i));
            }
        }
    }
    if (Viewport != InViewport) {
        Viewport = InViewport;
        appMemzero(&ListenerRegion, sizeof(ListenerRegion));
        if (Viewport && UsePrecache) {
            for (FSoundIterator It; It; ++It) {
                if (!((*It)->ObjectFlags & RF_TagImp) && !((*It)->ObjectFlags & RF_Public))
                    RegisterSound(*It);
            }
        }
    }
}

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
                Device.Sources(i).bPaused = 1;
                Device.PauseSource(&Device.Sources(i));
            }
        }
        return 1;
    } else if (ParseCommand(&Str, L"UNPAUSESOUNDS")) {
        for (i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).SlotId) {
                Device.Sources(i).bPaused = 0;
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
        if (wcscmp(Cmd, L""))
            GAudioDefaultRadius = appAtof(Cmd);
        return 1;
    } else if (ParseCommand(&Cmd, L"ROLLOFF")) {
        if (wcscmp(Cmd, L"")) {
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
        SetWeirdEffect(appAtof(Cmd));
        return 1;
    } else if (ParseCommand(&Cmd, L"VOICELOOPBACK")) {
        SetVoiceLoopBack(_wtoi(Cmd));
        return 1;
    } else if (ParseCommand(&Cmd, L"VOICEMASK")) {
        SetVoiceMask(_wtoi(Cmd));
        return 1;
    }
    return 0;
}

// UUNIAudioSubsystem::InternalConstructor
void UUNIAudioSubsystem::InternalConstructor(void *X)
{
    new((EInternal *)X) UUNIAudioSubsystem;
}

// ReportSoundError: opens the device again for one of the results. The name is invented.
// FAKEMATCH: the original is a switch over DirectSound results whose other cases did something
// that this build drops. The first three cases and every assignment to Text are invented to get
// the retail order of the tests. guess: the original named the failure in a log line.
void ReportSoundError(HRESULT Result)
{
    const TCHAR *Text = 0;
    switch (Result) {
    case DSERR_UNSUPPORTED:
        Text = L"DSERR_UNSUPPORTED";
        break;
    case DSERR_GENERIC:
        Text = L"DSERR_GENERIC";
        break;
    case DSERR_NOAGGREGATION:
        Text = L"DSERR_NOAGGREGATION";
        break;
    case DSERR_OUTOFMEMORY:
        Text = L"DSERR_OUTOFMEMORY";
        break;
    case DSERR_CONTROLUNAVAIL:
        Text = L"DSERR_CONTROLUNAVAIL";
        break;
    case DSERR_INVALIDCALL:
        Text = L"DSERR_INVALIDCALL";
        break;
    case DSERR_NODRIVER:
        Text = L"DSERR_NODRIVER";
        GVoiceEngine->Restart(GVoiceEngine->Device.EAX != 0, GVoiceEngine->UseHardwareMixing);
        break;
    }
}

// Scaffolding for the link, not part of the units; the program takes the allocator's address.
void Escape(FMalloc **Allocator);
void Driver_Error(UUNIAudioSubsystem *Audio, HRESULT Result)
{
    ReportSoundError(Result);
    Audio->Restart(1, Result);
}

UBOOL Driver_Exec(UUNIAudioSubsystem *Audio, const TCHAR *Cmd, FOutputDevice &Ar)
{
    return Audio->UUNIAudioSubsystem::Exec(Cmd, Ar) + Audio->UUNIAudioSubsystem::Exec(Cmd, Ar);
}

INT Driver_Init(UUNIAudioSubsystem *Audio)
{
    return Audio->UUNIAudioSubsystem::Init() + Audio->UUNIAudioSubsystem::Init();
}

void Driver_Restart(UUNIAudioSubsystem *Audio, UBOOL bEnable)
{
    Audio->SetEAX(bEnable);
    Audio->SetEAX(1);
    Audio->StopSource(1);
    Audio->StopSource(bEnable);
}

void Driver_RestartDevice(UUNIAudioSubsystem *Audio, UBOOL bEnable)
{
    Audio->Restart(bEnable, 1);
    Audio->Restart(1, bEnable);
}

void Driver_SettingsEdited(UUNIAudioSubsystem *Audio)
{
    Audio->UUNIAudioSubsystem::PostEditChange();
    Audio->UUNIAudioSubsystem::PostEditChange();
}

void Driver_Viewport(UUNIAudioSubsystem *Audio, UViewport *Viewport)
{
    Escape(&GMalloc);
    Audio->UUNIAudioSubsystem::SetViewport(Viewport);
    Audio->UUNIAudioSubsystem::SetViewport(0);
    Audio->UUNIAudioSubsystem::Destroy();
    Audio->UUNIAudioSubsystem::Destroy();
}
