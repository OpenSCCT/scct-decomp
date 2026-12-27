// uniaudio_device.cpp -- the DirectSound device of the UNIAudio subsystem
#include "uniaudio_subsystem.h"
#include "ds_audio_voice.h"
#include "i3dl2_listener.h"
#include "sound_device_source_levels.inl"
#include "uniaudio_listener.h"
#include "wave_format.h"
#include "wave_mod_info.h"
#include "../core/app_memzero.h"
#include "../core/stream_thread_globals.h"
#include "../lib/directx/directsound_guids.h"

extern "C" {
double log(double Value);
void *memset(void *Dest, INT Value, size_t Count);
HRESULT __stdcall DirectSoundCreate(const GUID *Device, IDirectSound **DirectSound,
                                    IUnknown *Outer);
__declspec(dllimport) HRESULT __stdcall EAXDirectSoundCreate(const GUID *Device,
                                                             IDirectSound **DirectSound,
                                                             IUnknown *Outer);
__declspec(dllimport) void *__stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                   DWORD (__stdcall *Start)(void *Parameter),
                                                   void *Parameter, DWORD Flags, DWORD *Id);
__declspec(dllimport) int __stdcall CloseHandle(void *Object);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(void *Object, DWORD Milliseconds);
}

#define INFINITE 0xffffffff
#define FAILED(Result) ((Result) < 0)
#define SUCCEEDED(Result) ((Result) >= 0)

#define WAVE_FORMAT_PCM 1
#define DSSCL_PRIORITY 2
#define DSBCAPS_PRIMARYBUFFER 0x1
#define DSBCAPS_CTRL3D 0x10
#define MAX_SOURCES 32
#define STREAM_COUNT 13

enum { DSPROPERTY_EAXBUFFER_OCCLUSIONPARAMETERS = 3 };

struct EAXOCCLUSIONPROPERTIES {
    LONG  lOcclusion;
    FLOAT flOcclusionLFRatio;
    FLOAT flOcclusionRoomRatio;
    FLOAT flOcclusionDirectRatio;
};

void ReportSoundError(HRESULT Result);                  // invented name
DWORD __stdcall StreamThreadMain(void *Parameter);      // in sound/sound_device.cpp

inline void operator delete(void *Object) { GMalloc->Free(Object); }

template<class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

// Destroys the items of an array and frees it. The items here have no destructor, which leaves no
// code for the loop. guess: the original is a member of the array template; the name is invented.
template<class T> inline void EmptyArray(TSArray<T> &Array)
{
    for (INT i = 0; i < Array.Num(); i++)
        (&Array(i))->~T();
    Array.Empty();
}

// FSoundDevice::Shutdown
void FSoundDevice::Shutdown()
{
    if (bInitialized) {
        for (INT i = 0; i < Sources.Num(); i++)
            StopSource(&Sources(i));
        Sources.Empty();
        while (unk_40.Num() > 0) {
            unk_40(0)->Release();
            unk_40.Remove(0);
        }
        GStopStreamThread = 1;
        WaitForSingleObject(StreamThread, INFINITE);
        CloseHandle(StreamThread);
        Samples.Empty();
        Streams.Empty();
        unk_30->Release();
        unk_34->Release();
        if (EAX)
            EAX->Release();
        delete Voice;
        Voice = 0;
        DirectSound->Release();
        DirectSound = 0;
    }
}

