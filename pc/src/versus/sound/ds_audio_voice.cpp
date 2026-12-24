// ds_audio_voice.cpp -- voice chat capture and playback through DirectSound and Speex
//
// The original file is DS\DSAudioVoice.cpp by its trace string. It was compiled without
// optimisation.
#include "ds_audio_voice.h"
#include "../core/core_globals.h"
#include "../lib/directx/directsound_guids.h"
#include "../lib/speex/modes.h"

enum { DSBCAPS_LOCSOFTWARE = 0x8, DSBCAPS_CTRLVOLUME = 0x80 };

// The bytes AddCaptured has already put into the frame it is filling.
static INT GPartialBytes;

DWORD __stdcall VoiceCaptureThread(void *Parameter);

// guess: the level, reached here through the player's actor. The method names are invented.
class ULevel {
public:
    INT SendVoiceData(const BYTE *Data, INT Count);
    DWORD ReceiveVoiceData(BYTE *Data, INT Count);

    BYTE   unk_0[0x190];
    DOUBLE TimeSeconds;
};

// guess: an actor. Only the virtual function in slot 79 and the level are read here.
class AActor {
public:
    ULevel *GetLevel();
};

class APlayerController;

// The player controller. The event is the script function ServerChangeVoiceChatter.
class UnkType_10b0b070 {
public:
#define SLOTS_10(n) virtual void Unk_##n##0(); virtual void Unk_##n##1(); \
    virtual void Unk_##n##2(); virtual void Unk_##n##3(); virtual void Unk_##n##4(); \
    virtual void Unk_##n##5(); virtual void Unk_##n##6(); virtual void Unk_##n##7(); \
    virtual void Unk_##n##8(); virtual void Unk_##n##9();
    SLOTS_10(0) SLOTS_10(1) SLOTS_10(2) SLOTS_10(3)
    SLOTS_10(4) SLOTS_10(5) SLOTS_10(6)
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual AActor *UnkSlot79();        // +0x13c
    void eventServerChangeVoiceChatter(APlayerController *Player, UBOOL Add);
};

// The local player.
class UnkPlayer {
public:
    BYTE              unk_0[0x30];
    UnkType_10b0b070 *Actor;
};

// The engine. Slot 49 returns the local player.
class UnkEngine {
public:
    SLOTS_10(0) SLOTS_10(1) SLOTS_10(2) SLOTS_10(3)
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual UnkPlayer *UnkSlot49();     // +0xc4
};

extern UnkEngine *GVoiceEngine;

// Has an empty body: a log call compiled out. The name is invented.
void LogVoiceEvent();

// VoiceDebugReport
void VoiceDebugReport(INT)
{
}

// EnumVoiceDevice
// The callback of DirectSoundCaptureEnumerateW: keeps the identifiers of up to 20 devices.
int __stdcall EnumVoiceDevice(GUID *Id, const TCHAR *Description, const TCHAR *Module,
                              void *Context)
{
    GUID *Device = 0;

    if (Id) {
        if (GVoiceDeviceCount >= 20)
            return 1;
        Device = &GVoiceDevices[GVoiceDeviceCount];
        GVoiceDeviceCount++;
        *Device = *Id;
    } else {
        if (GVoiceDeviceCount >= 20)
            return 1;
        Device = &GVoiceDevices[GVoiceDeviceCount];
        GVoiceDeviceCount++;
    }
    return 1;
}

// RestoreBuffer
// Restores a lost DirectSound buffer, waiting for the device. Returns 0 when it was lost.
HRESULT RestoreBuffer(IDirectSoundBuffer *Buffer, INT *bRestored)
{
    HRESULT hr;
    DWORD Status;

    if (bRestored)
        *bRestored = 0;
    if (Buffer == 0)
        return 1;
    if ((hr = Buffer->GetStatus(&Status)) < 0)
        return DXTraceW("DS\\DSAudioVoice.cpp", 186, hr, L"GetStatus", 1);
    if (Status & 2) {
        do {
            hr = Buffer->Restore();
            if (hr == (HRESULT)0x88780096)
                Sleep(10);
        } while ((hr = Buffer->Restore()) != 0);
        if (bRestored)
            *bRestored = 1;
        return 0;
    }
    return 1;
}

