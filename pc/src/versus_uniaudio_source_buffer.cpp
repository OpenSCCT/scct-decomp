// versus_uniaudio_source_buffer.cpp -- giving a playing sound its DirectSound buffer
#include "versus_uniaudio_subsystem.h"
#include "versus_app_memzero.h"

extern "C" void *memset(void *Dest, INT Value, size_t Count);

inline void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"new"); }

#define FAILED(Result) ((Result) < 0)
#define SUCCEEDED(Result) ((Result) >= 0)

#define WAVE_FORMAT_PCM 1
#define DSBCAPS_STATIC               0x2
#define DSBCAPS_LOCSOFTWARE          0x8
#define DSBCAPS_CTRL3D               0x10
#define DSBCAPS_CTRLFREQUENCY        0x20
#define DSBCAPS_CTRLPAN              0x40
#define DSBCAPS_CTRLVOLUME           0x80
#define DSBCAPS_CTRLPOSITIONNOTIFY   0x100
#define DSBCAPS_GETCURRENTPOSITION2  0x10000
#define DSBCAPS_MUTE3DATMAXDISTANCE  0x20000
#define DSCAPS_PLAIN \
    (DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_CTRLPOSITIONNOTIFY | DSBCAPS_CTRLVOLUME \
        | DSBCAPS_CTRLPAN | DSBCAPS_CTRLFREQUENCY)
#define DSCAPS_POSITIONED \
    (DSBCAPS_MUTE3DATMAXDISTANCE | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRL3D \
        | DSBCAPS_STATIC)
#define DS3DMODE_NORMAL 0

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

struct DS3DBUFFER {
    DWORD   dwSize;
    FVector vPosition;
    FVector vVelocity;
    DWORD   dwInsideConeAngle;
    DWORD   dwOutsideConeAngle;
    FVector vConeOrientation;
    LONG    lConeOutsideVolume;
    FLOAT   flMinDistance;
    FLOAT   flMaxDistance;
    DWORD   dwMode;
};

extern "C" const GUID GUID_NULL;                        // RVA 0x2f1efc
extern const GUID IID_IDirectSound3DBuffer;             // RVA 0x2dfa30
extern const GUID IID_IKsPropertySet;                   // RVA 0x2dfa10

void ReportSoundError(HRESULT Result);                  // RVA 0x20d170, invented name
bool FillSoundBuffer(IDirectSoundBuffer *Buffer, DWORD Offset, const BYTE *Data, DWORD Bytes);

// Points at the parts of a wave file in memory. versus_vd5_item_0200.cpp has its functions.
class FWaveModInfo {
public:
    FWaveModInfo()
    {
        NoiseGate = 0;
        SampleLoopsNum = 0;
    }
    UBOOL ReadWaveInfo(TArray<BYTE> &WavData);          // RVA 0xe5230

    _WORD *pFormatTag;
    DWORD *pSamplesPerSec;
    DWORD *pAvgBytesPerSec;
    _WORD *pBlockAlign;
    _WORD *pBitsPerSample;
    _WORD *pChannels;
    DWORD  OldBitsPerSample;
    DWORD *pWaveDataSize;
    DWORD *pMasterSize;
    BYTE  *SampleDataStart;
    BYTE  *SampleDataEnd;
    DWORD  SampleDataSize;
    BYTE  *WaveDataEnd;
    INT    SampleLoopsNum;
    void  *pSampleLoop;
    DWORD  NewDataSize;
    UBOOL  NoiseGate;
};

// The files that hold the streamed sounds of each package, as versus_sound_package_files.h has
// them.
struct FPackagedSound {
    USound *Sound;
    DWORD   Start;
    DWORD   DataStart;
    DWORD   DataEnd;
    INT     Format;
};
enum { SOUNDFORMAT_Vorbis = 1 };

struct FSoundReader {
    UBOOL bFree;
    DWORD Position;
    INT   SoundIndex;
    void *Decoder;
    void *Source;
};
enum { NUM_READERS = 13 };

class FSoundPackageFiles {
public:
    INT Open(USound *Sound);                            // RVA 0x20e2d0
    DWORD ReadHeader(INT Id, TArray<BYTE> &Data);       // RVA 0x20e570
    void GetInfo(INT Id, _WORD *Channels, DWORD *Rate, FLOAT *Duration);    // RVA 0x20e660
    UBOOL IsVorbis(INT Id)
    {
        if (Id > NUM_READERS)
            return 0;
        return Sounds(Readers[Id - 1].SoundIndex).Format == SOUNDFORMAT_Vorbis;
    }

    BYTE                   unk_0[0x20];
    TArray<FPackagedSound> Sounds;
    BYTE                   unk_2c[0xc];
    FSoundReader           Readers[NUM_READERS];
};
extern FSoundPackageFiles GSoundPackageFiles;           // RVA 0x397bf0

#define STREAM_BUFFER_BYTES 0x10000
#define STREAM_CHUNK_BYTES 0x4000