// FSoundDevice::Init
UBOOL FSoundDevice::Init(UBOOL bInHardware, void *InWindow, INT Channels, UBOOL *bUseEAX)
{
    if (bInitialized)
        return 1;
    Window = InWindow;
    bHardware = bInHardware;
    if (!bHardware)
        *bUseEAX = 0;
    HRESULT Result;
    if (*bUseEAX) {
        Result = EAXDirectSoundCreate(0, &DirectSound, 0);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
    } else {
        Result = DirectSoundCreate(0, &DirectSound, 0);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
    }
    EmptyArray(Sources);
    Sources.FSArray::AddZeroed(sizeof(FSoundSource), Min(Channels, MAX_SOURCES));
    EmptyArray(Streams);
    Streams.FSArray::AddZeroed(sizeof(FSoundStream), STREAM_COUNT);
    if (Window) {
        Result = DirectSound->SetCooperativeLevel(Window, DSSCL_PRIORITY);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
        DSBUFFERDESC PrimaryDesc;
        memset(&PrimaryDesc, 0, sizeof(PrimaryDesc));
        PrimaryDesc.dwSize = sizeof(PrimaryDesc);
        PrimaryDesc.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D;
        PrimaryDesc.dwBufferBytes = 0;
        PrimaryDesc.dwReserved = 0;
        PrimaryDesc.lpwfxFormat = 0;
        Result = DirectSound->CreateSoundBuffer(&PrimaryDesc, &Primary, 0);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
        WAVEFORMATEX PrimaryFormat;
        memset(&PrimaryFormat, 0, sizeof(PrimaryFormat));
        PrimaryFormat.wFormatTag = WAVE_FORMAT_PCM;
        PrimaryFormat.nChannels = 2;
        PrimaryFormat.nSamplesPerSec = 44100;
        PrimaryFormat.wBitsPerSample = 16;
        PrimaryFormat.nBlockAlign = 4;
        PrimaryFormat.nAvgBytesPerSec = 176400;
        Result = Primary->SetFormat(&PrimaryFormat);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
        Result = Primary->QueryInterface(IID_IDirectSound3DListener, (void **)&Listener);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            Listener = 0;
            return 0;
        }
        if (Primary) {
            Primary->Release();
            Primary = 0;
        }
        WAVEFORMATEX Format;
        Format.wFormatTag = WAVE_FORMAT_PCM;
        Format.nChannels = 1;
        Format.nSamplesPerSec = 44100;
        Format.nAvgBytesPerSec = 88200;
        Format.nBlockAlign = 2;
        Format.wBitsPerSample = 16;
        Format.cbSize = 0;
        DSBUFFERDESC Desc;
        memset(&Desc, 0, sizeof(Desc));
        Desc.dwSize = sizeof(Desc);
        Desc.dwFlags = DSBCAPS_CTRL3D;
        Desc.dwBufferBytes = 4;
        Desc.guid3DAlgorithm = GUID_NULL;
        Desc.lpwfxFormat = &Format;
        Result = DirectSound->CreateSoundBuffer(&Desc, &unk_30, 0);
        if (FAILED(Result))
            ReportSoundError(Result);
        Result = unk_30->QueryInterface(IID_IDirectSound3DBuffer, (void **)&unk_34);
        if (FAILED(Result))
            ReportSoundError(Result);
        EAX = 0;
        if (*bUseEAX) {
            Result = unk_30->QueryInterface(IID_IKsPropertySet, (void **)&EAX);
            if (SUCCEEDED(Result)) {
                DWORD Support = 0;
                if (FAILED(EAX->QuerySupport(DSPROPSETID_EAX30_ListenerProperties, 1, &Support))) {
                    EAX->Release();
                    EAX = 0;
                    *bUseEAX = 0;
                } else if (FAILED(EAX->QuerySupport(DSPROPSETID_EAX30_BufferProperties, 1,
                                                    &Support))) {
                    EAX->Release();
                    EAX = 0;
                    *bUseEAX = 0;
                }
            } else {
                ReportSoundError(Result);
            }
        }
        SetEffect(0);
        DWORD ThreadId = 0;
        StreamThread = CreateThread(0, 0x3000, StreamThreadMain, &Streams, 0, &ThreadId);
    }
    ChatterId = 0;
    bInitialized = 1;
    return 1;
}