// VoiceCaptureThread
// Services the playback buffers and the capture buffer each time a capture notification fires.
DWORD __stdcall VoiceCaptureThread(void *Parameter)
{
    FVoiceChat *VoiceChat = (FVoiceChat *)Parameter;
    HANDLE Triggers[5];
    INT bEnd;
    DWORD Reason;

    Triggers[0] = VoiceChat->StopEvent;
    Triggers[1] = VoiceChat->CaptureEvent;
    bEnd = 0;
    while (!bEnd) {
        Reason = WaitForMultipleObjects(2, Triggers, 0, 0xffffffff);
        switch (Reason) {
        case 0:
            bEnd = 1;
            break;
        case 1:
            VoiceChat->Outputs[0].Update();
            VoiceChat->Outputs[1].Update();
            VoiceChat->Outputs[2].Update();
            VoiceChat->Outputs[3].Update();
            if (VoiceChat->IsStarted() && VoiceChat->CanCapture())
                VoiceChat->Capture();
            break;
        case 0x102:
            VoiceDebugReport(0);
            break;
        case 0xffffffff:
            VoiceDebugReport(0);
            break;
        default:
            VoiceDebugReport(0);
            break;
        }
    }
    return 0;
}

// FVoiceChat::FVoiceChat
// Clears the channels, creates the encoder, links the captured frames into a ring and starts the
// capture thread.
FVoiceChat::FVoiceChat(FVoiceSubsystem *InSubsystem) : FVoiceBuffer(this)
{
    INT i;
    INT Rate;
    INT On;
    DWORD Id;

    Subsystem = InSubsystem;
    bStarted = 0;
    DeviceFlags = 0;
    appMemzero(Channels, sizeof(Channels));
    for (i = 0; i < VOICE_CHANNELS; i++)
        Channels[i].ChatterId = 0xffff;
    speex_bits_init(&EncoderBits);
    Encoder = speex_encoder_init(&speex_nb_mode);
    Rate = 3950;
    speex_encoder_ctl(Encoder, SPEEX_SET_ABR, &Rate);
    On = 1;
    speex_encoder_ctl(Encoder, SPEEX_SET_VAD, &On);
    speex_encoder_ctl(Encoder, SPEEX_SET_DTX, &On);
    appMemzero(GVoiceDevices, sizeof(GVoiceDevices));
    GVoiceDeviceCount = 0;
    FrameCount = 0;
    for (i = 0; i < 10; i++) {
        Frames[i].Index = i;
        Frames[i].bFilled = 0;
        Frames[i].Next = &Frames[i + 1];
        memset(Frames[i].Samples, 0, VOICE_FRAME_SAMPLES);
    }
    Frames[i - 1].Next = Frames;
    WriteFrame = Frames;
    ReadFrame = Frames;
    ReadPosition = 0;
    CaptureDevice = 0;
    memset(&Format, 0, sizeof(Format));
    CaptureBuffer = 0;
    NotifyBytes = 0;
    CaptureBytes = 0;
    NextOffset = 0;
    Notify = 0;
    memset(Positions, 0, sizeof(Positions));
    CaptureEvent = CreateEventW(0, 0, 0, 0);
    Outputs = new FVoiceOutput[VOICE_CHANNELS];
    for (i = 0; i < VOICE_CHANNELS; i++)
        Outputs[i].Subsystem = InSubsystem;
    StopEvent = CreateEventW(0, 0, 0, 0);
    Thread = CreateThread(0, 0x7800, VoiceCaptureThread, this, 0, &Id);
    SetThreadPriority(Thread, 2);
}

// FVoiceChat::~FVoiceChat
// Stops the thread and releases the buffers and the capture device.
FVoiceChat::~FVoiceChat()
{
    SetEvent(StopEvent);
    WaitForSingleObject(Thread, 0xffffffff);
    CloseHandle(Thread);
    CloseHandle(StopEvent);
    delete[] Outputs;
    Outputs = 0;
    CloseHandle(CaptureEvent);
    if (Notify)
        Notify->Release();
    Notify = 0;
    if (CaptureBuffer)
        CaptureBuffer->Release();
    CaptureBuffer = 0;
    if (CaptureDevice)
        CaptureDevice->Release();
    CaptureDevice = 0;
}

// FVoiceChat::SetBitRate
void FVoiceChat::SetBitRate(INT Quality)
{
    INT Rate = Quality * 1000 + 4000;

    speex_encoder_ctl(Encoder, SPEEX_SET_ABR, &Rate);
}

