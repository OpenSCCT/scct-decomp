// versus_ds_audio_voice_link.cpp -- the voice chat functions that call link-time optimised code
//
// Part of the original DS\DSAudioVoice.cpp, compiled without optimisation. These functions pass
// arguments in the registers link-time code generation chose for their optimised callees.
#include "versus_ds_audio_voice.h"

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

// The actor a player controls. The event is the script function ServerChangeVoiceChatter.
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
    void eventServerChangeVoiceChatter(INT Player, INT bEnabled);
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

// FAKEMATCH: FVoiceChat::AddMessage takes its header as an INT. The call in Receive passes a full
// word, but the definition was recorded with a BYTE parameter, which gives the same code there.
class FVoiceMessages : public FVoiceChat {
public:
    void AddMessage(INT Channel, INT Header);
};

// The function at RVA 0x68f20 has an empty body: a log call compiled out.
void UnkLog_10968f20();

int __stdcall EnumVoiceDevice(GUID *Id, const TCHAR *Description, const TCHAR *Module,
                              void *Context);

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
            UnnamedDebugHook_2087a0(0);
            break;
        case 0xffffffff:
            UnnamedDebugHook_2087a0(0);
            break;
        default:
            UnnamedDebugHook_2087a0(0);
            break;
        }
    }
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
        UnnamedDebugHook_2087a0(0);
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
        UnnamedDebugHook_2087a0(0);
        return -1;
    }
    Index = FindChannel(ChatterId);
    if (Index < VOICE_CHANNELS) {
        Slot = &Channels[Index];
        GMalloc->Free(Slot->Data);
        UnkFunc_109042a0(Slot, sizeof(FVoiceChannel));
        Slot->ChatterId = 0xffff;
    }
    return 0;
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
        UnkLog_10968f20();
        DeviceFlags = 0;
        hr = DirectSoundCaptureCreate8(&DSDEVID_DefaultVoiceCapture, &CaptureDevice, 0);
        if (hr >= 0) {
            if (Open() == 0) {
                DeviceFlags |= 1;
                UnkLog_10968f20();
                GVoiceEngine->UnkSlot49()->Actor->eventServerChangeVoiceChatter(
                    (INT)GVoiceEngine->UnkSlot49()->Actor, 1);
            }
        } else {
            UnkLog_10968f20();
            GVoiceEngine->UnkSlot49()->Actor->eventServerChangeVoiceChatter(
                (INT)GVoiceEngine->UnkSlot49()->Actor, 0);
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
                    UnkLog_10968f20();
            } else {
                UnkLog_10968f20();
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
                    static_cast<FVoiceMessages *>(this)->AddMessage(Target, Total);
                } else {
                    Level->ReceiveVoiceData(0, 0);
                    UnkLog_10968f20();
                }
            }
        }
    } else {
        Level->ReceiveVoiceData(0, 0);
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
                UnkLog_10968f20();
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