// FSoundDevice::Reset
UBOOL FSoundDevice::Reset(UBOOL bInHardware, void *InWindow, INT Channels, UBOOL *bUseEAX)
{
    Window = InWindow;
    bHardware = bInHardware;
    if (!bHardware)
        *bUseEAX = 0;
    unk_30->Release();
    unk_34->Release();
    if (EAX) {
        EAX->Release();
        EAX = 0;
    }
    delete Voice;
    Voice = 0;
    DirectSound->Release();
    DirectSound = 0;
    HRESULT Result;
    if (*bUseEAX) {
        Result = EAXDirectSoundCreate(0, &DirectSound, 0);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
    } else {
        Result = DirectSoundCreate(0, &DirectSound, 0);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
    }
    if (Window) {
        Result = DirectSound->SetCooperativeLevel(Window, DSSCL_PRIORITY);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
        DSBUFFERDESC PrimaryDesc;
        memset(&PrimaryDesc, 0, sizeof(PrimaryDesc));
        PrimaryDesc.dwSize = sizeof(PrimaryDesc);
        PrimaryDesc.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D;
        PrimaryDesc.dwBufferBytes = 0;
        PrimaryDesc.dwReserved = 0;
        PrimaryDesc.lpwfxFormat = 0;
        Result = DirectSound->CreateSoundBuffer(&PrimaryDesc, &Primary, 0);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
        WAVEFORMATEX PrimaryFormat;
        memset(&PrimaryFormat, 0, sizeof(PrimaryFormat));
        PrimaryFormat.wFormatTag = WAVE_FORMAT_PCM;
        PrimaryFormat.nChannels = 2;
        PrimaryFormat.nSamplesPerSec = 44100;
        PrimaryFormat.wBitsPerSample = 16;
        PrimaryFormat.nBlockAlign = 4;
        PrimaryFormat.nAvgBytesPerSec = 176400;
        Result = Primary->SetFormat(&PrimaryFormat);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            return 0;
        }
        Result = Primary->QueryInterface(IID_IDirectSound3DListener, (void **)&Listener);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            Listener = 0;
            return 0;
        }
        if (Primary) {
            Primary->Release();
            Primary = 0;
        }
        WAVEFORMATEX Format;
        Format.wFormatTag = WAVE_FORMAT_PCM;
        Format.nChannels = 1;
        Format.nSamplesPerSec = 44100;
        Format.nAvgBytesPerSec = 88200;
        Format.nBlockAlign = 2;
        Format.wBitsPerSample = 16;
        Format.cbSize = 0;
        DSBUFFERDESC Desc;
        memset(&Desc, 0, sizeof(Desc));
        Desc.dwSize = sizeof(Desc);
        Desc.dwFlags = DSBCAPS_CTRL3D;
        Desc.dwBufferBytes = 4;
        Desc.guid3DAlgorithm = GUID_NULL;
        Desc.lpwfxFormat = &Format;
        Result = DirectSound->CreateSoundBuffer(&Desc, &unk_30, 0);
        if (FAILED(Result))
            ReportSoundError(Result);
        Result = unk_30->QueryInterface(IID_IDirectSound3DBuffer, (void **)&unk_34);
        if (FAILED(Result))
            ReportSoundError(Result);
        EAX = 0;
        if (*bUseEAX) {
            Result = unk_30->QueryInterface(IID_IKsPropertySet, (void **)&EAX);
            if (SUCCEEDED(Result)) {
                DWORD Support = 0;
                if (FAILED(EAX->QuerySupport(DSPROPSETID_EAX30_ListenerProperties, 1, &Support))) {
                    EAX->Release();
                    EAX = 0;
                    *bUseEAX = 0;
                } else if (FAILED(EAX->QuerySupport(DSPROPSETID_EAX30_BufferProperties, 1,
                                                    &Support))) {
                    EAX->Release();
                    EAX = 0;
                    *bUseEAX = 0;
                }
            } else {
                ReportSoundError(Result);
            }
        }
        SetEffect(0);
    }
    ChatterId = 0;
    return 1;
}

// FSoundDevice::EnableEAX
UBOOL FSoundDevice::EnableEAX(UBOOL bEnable)
{
    if (bEnable) {
        if (!EAX) {
            HRESULT Result = unk_30->QueryInterface(IID_IKsPropertySet, (void **)&EAX);
            if (SUCCEEDED(Result)) {
                DWORD Support = 0;
                if (FAILED(EAX->QuerySupport(DSPROPSETID_EAX30_ListenerProperties, 1, &Support))) {
                    EAX->Release();
                    EAX = 0;
                    bEnable = 0;
                } else if (FAILED(EAX->QuerySupport(DSPROPSETID_EAX30_BufferProperties, 1,
                                                    &Support))) {
                    EAX->Release();
                    EAX = 0;
                    bEnable = 0;
                }
            } else {
                ReportSoundError(Result);
            }
        }
    } else if (EAX) {
        EAX->Release();
        EAX = 0;
    }
    return bEnable ? EAX != 0 : EAX == 0;
}

// FSoundDevice::SetRolloffFactor
void FSoundDevice::SetRolloffFactor(FLOAT Factor)
{
    Listener->SetRolloffFactor(Factor, DS3D_DEFERRED);
}