// FVoiceChat::AddCaptured
// Cuts captured sound into frames; a rest shorter than a frame waits for the next call.
void FVoiceChat::AddCaptured(BYTE *Data, INT Count)
{
    INT Offset = 0;

    if (GPartialBytes) {
        if (Count >= VOICE_FRAME_BYTES - GPartialBytes) {
            memcpy((BYTE *)WriteFrame->Samples + GPartialBytes, Data,
                   VOICE_FRAME_BYTES - GPartialBytes);
            FrameCount++;
            WriteFrame->bFilled = 1;
            WriteFrame = WriteFrame->Next;
            Count -= VOICE_FRAME_BYTES - GPartialBytes;
            Offset += VOICE_FRAME_BYTES - GPartialBytes;
            GPartialBytes = 0;
        } else {
            memcpy((BYTE *)WriteFrame->Samples + GPartialBytes, Data, Count);
            GPartialBytes += Count;
            Count = 0;
        }
    }
    while (Count >= VOICE_FRAME_BYTES) {
        if (WriteFrame->bFilled == 0) {
            memcpy(WriteFrame->Samples, Data + Offset, VOICE_FRAME_BYTES);
            FrameCount++;
            WriteFrame->bFilled = 1;
            WriteFrame = WriteFrame->Next;
            Count -= VOICE_FRAME_BYTES;
            Offset += VOICE_FRAME_BYTES;
        } else {
            return;
        }
    }
    if (Count && WriteFrame->bFilled == 0) {
        memcpy(WriteFrame->Samples, Data + Offset, Count);
        GPartialBytes = Count;
    }
}

// FVoiceChat::GetCaptured
// Takes the oldest captured frame. Returns -1 when there is none.
INT FVoiceChat::GetCaptured(BYTE *Dest, INT Count)
{
    if (ReadFrame->bFilled == 1) {
        memcpy(Dest, ReadFrame->Samples, Count);
        FrameCount--;
        ReadFrame->bFilled = 0;
        ReadFrame = ReadFrame->Next;
        return 0;
    }
    return -1;
}

// FVoiceChat::Capture
// Reads what the capture buffer gained since the previous call.
INT FVoiceChat::Capture()
{
    DWORD CaptureOffset;
    DWORD SafePosition;
    INT Moved;
    INT Ready;
    void *Head;
    void *Upper;
    DWORD HeadLength;
    DWORD Size2;
    BYTE Captured[VOICE_CAPTURE_BYTES];

    if (CaptureBuffer == 0)
        return -1;
    CaptureBuffer->GetCurrentPosition(&CaptureOffset, &SafePosition);
    Moved = CaptureOffset - GLastCapture;
    if (Moved < 0)
        Moved += CaptureBytes;
    Ready = SafePosition - GLastRead;
    if (Ready < 0)
        Ready += CaptureBytes;
    if (Ready <= 0)
        return -1;
    GLastCapture = CaptureOffset;
    GLastRead = SafePosition;
    if (CaptureBuffer->Lock(NextOffset, Ready, &Head, &HeadLength, &Upper, &Size2, 0) < 0) {
        VoiceDebugReport(0);
        return -1;
    }
    if ((INT)(HeadLength + Size2) <= VOICE_CAPTURE_BYTES) {
        memcpy(Captured, Head, HeadLength);
        if (Upper)
            memcpy(Captured + HeadLength, Upper, Size2);
    }
    CaptureBuffer->Unlock(Head, HeadLength, Upper, Size2);
    NextOffset += HeadLength + Size2;
    NextOffset %= CaptureBytes;
    if ((INT)(HeadLength + Size2) <= VOICE_CAPTURE_BYTES)
        AddCaptured(Captured, HeadLength + Size2);
    return 0;
}

// FVoiceChat::OpenChannel
// Gives a speaker a free channel with a message queue and a decoder.
INT FVoiceChat::OpenChannel(_WORD ChatterId)
{
    FVoiceChannel *Slot = 0;
    INT i;
    INT Length;

    if (!IsStarted()) {
        VoiceDebugReport(0);
        return -1;
    }
    for (i = 0; i < VOICE_CHANNELS; i++) {
        if (Channels[i].Data == 0) {
            Slot = &Channels[i];
            break;
        }
    }
    if (Slot) {
        Slot->ChatterId = ChatterId;
        Length = VOICE_QUEUE_BYTES;
        Slot->Data = (BYTE *)GMalloc->Malloc(Length, L"VOICECHAT");
        Slot->Read = Slot->Data;
        Slot->Write = Slot->Data;
        Slot->Count = 0;
        speex_bits_init(&Slot->Bits);
        Slot->Decoder = speex_decoder_init(&speex_nb_mode);
    }
    return 0;
}

// FVoiceChat::CloseChannel
INT FVoiceChat::CloseChannel(_WORD ChatterId)
{
    INT Index;
    FVoiceChannel *Slot;

    if (!IsStarted()) {
        VoiceDebugReport(0);
        return -1;
    }
    Index = FindChannel(ChatterId);
    if (Index < VOICE_CHANNELS) {
        Slot = &Channels[Index];
        GMalloc->Free(Slot->Data);
        appMemzero(Slot, sizeof(FVoiceChannel));
        Slot->ChatterId = 0xffff;
    }
    return 0;
}

