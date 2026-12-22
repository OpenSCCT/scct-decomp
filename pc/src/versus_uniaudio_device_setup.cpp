// versus_uniaudio_device_setup.cpp -- the UNIAudio sound device: shutdown, EAX and sounds
#include "versus_uniaudio_subsystem.h"

extern "C" double log(double Value);
extern "C" {
__declspec(dllimport) int __stdcall CloseHandle(void *Object);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(void *Object, DWORD Milliseconds);
}

#define INFINITE 0xffffffff
#define FAILED(Result) ((Result) < 0)
#define SUCCEEDED(Result) ((Result) >= 0)

// The interface and property sets, named after what they are; the values are the published ones.
extern const GUID IID_IKsPropertySet;                   // RVA 0x2dfa10
extern const GUID DSPROPSETID_EAX30_ListenerProperties; // RVA 0x2f0bc0
extern const GUID DSPROPSETID_EAX30_BufferProperties;   // RVA 0x2f0bd0

enum { DSPROPERTY_EAXBUFFER_OCCLUSIONPARAMETERS = 3 };

struct EAXOCCLUSIONPROPERTIES {
    LONG  lOcclusion;
    FLOAT flOcclusionLFRatio;
    FLOAT flOcclusionRoomRatio;
    FLOAT flOcclusionDirectRatio;
};

extern UBOOL GStopStreamThread;                         // RVA 0x391d18, invented name

HRESULT ReportSoundError(HRESULT Result);               // RVA 0x20d170, invented name

inline void operator delete(void *Object) { GMalloc->Free(Object); }

class FVoiceChat {
public:
    ~FVoiceChat();                                      // RVA 0x208e80
};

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

// Scaffolding for the link, not part of the unit. The program takes the allocator's address.
void Escape(FMalloc **Allocator);
INT Driver_Setup(FSoundDevice *Device, FSoundSource *Source, FSoundOcclusion *Occlusion,
                 FLOAT Volume)
{
    Escape(&GMalloc);
    Device->SetOcclusion(Source, Occlusion, Volume);
    Device->Shutdown();
    return Device->EnableEAX(Volume > 0.f);
}