// FSoundDevice::SetOcclusion
void FSoundDevice::SetOcclusion(FSoundSource *Source, const FSoundOcclusion *Occlusion,
                                FLOAT Volume)
{
    if (EAX) {
        EAXOCCLUSIONPROPERTIES Properties;
        Properties.lOcclusion = (LONG)(868.589f * log(Max(Volume, MIN_VOLUME)));
        Properties.flOcclusionLFRatio = Occlusion->LFRatio;
        Properties.flOcclusionRoomRatio = Occlusion->RoomRatio;
        Properties.flOcclusionDirectRatio = 1.f;
        Source->EAX->Set(DSPROPSETID_EAX30_BufferProperties,
                         DSPROPERTY_EAXBUFFER_OCCLUSIONPARAMETERS, 0, 0, &Properties, 4);
    } else {
        FLOAT Distance = Max(Volume * Source->Radius, 0.1f);
        IDirectSound3DBuffer *Buffer = Source->Buffer3D;
        if (Buffer) {
            Buffer->SetMinDistance(Distance, DS3D_DEFERRED);
            Buffer->SetMaxDistance(1000000000.f, DS3D_DEFERRED);
        }
    }
}

// FSoundDevice::PlaySource
void FSoundDevice::PlaySource(FSoundSource *Source)
{
    Listener->CommitDeferredSettings();
    if (Source->Flags & SOURCE_Stream) {
        Streams(Source->Sound->Handle - 1).WantedState = SOURCESTATE_Playing;
    } else {
        Source->Buffer->SetCurrentPosition(0);
        Source->Buffer->Play(0, 0, (Source->Flags & SOURCE_Loop) ? DSBPLAY_LOOPING : 0);
    }
}

// FSoundDevice::StopSource
__declspec(noinline) void FSoundDevice::StopSource(FSoundSource *Source)
{
    if (Source->SlotId) {
        if (Source->Flags & SOURCE_Stream) {
            Streams(Source->Sound->Handle - 1).WantedState = SOURCESTATE_Stopped;
        } else {
            if (!Source->Buffer) {
                Source->SlotId = 0;
                return;
            }
            Source->Buffer->Stop();
            Source->Buffer->Release();
        }
        Source->Buffer = 0;
        if (Source->Buffer3D) {
            Source->Buffer3D->Release();
            Source->Buffer3D = 0;
            if (Source->EAX)
                Source->EAX->Release();
        }
        Source->SlotId = 0;
    }
}

// FSoundDevice::IsFinished
UBOOL FSoundDevice::IsFinished(FSoundSource *Source)
{
    if (Source->Flags & SOURCE_Stream)
        return Streams(Source->Sound->Handle - 1).Stage == STREAM_Stopped;
    DWORD Status;
    Source->Buffer->GetStatus(&Status);
    return !(Status & DSBSTATUS_PLAYING);
}

// FSoundDevice::ResumeSource
void FSoundDevice::ResumeSource(FSoundSource *Source)
{
    if (Source->Flags & SOURCE_Stream)
        Streams(Source->Sound->Handle - 1).WantedState = SOURCESTATE_Playing;
    else
        Source->Buffer->Play(0, 0, (Source->Flags & SOURCE_Loop) ? DSBPLAY_LOOPING : 0);
}