// FSoundDevice::CreateSource
UBOOL FSoundDevice::CreateSource(FSoundSource *Source)
{
    HRESULT Result;
    if (Source->Flags & SOURCE_Stream) {
        FSoundStream *Stream = &Streams(Source->Sound->Handle - 1);
        if (Stream->Buffer)
            return 0;
        INT Id = GSoundPackageFiles.Open(Source->Sound);
        if (!Id) {
            Streams(Source->Sound->Handle - 1).bReserved = 0;
            Source->Sound->Handle = 0;
            return 0;
        }
        WAVEFORMATEX Format;
        memset(&Format, 0, sizeof(Format));
        if (GSoundPackageFiles.IsVorbis(Id)) {
            GSoundPackageFiles.GetInfo(Id, &Format.nChannels, &Format.nSamplesPerSec,
                                       &Source->Sound->Duration);
            Format.wFormatTag = WAVE_FORMAT_PCM;
            Format.wBitsPerSample = 16;
            Format.nBlockAlign = Format.nChannels * 2;
            Format.nAvgBytesPerSec = Format.nBlockAlign * Format.nSamplesPerSec;
        } else {
            TArray<BYTE> Header;
            // FAKEMATCH: the original statement is not known, most likely an inlined call that
            // empties the array. This one repeats the constructor's store where retail has it.
            Header.ArrayNum = 0;
            GSoundPackageFiles.ReadHeader(Id, Header);
            FWaveModInfo Info;
            Info.ReadWaveInfo(Header);
            INT BitsPerSec = *Info.pBitsPerSample * *Info.pChannels * *Info.pSamplesPerSec;
            if (BitsPerSec)
                Source->Sound->Duration = *Info.pWaveDataSize * 8.f / BitsPerSec;
            Format.wFormatTag = WAVE_FORMAT_PCM;
            Format.nChannels = *Info.pChannels;
            Format.nSamplesPerSec = *Info.pSamplesPerSec;
            Format.wBitsPerSample = *Info.pBitsPerSample;
            Format.nBlockAlign = (Format.wBitsPerSample >> 3) * Format.nChannels;
            Format.nAvgBytesPerSec = Format.nBlockAlign * Format.nSamplesPerSec;
        }
        Stream->Flags = Source->Flags;
        Stream->FileIndex = Id;
        Stream->unk_20 = new BYTE[STREAM_CHUNK_BYTES];
        Stream->unk_14 = 0;
        DSBUFFERDESC Desc;
        appMemzero(&Desc, sizeof(Desc));
        Desc.dwSize = sizeof(Desc);
        if (Stream->Flags & SOURCE_Unpositioned)
            Desc.dwFlags = DSCAPS_PLAIN | (bHardware ? 0 : DSBCAPS_LOCSOFTWARE);
        else
            Desc.dwFlags = DSCAPS_POSITIONED | (bHardware ? 0 : DSBCAPS_LOCSOFTWARE);
        Desc.guid3DAlgorithm = GUID_NULL;
        Desc.dwBufferBytes = STREAM_BUFFER_BYTES;
        Desc.lpwfxFormat = &Format;
        Result = DirectSound->CreateSoundBuffer(&Desc, &Stream->Buffer, 0);
        if (FAILED(Result))
            ReportSoundError(Result);
        Source->Buffer = Streams(Source->Sound->Handle - 1).Buffer;
        Stream->Frequency = Format.nSamplesPerSec;
        Stream->bPlaying = 1;
        Stream->State = SOURCESTATE_Paused;
    } else {
        DSBUFFERDESC Desc;
        appMemzero(&Desc, sizeof(Desc));
        Desc.dwSize = sizeof(Desc);
        if (Source->Flags & SOURCE_Unpositioned)
            Desc.dwFlags = DSCAPS_PLAIN | (bHardware ? 0 : DSBCAPS_LOCSOFTWARE);
        else
            Desc.dwFlags = DSCAPS_POSITIONED | (bHardware ? 0 : DSBCAPS_LOCSOFTWARE);
        Desc.guid3DAlgorithm = GUID_NULL;
        Desc.dwBufferBytes = Samples(Source->Sound->Handle - 1).DataBytes;
        Desc.lpwfxFormat = (WAVEFORMATEX *)&Samples(Source->Sound->Handle - 1).FormatTag;
        Result = DirectSound->CreateSoundBuffer(&Desc, &Source->Buffer, 0);
        if (FAILED(Result)) {
            ReportSoundError(Result);
            while (unk_40.Num()) {
                unk_40(0)->Release();
                unk_40.Remove(1);
                Result = DirectSound->CreateSoundBuffer(&Desc, &Source->Buffer, 0);
                if (SUCCEEDED(Result))
                    break;
            }
            if (FAILED(Result))
                ReportSoundError(Result);
        }
        if (!Source->Buffer)
            return 0;
    }
    if (!(Source->Flags & SOURCE_Unpositioned)) {
        Source->Buffer3D = 0;
        Result = Source->Buffer->QueryInterface(IID_IDirectSound3DBuffer,
                                                (void **)&Source->Buffer3D);
        if (FAILED(Result))
            ReportSoundError(Result);
        DS3DBUFFER Parameters;
        Parameters.dwSize = sizeof(Parameters);
        Source->Buffer3D->GetAllParameters(&Parameters);
        Parameters.dwMode = DS3DMODE_NORMAL;
        Source->Buffer3D->SetAllParameters(&Parameters, DS3D_IMMEDIATE);
        Result = Source->Buffer->QueryInterface(IID_IKsPropertySet, (void **)&Source->EAX);
        if (FAILED(Result))
            ReportSoundError(Result);
    }
    if (!(Source->Flags & SOURCE_Stream)) {
        // FAKEMATCH: the original uses Buffer once more after the call in a way that leaves no
        // code. This test stands for it.
        IDirectSoundBuffer *Buffer = Source->Buffer;
        if (!FillSoundBuffer(Buffer, 0, Samples(Source->Sound->Handle - 1).Data,
                             Samples(Source->Sound->Handle - 1).DataBytes) && !Buffer)
            return 1;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
UBOOL Driver_CreateSource(FSoundDevice *Device, FSoundSource *Source, FSoundSource *Other)
{
    Escape(&GMalloc);
    return Device->CreateSource(Source) + Device->CreateSource(Other);
}