// FVoiceChat::GetWritePointer
// Where the next message of a channel goes, behind its header byte; null when the queue is full.
BYTE *FVoiceChat::GetWritePointer(INT Channel)
{
    FVoiceChannel *C = &Channels[Channel];

    if (C->Data == 0 || C->Count == VOICE_QUEUE_BYTES / VOICE_MESSAGE_BYTES)
        return 0;
    return C->Write + 1;
}

// FVoiceChat::AddMessage
// Completes the message the caller wrote at GetWritePointer.
void FVoiceChat::AddMessage(INT Channel, INT Header)
{
    FVoiceChannel *Target = &Channels[Channel];
    BYTE *Limit;

    *Target->Write = Header;
    Target->Write += VOICE_MESSAGE_BYTES;
    Limit = Target->Data + VOICE_QUEUE_BYTES;
    if (Target->Write == Limit)
        Target->Write = Target->Data;
    Target->Count++;
}

// FVoiceChat::GetMessage
// Takes the oldest message of a channel.
BYTE *FVoiceChat::GetMessage(INT Channel, INT *Length)
{
    FVoiceChannel *Target = &Channels[Channel];
    BYTE *Message;
    BYTE *Limit;

    if (Target->Data == 0 || Target->Count == 0)
        return 0;
    Message = Target->Read + 1;
    *Length = *Target->Read;
    Target->Read += VOICE_MESSAGE_BYTES;
    Limit = Target->Data + VOICE_QUEUE_BYTES;
    if (Target->Read == Limit)
        Target->Read = Target->Data;
    Target->Count--;
    return Message;
}

// FVoiceChat::OpenDevice
// Opens the default voice capture device once and tells the server whether that worked.
void FVoiceChat::OpenDevice()
{
    HRESULT hr;
    DWORD Caps[6];                      // never used, but the retail frame has room for it

    if (GVoiceDeviceCount == 0)
        DirectSoundCaptureEnumerateW(EnumVoiceDevice, 0);
    if (DeviceFlags == 0) {
        LogVoiceEvent();
        DeviceFlags = 0;
        hr = DirectSoundCaptureCreate8(&DSDEVID_DefaultVoiceCapture, &CaptureDevice, 0);
        if (hr >= 0) {
            if (Open() == 0) {
                DeviceFlags |= 1;
                LogVoiceEvent();
                GVoiceEngine->UnkSlot49()->Actor->eventServerChangeVoiceChatter(
                    (APlayerController *)GVoiceEngine->UnkSlot49()->Actor, 1);
            }
        } else {
            LogVoiceEvent();
            GVoiceEngine->UnkSlot49()->Actor->eventServerChangeVoiceChatter(
                (APlayerController *)GVoiceEngine->UnkSlot49()->Actor, 0);
        }
    }
}

// FVoiceChat::Start
// Starts the chat; the first four seconds are not captured.
void FVoiceChat::Start()
{
    UnkPlayer *LocalPlayer;
    ULevel *Map;

    if (IsStarted())
        return;
    bStarted = 1;
    if (GVoiceEngine) {
        LocalPlayer = GVoiceEngine->UnkSlot49();
        if (LocalPlayer && LocalPlayer->Actor && LocalPlayer->Actor->UnkSlot79()) {
            Map = LocalPlayer->Actor->UnkSlot79()->GetLevel();
            StartTime = Map->TimeSeconds + 4.0;
        } else {
            StartTime = 0.f;
        }
    } else {
        StartTime = 0.f;
    }
}