// FSoundDevice::SetEffect
void FSoundDevice::SetEffect(UI3DL2Listener *Effect)
{
    if (!EAX)
        return;
    if (!Effect) {
        FListenerProperties Properties;
        Properties.Environment = 0;
        Properties.EnvironmentSize = 42.5f;
        Properties.EnvironmentDiffusion = 0.21f;
        Properties.Room = -1000;
        Properties.RoomHF = -2000;
        Properties.RoomLF = 0;
        Properties.DecayTime = 1.49f;
        Properties.DecayHFRatio = 0.5f;
        Properties.DecayLFRatio = 1.f;
        Properties.Reflections = -2466;
        Properties.ReflectionsDelay = 0.179f;
        Properties.ReflectionsPan.X = 0.f;
        Properties.ReflectionsPan.Y = 0.f;
        Properties.ReflectionsPan.Z = 0.f;
        Properties.Reverb = -1927;
        Properties.ReverbDelay = 0.1f;
        Properties.ReverbPan.X = 0.f;
        Properties.ReverbPan.Y = 0.f;
        Properties.ReverbPan.Z = 0.f;
        Properties.EchoTime = 0.25f;
        Properties.EchoDepth = 0.f;
        Properties.ModulationTime = 0.25f;
        Properties.ModulationDepth = 0.f;
        Properties.AirAbsorptionHF = -5.f;
        Properties.HFReference = 5000.f;
        Properties.LFReference = 250.f;
        Properties.RoomRolloffFactor = 0.1f;
        Properties.Flags = 0x3f;
        EAX->Set(DSPROPSETID_EAX30_ListenerProperties, LISTENER_AllParameters, 0, 0, &Properties,
                 sizeof(Properties));
    } else {
        DWORD Flags = 0;
        if (Effect->bDecayTimeScale)
            Flags |= LISTENER_DecayTimeScale;
        if (Effect->bReflectionsScale)
            Flags |= LISTENER_ReflectionsScale;
        if (Effect->bReflectionsDelayScale)
            Flags |= LISTENER_ReflectionsDelayScale;
        if (Effect->bReverbScale)
            Flags |= LISTENER_ReverbScale;
        if (Effect->bReverbDelayScale)
            Flags |= LISTENER_ReverbDelayScale;
        if (Effect->bReverbDelayScale)
            Flags |= LISTENER_ReverbDelayScale;
        if (Effect->bEchoTimeScale)
            Flags |= LISTENER_EchoTimeScale;
        if (Effect->bModulationTimeScale)
            Flags |= LISTENER_ModulationTimeScale;
        if (Effect->bDecayHFLimit)
            Flags |= LISTENER_DecayHFLimit;
        FListenerProperties Properties;
        Properties.Environment = 0;
        Properties.EnvironmentSize = Effect->EnvironmentSize;
        Properties.EnvironmentDiffusion = Effect->EnvironmentDiffusion;
        Properties.Room = Effect->Room;
        Properties.RoomHF = Effect->RoomHF;
        Properties.RoomLF = Effect->RoomLF;
        Properties.RoomRolloffFactor = Max(0.1f, Effect->RoomRolloffFactor);
        Properties.DecayTime = Effect->DecayTime;
        Properties.DecayHFRatio = Effect->DecayHFRatio;
        Properties.DecayLFRatio = Effect->DecayLFRatio;
        Properties.Reflections = Effect->Reflections;
        Properties.ReflectionsDelay = Effect->ReflectionsDelay;
        Properties.ReflectionsPan = Effect->ReflectionsPan;
        Properties.Reverb = Effect->Reverb;
        Properties.ReverbDelay = Effect->ReverbDelay;
        Properties.ReverbPan = Effect->ReverbPan;
        Properties.EchoTime = Effect->EchoTime;
        Properties.EchoDepth = Effect->EchoDepth;
        Properties.ModulationTime = Effect->ModulationTime;
        Properties.ModulationDepth = Effect->ModulationDepth;
        Properties.AirAbsorptionHF = Effect->AirAbsorptionHF;
        Properties.HFReference = Effect->HFReference;
        Properties.LFReference = Effect->LFReference;
        Properties.Flags = Flags;
        EAX->Set(DSPROPSETID_EAX30_ListenerProperties, LISTENER_AllParameters, 0, 0, &Properties,
                 sizeof(Properties));
    }
}

// Scaffolding for the link, not part of the units; the program takes the allocator's address.
void Escape(FMalloc **Allocator);
INT Driver_Init(FSoundDevice *Device, void *Window, UBOOL *bUseEAX)
{
    Escape(&GMalloc);
    return Device->Init(1, Window, 32, bUseEAX) + Device->Init(0, Window, 16, bUseEAX);
}

INT Driver_Reset(FSoundDevice *Device, void *Window, UBOOL *bUseEAX)
{
    Escape(&GMalloc);
    return Device->Reset(1, Window, 32, bUseEAX) + Device->Reset(0, Window, 16, bUseEAX);
}

INT Driver_Setup(FSoundDevice *Device, FSoundSource *Source, FSoundOcclusion *Occlusion,
                 FLOAT Volume)
{
    Escape(&GMalloc);
    Device->SetOcclusion(Source, Occlusion, Volume);
    Device->Shutdown();
    return Device->EnableEAX(Volume > 0.f);
}

void Driver_Effect(FSoundDevice *Device, UI3DL2Listener *Effect)
{
    Device->SetEffect(0);
    Device->SetEffect(Effect);
}
#pragma inline_depth()

// The callers in which retail calls the small functions: nothing may be expanded here.
#pragma inline_depth(0)
INT Driver_Device(FSoundDevice *Device, FSoundSource *Source, FLOAT Value)
{
    Device->PlaySource(Source);
    Device->ResumeSource(Source);
    Device->SetRolloffFactor(Value);
    Device->SetVolume(Source, Value);
    Device->SetPitch(Source, Value);
    Device->StopSource(Source);
    return Device->IsFinished(Source);
}
#pragma inline_depth()
