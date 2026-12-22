// versus_uniaudio_device_init.cpp -- opening the DirectSound device of the UNIAudio subsystem
#include "versus_uniaudio_subsystem.h"

extern "C" void *memset(void *Dest, INT Value, size_t Count);
extern "C" {
HRESULT __stdcall DirectSoundCreate(const GUID *Device, IDirectSound **DirectSound,
                                    IUnknown *Outer);
__declspec(dllimport) HRESULT __stdcall EAXDirectSoundCreate(const GUID *Device,
                                                             IDirectSound **DirectSound,
                                                             IUnknown *Outer);
__declspec(dllimport) void *__stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                   DWORD (__stdcall *Start)(void *Parameter),
                                                   void *Parameter, DWORD Flags, DWORD *Id);
}

#define FAILED(Result) ((Result) < 0)
#define SUCCEEDED(Result) ((Result) >= 0)

#define WAVE_FORMAT_PCM 1
#define DSSCL_PRIORITY 2
#define DSBCAPS_PRIMARYBUFFER 0x1
#define DSBCAPS_CTRL3D 0x10

#pragma pack(push, 1)
struct WAVEFORMATEX {
    _WORD wFormatTag;
    _WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    _WORD nBlockAlign;
    _WORD wBitsPerSample;
    _WORD cbSize;
};
#pragma pack(pop)

struct DSBUFFERDESC {
    DWORD         dwSize;
    DWORD         dwFlags;
    DWORD         dwBufferBytes;
    DWORD         dwReserved;
    WAVEFORMATEX *lpwfxFormat;
    GUID          guid3DAlgorithm;
};

// The interface and property sets, named after what they are; the values are the published ones.
extern "C" const GUID GUID_NULL;                        // RVA 0x2f1efc
extern const GUID IID_IDirectSound3DListener;           // RVA 0x2dfa40
extern const GUID IID_IDirectSound3DBuffer;             // RVA 0x2dfa30
extern const GUID IID_IKsPropertySet;                   // RVA 0x2dfa10
extern const GUID DSPROPSETID_EAX30_ListenerProperties; // RVA 0x2f0bc0
extern const GUID DSPROPSETID_EAX30_BufferProperties;   // RVA 0x2f0bd0

void ReportSoundError(HRESULT Result);                  // RVA 0x20d170, invented name
DWORD __stdcall StreamThreadMain(void *Parameter);      // RVA 0x20d270, invented name

#define MAX_SOURCES 32
#define STREAM_COUNT 13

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

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
INT Driver_Init(FSoundDevice *Device, void *Window, UBOOL *bUseEAX)
{
    Escape(&GMalloc);
    return Device->Init(1, Window, 32, bUseEAX) + Device->Init(0, Window, 16, bUseEAX);
}
