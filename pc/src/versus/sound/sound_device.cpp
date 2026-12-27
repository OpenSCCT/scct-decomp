// sound_device.cpp -- the sounds, streams and voices of the sound device
#include "uniaudio_subsystem.h"
#include "ds_audio_voice.h"
#include "sound_globals.h"
#include "sound_packages.h"
#include "wave_format.h"
#include "wave_mod_info.h"
#include "../core/app_memzero.h"
#include "../core/stream_thread_globals.h"
#include "../engine/engine_globals.h"
#include "../lib/directx/directsound_guids.h"

extern "C" {
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
void *__cdecl memset(void *Dest, int Value, size_t Count);
}
#pragma intrinsic(memset)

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

struct FVoiceSubsystem;

void appMemcpy(void *Dest, const void *Src, INT Count);
void ReportSoundError(HRESULT Result);                  // invented name
bool FillSoundBuffer(IDirectSoundBuffer *Buffer, DWORD Offset, const BYTE *Data, DWORD Bytes);

inline void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete(void *Object) { GMalloc->Free(Object); }

struct APlayerController_eventServerChangeVoiceChatter_Parms {
    APlayerController *Player;
    UBOOL              bEnabled;
};

inline void APlayerController::eventServerChangeVoiceChatter(APlayerController *Player,
                                                             UBOOL bEnabled)
{
    APlayerController_eventServerChangeVoiceChatter_Parms Parms;
    Parms.Player = Player;
    Parms.bEnabled = bEnabled;
    ProcessEvent(FindFunctionChecked(NAME_ServerChangeVoiceChatter, 0), &Parms, 0);
}

// A stream's buffer holds four parts of this size, and one part is read ahead at a time.
enum { STREAM_PART_BITS = 14, STREAM_PART_SIZE = 1 << STREAM_PART_BITS, STREAM_PARTS = 4 };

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
        Stream->Data = new BYTE[STREAM_PART_SIZE];
        Stream->NextPart = 0;
        DSBUFFERDESC Desc;
        appMemzero(&Desc, sizeof(Desc));
        Desc.dwSize = sizeof(Desc);
        if (Stream->Flags & SOURCE_Unpositioned)
            Desc.dwFlags = DSCAPS_PLAIN | (bHardware ? 0 : DSBCAPS_LOCSOFTWARE);
        else
            Desc.dwFlags = DSCAPS_POSITIONED | (bHardware ? 0 : DSBCAPS_LOCSOFTWARE);
        Desc.guid3DAlgorithm = GUID_NULL;
        Desc.dwBufferBytes = (STREAM_PARTS * STREAM_PART_SIZE);
        Desc.lpwfxFormat = &Format;
        Result = DirectSound->CreateSoundBuffer(&Desc, &Stream->Buffer, 0);
        if (FAILED(Result))
            ReportSoundError(Result);
        Source->Buffer = Streams(Source->Sound->Handle - 1).Buffer;
        Stream->Frequency = Format.nSamplesPerSec;
        Stream->Stage = STREAM_Filling;
        Stream->WantedState = SOURCESTATE_Paused;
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

// FSoundDevice::CloseUnusedStreams: closes each stream that has stopped and has no source left.
void FSoundDevice::CloseUnusedStreams()
{
    Listener->CommitDeferredSettings();
    for (INT i = 0; i < Streams.Num(); i++) {
        if (Streams(i).Buffer && Streams(i).Stage == STREAM_Stopped) {
            INT j;
            for (j = 0; j < Sources.Num(); j++) {
                if (Sources(j).Sound && Sources(j).Sound->Handle - 1 == i)
                    break;
            }
            if (j == Sources.Num()) {
                Streams(i).Buffer->Release();
                Streams(i).Buffer = 0;
                GSoundPackageFiles.Close(Streams(i).FileIndex);
                GMalloc->Free(Streams(i).Data);
                appMemzero(&Streams(i), sizeof(FSoundStream));
            }
        }
    }
}

// FillSoundBuffer: writes the samples from this offset on; a ring buffer takes them in two parts.
bool FillSoundBuffer(IDirectSoundBuffer *Buffer, DWORD Offset, const BYTE *Data, DWORD Bytes)
{
    if (Bytes) {
        void *First = 0;
        void *Second = 0;
        DWORD FirstBytes = 0;
        DWORD SecondBytes = 0;
        HRESULT Result = Buffer->Lock(Offset, Bytes, &First, &FirstBytes, &Second, &SecondBytes,
                                      0);
        if (Result < 0) {
            ReportSoundError(Result);
            return false;
        }
        if (FirstBytes)
            appMemcpy(First, Data, FirstBytes);
        if (SecondBytes)
            appMemcpy(Second, Data + FirstBytes, SecondBytes);
        Result = Buffer->Unlock(First, FirstBytes, Second, SecondBytes);
        if (Result < 0) {
            ReportSoundError(Result);
            return false;
        }
    }
    return true;
}