// FVoiceChat::CanCapture
// Whether the start delay is over.
UBOOL FVoiceChat::CanCapture()
{
    UnkPlayer *LocalPlayer;
    ULevel *Map;

    if (GVoiceEngine) {
        LocalPlayer = GVoiceEngine->UnkSlot49();
        if (LocalPlayer && LocalPlayer->Actor && LocalPlayer->Actor->UnkSlot79()) {
            Map = LocalPlayer->Actor->UnkSlot79()->GetLevel();
            return StartTime < Map->TimeSeconds;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

// FVoiceChat::Stop
// Frees every channel.
void FVoiceChat::Stop()
{
    FVoiceChannel *Slot;

    for (INT i = 0; i < VOICE_CHANNELS; i++) {
        Slot = &Channels[i];
        if (Slot->Data)
            GMalloc->Free(Slot->Data);
    }
    appMemzero(Channels, sizeof(Channels));
    bStarted = 0;
}

// FVoiceChat::FindChannel
// The channel of a speaker, or VOICE_CHANNELS.
DWORD FVoiceChat::FindChannel(_WORD ChatterId)
{
    for (DWORD i = 0; i < VOICE_CHANNELS; i++) {
        if (Channels[i].ChatterId == ChatterId)
            return i;
    }
    return VOICE_CHANNELS;
}

// FVoiceChat::Send
INT FVoiceChat::Send(BYTE *Data, INT Count)
{
    ULevel *Level;

    if (!IsStarted())
        return 0;
    Level = GVoiceEngine->UnkSlot49()->Actor->UnkSlot79()->GetLevel();
    return Level->SendVoiceData(Data, Count);
}

// FVoiceChat::SendCaptured
// Encodes and sends the captured frames that contain a voice, until the network buffer is full.
INT FVoiceChat::SendCaptured()
{
    BYTE *Frame;
    BYTE Payload[63];
    INT Status;
    INT MessageLength;
    INT Bytes;

    if (!IsStarted())
        return 0;
    if (DeviceFlags & 1) {
        Fill();
        Frame = GetFrame();
        while (Frame) {
            Status = 62;
            MessageLength = 0;
            if (DetectVoice(Frame)) {
                speex_bits_reset(&EncoderBits);
                speex_encode(Encoder, (SWORD *)Frame, &EncoderBits);
                Bytes = speex_bits_write(&EncoderBits, (char *)Payload + 1, 62);
                MessageLength = Bytes + 1;
                Payload[0] = Subsystem->ChatterId;
                Status = Send(Payload, MessageLength);
            }
            if (Status >= 62)
                Frame = GetFrame();
            else
                Frame = 0;
        }
    }
    return 0;
}

// FVoiceChat::Receive
// Plays the frames received so far, then sorts the arrived messages into the channels.
INT FVoiceChat::Receive()
{
    ULevel *Level;
    INT Data[2];                     // never used, but the retail frame has room for it
    BYTE Who;
    INT Target;
    BYTE *Write;
    BYTE Temp[64];
    INT Total;
    INT bOk;
    BYTE Tag;
    INT NumBits;

    Level = GVoiceEngine->UnkSlot49()->Actor->UnkSlot79()->GetLevel();
    if (DeviceFlags & 1) {
        Decode();
        while (Level->ReceiveVoiceData(&Who, 1)) {
            Target = FindChannel(Who);
            Write = 0;
            if (Target < VOICE_CHANNELS) {
                Outputs[Target].bReceived = 1;
                Write = GetWritePointer(Target);
                if (Write == 0)
                    LogVoiceEvent();
            } else {
                LogVoiceEvent();
            }
            if (Write == 0)
                Write = Temp;
            bOk = Level->ReceiveVoiceData(Write, 1);
            Total = 0;
            if (bOk) {
                Tag = *Write;
                NumBits = Tag >> 3;
                speex_mode_query(&speex_nb_mode, SPEEX_SUBMODE_BITS_PER_FRAME, &NumBits);
                if (NumBits == -1) {
                    bOk = 0;
                } else {
                    Total = (NumBits >> 3) + ((NumBits & 7) != 0);
                    bOk = Level->ReceiveVoiceData(Write + 1, Total - 1);
                }
            }
            if (Write != Temp) {
                if (bOk) {
                    AddMessage(Target, Total);
                } else {
                    Level->ReceiveVoiceData(0, 0);
                    LogVoiceEvent();
                }
            }
        }
    } else {
        Level->ReceiveVoiceData(0, 0);
    }
    return 0;
}

// FVoiceChat::Tick
INT FVoiceChat::Tick()
{
    OpenDevice();
    SendCaptured();
    Receive();
    return 0;
}

// FVoiceChat::CreateCaptureBuffer
// Creates the 8 kHz mono capture buffer, its five notifications and the playback buffers.
INT FVoiceChat::CreateCaptureBuffer()
{
    DSCBUFFERDESC dscbd;
    INT i;

    if (CaptureBuffer)
        CaptureBuffer->Release();
    CaptureBuffer = 0;
    if (CaptureDevice) {
        Format.wFormatTag = 1;
        Format.nChannels = 1;
        Format.nSamplesPerSec = 8000;
        Format.wBitsPerSample = 16;
        Format.nBlockAlign = Format.wBitsPerSample / 8 * Format.nChannels;
        Format.nAvgBytesPerSec = Format.nBlockAlign * Format.nSamplesPerSec;
        Format.cbSize = 0;
        NotifyBytes = VOICE_FRAME_BYTES;
        NotifyBytes -= NotifyBytes % Format.nBlockAlign;
        CaptureBytes = NotifyBytes * VOICE_NOTIFICATIONS;
        memset(&dscbd, 0, sizeof(dscbd));
        dscbd.dwSize = sizeof(dscbd);
        dscbd.dwBufferBytes = CaptureBytes;
        dscbd.lpwfxFormat = &Format;
        if (CaptureDevice->CreateCaptureBuffer(&dscbd, &CaptureBuffer, 0) < 0) {
            VoiceDebugReport(0);
            return -1;
        }
        if (CaptureBuffer->QueryInterface(IID_IDirectSoundNotify, (void **)&Notify) < 0) {
            VoiceDebugReport(0);
            return -1;
        }
        for (i = 0; i < VOICE_NOTIFICATIONS; i++) {
            Positions[i].dwOffset = NotifyBytes * i + NotifyBytes - 2;
            Positions[i].hEventNotify = CaptureEvent;
        }
        if (Notify->SetNotificationPositions(VOICE_NOTIFICATIONS, Positions) < 0) {
            VoiceDebugReport(0);
            return -1;
        }
    }
    for (i = 0; i < VOICE_CHANNELS; i++)
        Outputs[i].CreateBuffer();
    return 0;
}

// FVoiceChat::StartCapture
INT FVoiceChat::StartCapture()
{
    if (CaptureBuffer == 0)
        return 0;
    CaptureBuffer->GetCurrentPosition(&NextOffset, 0);
    NextOffset -= NextOffset % NotifyBytes;
    CaptureBuffer->Start(1);
    CaptureBuffer->GetCurrentPosition(0, &ReadPosition);
    return 0;
}

// FVoiceChat::GetSamples
// Fills Dest with whole captured frames and stores the number of bytes written.
INT FVoiceChat::GetSamples(BYTE *Dest, INT *Count)
{
    INT Written = 0;

    while (Written < *Count) {
        if (GetCaptured(Dest + Written, VOICE_FRAME_BYTES))
            break;
        Written += VOICE_FRAME_BYTES;
    }
    *Count = Written;
    return 0;
}

// FVoiceChat::SetVolume
void FVoiceChat::SetVolume(FLOAT Volume)
{
    if (Outputs) {
        for (INT i = 0; i < VOICE_CHANNELS; i++)
            Outputs[i].SetVolume(Volume);
    }
}

// FVoiceBuffer::FVoiceBuffer
FVoiceBuffer::FVoiceBuffer(FVoiceChat *InChat)
{
    QuietFrames = 0;
    Read = Ring;
    Write = Ring;
    Count = 0;
    unk_8d0 = 0;
    Chat = InChat;
}

// FVoiceBuffer::~FVoiceBuffer
FVoiceBuffer::~FVoiceBuffer()
{
}

// FVoiceBuffer::Open
// Creates the capture and playback buffers and starts them.
INT FVoiceBuffer::Open()
{
    INT i;

    if (Chat->CreateCaptureBuffer()) {
        VoiceDebugReport(0);
        return -1;
    }
    if (Chat->StartCapture()) {
        VoiceDebugReport(0);
        return -1;
    }
    for (i = 0; i < VOICE_CHANNELS; i++) {
        if (Chat->Outputs[i].Reset()) {
            VoiceDebugReport(0);
            return -1;
        }
    }
    return 0;
}

// FVoiceBuffer::GetFrame
// Takes one frame out of the ring, or null when less than a frame is ready.
BYTE *FVoiceBuffer::GetFrame()
{
    BYTE *Limit = Ring + sizeof(Ring);
    INT Room;
    BYTE *Frame;

    if (Count == 0)
        return 0;
    if (Read < Write)
        Room = Write - Read;
    else
        Room = Limit - Read;
    if (Room < VOICE_FRAME_BYTES)
        return 0;
    Frame = Read;
    Read += VOICE_FRAME_BYTES;
    Count -= VOICE_FRAME_BYTES;
    if (Read == Limit)
        Read = Ring;
    return Frame;
}

// FVoiceBuffer::Fill
// Reads as many captured bytes as fit before the read position or the end of the ring.
void FVoiceBuffer::Fill()
{
    BYTE *End = Ring + VOICE_RING_BYTES;
    INT Free;

    if (Count == VOICE_RING_BYTES)
        return;
    if (Write >= Read)
        Free = End - Write;
    else
        Free = Read - Write;
    if (Chat->GetSamples(Write, &Free)) {
        VoiceDebugReport(0);
        return;
    }
    if (Free == 0)
        return;
    Write += Free;
    Count += Free;
    if (Write == End)
        Write = Ring;
}

// FVoiceBuffer::DetectVoice
// Passes a frame that has a loud sample, and up to five quiet frames behind it.
BYTE *FVoiceBuffer::DetectVoice(BYTE *Frame)
{
    SWORD *Sample = (SWORD *)Frame;
    SWORD *End = (SWORD *)(Frame + VOICE_FRAME_BYTES);

    for (; Sample < End; Sample++) {
        if (abs(*Sample) > 2000) {
            QuietFrames = 0;
            return Frame;
        }
    }
    if (QuietFrames < 5) {
        QuietFrames++;
        return Frame;
    }
    return 0;
}

// FVoiceBuffer::Decode
// Decodes the queued messages of every channel and starts or stops its playback.
void FVoiceBuffer::Decode()
{
    INT i;
    void *DecoderState;
    SpeexBits *Speex;
    INT Len;
    BYTE *Payload;
    INT Status;

    for (i = 0; i < VOICE_CHANNELS; i++) {
        DecoderState = Chat->GetDecoder(i);
        Speex = Chat->GetBits(i);
        Payload = Chat->GetMessage(i, &Len);
        while (Payload) {
            speex_bits_read_from(Speex, (char *)Payload, Len);
            Status = speex_decode(DecoderState, Speex, Decoded);
            if (Status < 0) {
                LogVoiceEvent();
                break;
            }
            Chat->Outputs[i].AddFrame((BYTE *)Decoded, VOICE_FRAME_BYTES);
            Payload = Chat->GetMessage(i, &Len);
        }
        if (Chat->Outputs[i].bPlaying && Chat->Outputs[i].FrameCount == 0) {
            Chat->Outputs[i].Buffer->Stop();
            Chat->Outputs[i].bPlaying = 0;
        } else if (Chat->Outputs[i].bPlaying == 0 && Chat->Outputs[i].FrameCount) {
            Chat->Outputs[i].Buffer->Play(0, 0, 1);
            Chat->Outputs[i].bPlaying = 1;
        }
    }
}

// FVoiceOutput::FVoiceOutput
// Links the frames into a ring.
FVoiceOutput::FVoiceOutput()
{
    for (INT i = 0; i < VOICE_OUTPUT_FRAMES; i++) {
        Frames[i].Index = i;
        Frames[i].bFilled = 0;
        Frames[i].Next = &Frames[i + 1];
        memset(Frames[i].Samples, 0, VOICE_FRAME_SAMPLES);
    }
    Frames[i - 1].Next = &Frames[0];
    WriteFrame = &Frames[0];
    ReadFrame = &Frames[0];
    unk_10 = 0;
    Buffer = 0;
    NextOffset = 0;
    FrameCount = 0;
    NotifyBytes = 0;
    bReceived = 0;
    bPlaying = 0;
    LastPlay = 0;
    LastWrite = 0;
    Remainder = 0;
    DeviceVolume = 0;
}

// FVoiceOutput::~FVoiceOutput
FVoiceOutput::~FVoiceOutput()
{
    if (Buffer)
        Buffer->Release();
    Buffer = 0;
}

// FVoiceOutput::Update
// Refills the part of the sound buffer that has been played.
INT FVoiceOutput::Update()
{
    void *Head;
    void *Upper;
    DWORD FirstBytes;
    DWORD Size2;
    DWORD Current;
    DWORD SafeCursor;
    INT PlayStep;
    INT WriteStep;
    HRESULT hr;

    if (bPlaying == 0)
        return 0;
    Head = Upper = 0;
    FirstBytes = Size2 = 0;
    Buffer->GetCurrentPosition(&Current, &SafeCursor);
    PlayStep = Current - LastPlay;
    if (PlayStep < 0)
        PlayStep += BufferBytes;
    WriteStep = SafeCursor - LastWrite;
    if (WriteStep < 0)
        WriteStep += BufferBytes;
    if (WriteStep <= 0)
        return -1;
    LastPlay = Current;
    LastWrite = SafeCursor;
    hr = Buffer->Lock(NextOffset, WriteStep, &Head, &FirstBytes, &Upper, &Size2, 0);
    if (hr >= 0) {
        GetSamples((BYTE *)Head, FirstBytes);
        if (Upper)
            GetSamples((BYTE *)Upper, Size2);
        Buffer->Unlock(Head, FirstBytes, Upper, Size2);
        NextOffset += FirstBytes + Size2;
        NextOffset %= BufferBytes;
        return 0;
    }
    VoiceDebugReport(0);
    return -1;
}

// FVoiceOutput::AddFrame
void FVoiceOutput::AddFrame(BYTE *Data, INT Count)
{
    if (WriteFrame->bFilled == 0) {
        memcpy(WriteFrame->Samples, Data, VOICE_FRAME_BYTES);
        FrameCount++;
        WriteFrame->bFilled = 1;
        WriteFrame = WriteFrame->Next;
    }
}

// FVoiceOutput::GetSamples
// Copies queued frames to Dest. Clears it and returns -1 when no frame is ready.
INT FVoiceOutput::GetSamples(BYTE *Dest, INT Count)
{
    INT Offset = 0;

    if (Remainder) {
        if (Count >= VOICE_FRAME_BYTES - Remainder) {
            memcpy(Dest, (BYTE *)ReadFrame->Samples + Remainder, VOICE_FRAME_BYTES - Remainder);
            FrameCount--;
            ReadFrame->bFilled = 0;
            ReadFrame = ReadFrame->Next;
            Offset += VOICE_FRAME_BYTES - Remainder;
            Count -= VOICE_FRAME_BYTES - Remainder;
            Remainder = 0;
        } else {
            memcpy(Dest, (BYTE *)ReadFrame->Samples + Remainder, Count);
            Remainder += Count;
            Count = 0;
        }
    }
    while (Count >= VOICE_FRAME_BYTES) {
        if (ReadFrame->bFilled == 1) {
            memcpy(Dest + Offset, ReadFrame->Samples, VOICE_FRAME_BYTES);
            FrameCount--;
            ReadFrame->bFilled = 0;
            ReadFrame = ReadFrame->Next;
            Offset += VOICE_FRAME_BYTES;
            Count -= VOICE_FRAME_BYTES;
        } else {
            memset(Dest, 0, Count);
            return -1;
        }
    }
    if (Count) {
        if (ReadFrame->bFilled == 1) {
            memcpy(Dest + Offset, ReadFrame->Samples, Count);
            Remainder = Count;
        } else {
            memset(Dest, 0, Count);
            return -1;
        }
    }
    return 0;
}

// FVoiceOutput::CreateBuffer
// Makes the sound buffer anew: 8 kHz mono, five notifications long. Returns -1 when
// DirectSound refuses.
INT FVoiceOutput::CreateBuffer()
{
    WAVEFORMATEX Format;
    DSBUFFERDESC Desc;

    if (Buffer)
        Buffer->Release();
    Buffer = 0;
    Format.wFormatTag = 1;
    Format.nChannels = 1;
    Format.nSamplesPerSec = 8000;
    Format.wBitsPerSample = 16;
    Format.nBlockAlign = Format.wBitsPerSample / 8 * Format.nChannels;
    Format.nAvgBytesPerSec = Format.nBlockAlign * Format.nSamplesPerSec;
    Format.cbSize = 0;
    NotifyBytes = VOICE_FRAME_BYTES;
    NotifyBytes -= NotifyBytes % Format.nBlockAlign;
    BufferBytes = NotifyBytes * VOICE_NOTIFICATIONS;
    memset(&Desc, 0, sizeof(Desc));
    Desc.dwSize = sizeof(Desc);
    Desc.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_LOCSOFTWARE;
    Desc.dwBufferBytes = BufferBytes;
    Desc.guid3DAlgorithm = GUID_NULL;
    Desc.lpwfxFormat = &Format;
    if (((IDirectSound *)Subsystem->DirectSound)->CreateSoundBuffer(&Desc, &Buffer, 0) < 0) {
        VoiceDebugReport(0);
        return -1;
    }
    return 0;
}

// FVoiceOutput::Reset
// Silences the sound buffer and applies the subsystem's volume.
INT FVoiceOutput::Reset()
{
    void *pDSLockedBuffer = 0;
    DWORD dwDSLockedBufferSize;
    HRESULT hr;

    hr = RestoreBuffer(Buffer, 0);
    if (hr < 0) {
        VoiceDebugReport(0);
        return -1;
    }
    Buffer->SetCurrentPosition(0);
    unk_10 = 0;
    hr = Buffer->Lock(0, BufferBytes, &pDSLockedBuffer, &dwDSLockedBufferSize, 0, 0, 0);
    if (hr < 0) {
        VoiceDebugReport(0);
        return -1;
    }
    memset(pDSLockedBuffer, 0, dwDSLockedBufferSize);
    Buffer->Unlock(pDSLockedBuffer, dwDSLockedBufferSize, 0, 0);
    NextOffset = 0;
    SetVolume(Subsystem->Volume);
    return 0;
}

// FVoiceOutput::SetVolume
// Converts a linear volume to hundredths of a decibel.
void FVoiceOutput::SetVolume(FLOAT Volume)
{
    INT Decibels;

    if (Volume < 0.00001f)
        Volume = 0.00001f;
    if (Volume > 1.f)
        Volume = 1.f;
    Decibels = (INT)(log(Volume) * 868.589f);
    DeviceVolume = Decibels;
    if (Buffer)
        Buffer->SetVolume(DeviceVolume);
}