// StreamThreadMain: reads the next part of each stream once the last one plays, and starts, pauses
// and stops the streams. It runs until the device shuts down.
DWORD __stdcall StreamThreadMain(void *Parameter)
{
    TSArray<FSoundStream> &Streams = *(TSArray<FSoundStream> *)Parameter;
    while (!GStopStreamThread) {
        for (INT i = 0; i < Streams.Num(); i++) {
            FSoundStream &Stream = Streams(i);
            if (Stream.Stage != STREAM_Stopped) {
                DWORD Position;
                Stream.Buffer->GetCurrentPosition(&Position, 0);
                INT PlayedPart = Position >> STREAM_PART_BITS;
                if (PlayedPart != Stream.NextPart || Stream.Stage == STREAM_Filling) {
                    DWORD BytesRead = GSoundPackageFiles.Read(Stream.FileIndex, Stream.Data,
                        STREAM_PART_SIZE, 1, 1);
                    if (BytesRead < STREAM_PART_SIZE) {
                        if (Stream.Flags & SOURCE_Loop) {
                            GSoundPackageFiles.Seek(Stream.FileIndex, 0);
                            GSoundPackageFiles.Read(Stream.FileIndex, Stream.Data + BytesRead,
                                STREAM_PART_SIZE - BytesRead, 1, 1);
                        } else {
                            memset(Stream.Data + BytesRead, 0, STREAM_PART_SIZE - BytesRead);
                            if (Stream.Stage != STREAM_Ending && !BytesRead && !Stream.NextPart) {
                                Stream.Stage = STREAM_Ending;
                                Stream.LastPart = Stream.NextPart;
                            }
                        }
                    }
                    FillSoundBuffer(Stream.Buffer, Stream.NextPart << STREAM_PART_BITS,
                        Stream.Data, STREAM_PART_SIZE);
                    Stream.NextPart = (Stream.NextPart + 1) % STREAM_PARTS;
                    if (Stream.Stage == STREAM_Filling && !Stream.NextPart) {
                        Stream.Buffer->SetCurrentPosition(0);
                        Stream.Stage = STREAM_Paused;
                    }
                }
                if (Stream.Stage != Stream.WantedState) {
                    if (Stream.Stage == STREAM_Ending && PlayedPart == Stream.LastPart)
                        Stream.WantedState = SOURCESTATE_Stopped;
                    if (Stream.WantedState == SOURCESTATE_Playing) {
                        if (Stream.Stage == STREAM_Paused) {
                            Stream.Buffer->Play(0, 0, 1);
                            Stream.Stage = STREAM_Playing;
                        }
                    } else if (Stream.WantedState == SOURCESTATE_Paused) {
                        if (Stream.Stage == STREAM_Playing) {
                            Stream.Buffer->Stop();
                            Stream.Stage = STREAM_Paused;
                        }
                    } else if (Stream.WantedState == SOURCESTATE_Stopped) {
                        if (Stream.Stage == STREAM_Playing || Stream.Stage == STREAM_Ending)
                            Stream.Buffer->Stop();
                        Stream.Stage = STREAM_Stopped;
                    }
                }
            }
        }
        Sleep(5);
    }
    return 0;
}

// FSoundDevice::CreateVoice: replaces the voice object and starts it.
UBOOL FSoundDevice::CreateVoice()
{
    delete Voice;
    Voice = 0;
    ChatterId = 0;
    Voice = new FVoiceChat((FVoiceSubsystem *)this);
    Voice->Start();
    return 1;
}

// FSoundDevice::LeaveVoiceChat: tells the server that this player's voices are off, then stops.
void FSoundDevice::LeaveVoiceChat()
{
    ChatterId = 0;
    for (INT i = 0; i < 4; i++) {
        if (Voice && (Voice->DeviceFlags & (1 << i))) {
            APlayerController *Player = GVoiceEngine->GetViewport()->Actor;
            GVoiceEngine->GetViewport()->Actor->eventServerChangeVoiceChatter(Player, 0);
        }
    }
    Chatters.Empty();
    if (Voice)
        Voice->Stop();
}

// FSoundDevice::SetVoiceVolume
void FSoundDevice::SetVoiceVolume(FLOAT Volume)
{
    if (Volume < MIN_VOLUME)
        Volume = MIN_VOLUME;
    else if (Volume > MAX_VOLUME)
        Volume = MAX_VOLUME;
    VoiceVolume = Volume;
    if (Voice)
        Voice->SetVolume(Volume);
}

// Scaffolding for the link, not part of the units; the program takes the allocator's address.
void Escape(FMalloc **Allocator);
void Driver_Voice(FSoundDevice *A, FSoundDevice *B)
{
    Escape(&GMalloc);
    A->CreateVoice();
    B->CreateVoice();
    A->LeaveVoiceChat();
    B->LeaveVoiceChat();
}

void Driver_Streams(FSoundDevice *A, FSoundDevice *B)
{
    Escape(&GMalloc);
    A->CloseUnusedStreams();
    B->CloseUnusedStreams();
}

void Driver_Fill(IDirectSoundBuffer *A, IDirectSoundBuffer *B, DWORD Offset, const BYTE *Data,
                 DWORD Bytes)
{
    FillSoundBuffer(A, Offset, Data, Bytes);
    FillSoundBuffer(B, Offset + 1, Data, Bytes + 1);
}

UBOOL Driver_CreateSource(FSoundDevice *Device, FSoundSource *Source, FSoundSource *Other)
{
    Escape(&GMalloc);
    return Device->CreateSource(Source) + Device->CreateSource(Other);
}
