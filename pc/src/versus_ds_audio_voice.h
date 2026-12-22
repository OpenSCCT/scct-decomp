// versus_ds_audio_voice.h -- voice chat capture and playback through DirectSound and Speex
//
// The retail strings name the source file, DS\DSAudioVoice.cpp. No string or symbol names its
// classes: FVoiceBuffer, FVoiceChat, FVoiceOutput and their members are invented names. A member
// whose use is not recovered keeps its offset as its name.
#ifndef VERSUS_DS_AUDIO_VOICE_H
#define VERSUS_DS_AUDIO_VOICE_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"

typedef short SWORD;
typedef long HRESULT;
typedef void *HANDLE;

extern "C" void *memset(void *Dest, int Value, unsigned int Count);
extern "C" void *memcpy(void *Dest, const void *Src, unsigned int Count);
extern "C" int abs(int Value);
extern "C" double log(double Value);

// The Win32 functions this file calls.
extern "C" {
__declspec(dllimport) HANDLE __stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                    DWORD(__stdcall *Start)(void *),
                                                    void *Parameter, DWORD Flags, DWORD *Id);
__declspec(dllimport) int __stdcall SetThreadPriority(HANDLE Thread, int Priority);
__declspec(dllimport) int __stdcall SetEvent(HANDLE Event);
__declspec(dllimport) int __stdcall CloseHandle(HANDLE Object);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE Object, DWORD Milliseconds);
__declspec(dllimport) DWORD __stdcall WaitForMultipleObjects(DWORD Count, const HANDLE *Objects,
                                                             int WaitAll, DWORD Milliseconds);
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
}

// The Unicode layer's pointer to CreateEventW.
extern "C" HANDLE(__stdcall *slot_CreateEventW)(void *Attributes, int ManualReset,
                                                int InitialState, const TCHAR *Name);

// The DirectSound declarations this file uses, under the names the DirectX SDK gives them.
struct GUID {
    DWORD Data1;
    _WORD Data2;
    _WORD Data3;
    BYTE  Data4[8];
};

// mmreg.h declares WAVEFORMATEX with one-byte packing: it is 18 bytes.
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

struct DSCBUFFERDESC {
    DWORD         dwSize;
    DWORD         dwFlags;
    DWORD         dwBufferBytes;
    DWORD         dwReserved;
    WAVEFORMATEX *lpwfxFormat;
    DWORD         dwFXCount;
    void         *lpDSCFXDesc;
};

struct DSBPOSITIONNOTIFY {
    DWORD  dwOffset;
    HANDLE hEventNotify;
};

struct IUnknown {
    virtual HRESULT __stdcall QueryInterface(const GUID &Id, void **Object) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
};

struct IDirectSoundBuffer : public IUnknown {
    virtual HRESULT __stdcall GetCaps(void *Caps) = 0;
    virtual HRESULT __stdcall GetCurrentPosition(DWORD *Play, DWORD *Write) = 0;
    virtual HRESULT __stdcall GetFormat(WAVEFORMATEX *Format, DWORD Size, DWORD *Written) = 0;
    virtual HRESULT __stdcall GetVolume(long *Volume) = 0;
    virtual HRESULT __stdcall GetPan(long *Pan) = 0;
    virtual HRESULT __stdcall GetFrequency(DWORD *Frequency) = 0;
    virtual HRESULT __stdcall GetStatus(DWORD *Status) = 0;
    virtual HRESULT __stdcall Initialize(void *DirectSound, const void *Desc) = 0;
    virtual HRESULT __stdcall Lock(DWORD Offset, DWORD Bytes, void **Part1, DWORD *Bytes1,
                                   void **Part2, DWORD *Bytes2, DWORD Flags) = 0;
    virtual HRESULT __stdcall Play(DWORD Reserved, DWORD Priority, DWORD Flags) = 0;
    virtual HRESULT __stdcall SetCurrentPosition(DWORD Position) = 0;
    virtual HRESULT __stdcall SetFormat(const WAVEFORMATEX *Format) = 0;
    virtual HRESULT __stdcall SetVolume(long Volume) = 0;
    virtual HRESULT __stdcall SetPan(long Pan) = 0;
    virtual HRESULT __stdcall SetFrequency(DWORD Frequency) = 0;
    virtual HRESULT __stdcall Stop() = 0;
    virtual HRESULT __stdcall Unlock(void *Part1, DWORD Bytes1, void *Part2, DWORD Bytes2) = 0;
    virtual HRESULT __stdcall Restore() = 0;
};

struct IDirectSoundCaptureBuffer : public IUnknown {
    virtual HRESULT __stdcall GetCaps(void *Caps) = 0;
    virtual HRESULT __stdcall GetCurrentPosition(DWORD *Capture, DWORD *Read) = 0;
    virtual HRESULT __stdcall GetFormat(WAVEFORMATEX *Format, DWORD Size, DWORD *Written) = 0;
    virtual HRESULT __stdcall GetStatus(DWORD *Status) = 0;
    virtual HRESULT __stdcall Initialize(void *Capture, const DSCBUFFERDESC *Desc) = 0;
    virtual HRESULT __stdcall Lock(DWORD Offset, DWORD Bytes, void **Part1, DWORD *Bytes1,
                                   void **Part2, DWORD *Bytes2, DWORD Flags) = 0;
    virtual HRESULT __stdcall Start(DWORD Flags) = 0;
    virtual HRESULT __stdcall Stop() = 0;
    virtual HRESULT __stdcall Unlock(void *Part1, DWORD Bytes1, void *Part2, DWORD Bytes2) = 0;
};

struct IDirectSoundCapture : public IUnknown {
    virtual HRESULT __stdcall CreateCaptureBuffer(const DSCBUFFERDESC *Desc,
                                                  IDirectSoundCaptureBuffer **Buffer,
                                                  IUnknown *Outer) = 0;
};

struct IDirectSoundNotify : public IUnknown {
    virtual HRESULT __stdcall SetNotificationPositions(DWORD Count,
                                                       const DSBPOSITIONNOTIFY *Positions) = 0;
};

typedef int(__stdcall *LPDSENUMCALLBACK)(GUID *Id, const TCHAR *Description, const TCHAR *Module,
                                         void *Context);

extern "C" HRESULT __stdcall DirectSoundCaptureEnumerateW(LPDSENUMCALLBACK Callback, void *Context);
extern "C" HRESULT __stdcall DirectSoundCaptureCreate8(const GUID *Device,
                                                       IDirectSoundCapture **Capture,
                                                       IUnknown *Outer);
extern "C" const GUID DSDEVID_DefaultVoiceCapture;
extern "C" const GUID IID_IDirectSoundNotify;

// The DirectX error tracing routine the SDK's DXTRACE_ERR macros call.
extern "C" HRESULT __stdcall DXTraceW(const char *File, DWORD Line, HRESULT Error,
                                      const TCHAR *Message, int bPopMessageBox);

// The Speex 1.0 interface this file uses, under the library's own names.
struct SpeexBits {
    char *bytes;
    int   nbBits;
    int   bytePtr;
    int   bitPtr;
    int   owner;
    int   overflow;
    int   buf_size;
    int   reserved1;
    void *reserved2;
};

struct SpeexMode;
extern "C" SpeexMode speex_nb_mode;

extern "C" {
void speex_bits_init(SpeexBits *bits);
void speex_bits_reset(SpeexBits *bits);
void speex_bits_read_from(SpeexBits *bits, char *bytes, int len);
int speex_bits_write(SpeexBits *bits, char *bytes, int max_len);
void *speex_encoder_init(SpeexMode *mode);
int speex_encoder_ctl(void *state, int request, void *ptr);
int speex_encode(void *state, SWORD *in, SpeexBits *bits);
void *speex_decoder_init(SpeexMode *mode);
int speex_decode(void *state, SpeexBits *bits, SWORD *out);
int speex_mode_query(SpeexMode *mode, int request, void *ptr);
}

enum {
    SPEEX_MODE_FRAME_SIZE = 0,
    SPEEX_SUBMODE_BITS_PER_FRAME = 1,
    SPEEX_SET_VAD = 30,
    SPEEX_SET_ABR = 32,
    SPEEX_SET_DTX = 34
};

// A frame is 160 samples of 16 bits: 20 ms at 8 kHz.
enum {
    VOICE_FRAME_SAMPLES = 160,
    VOICE_FRAME_BYTES = 0x140,
    VOICE_RING_BYTES = 0x780,
    VOICE_CAPTURE_BYTES = 0x640,
    VOICE_MESSAGE_BYTES = 0x3f,
    VOICE_QUEUE_BYTES = 36 * VOICE_MESSAGE_BYTES,
    VOICE_CHANNELS = 4,
    VOICE_NOTIFICATIONS = 5
};

// The function at RVA 0x2087a0 has an empty body: a debug report compiled out.
void UnnamedDebugHook_2087a0(INT Unknown);

// The function at RVA 0x42a0 clears a block of memory.
void UnkFunc_109042a0(void *Dest, INT Count);

class FVoiceChat;

// The DirectSound audio subsystem, as far as this file reads it.
struct FVoiceSubsystem {
    BYTE  unk_0[0x24];
    void *DirectSound;                  // +0x24
    BYTE  unk_28[0x2c];
    BYTE  ChatterId;                    // +0x54, sent in front of each frame
    FLOAT Volume;                       // +0x58
};

// One frame of sound in a ring of frames.
struct FVoiceFrame {
    INT          bFilled;
    FVoiceFrame *Next;
    SWORD        Samples[VOICE_FRAME_SAMPLES];
    _WORD        Index;
};

// The frames one remote speaker still has to play: 0x1a2c bytes.
class FVoiceOutput {
public:
    FVoiceOutput();
    ~FVoiceOutput();
    INT Update();
    void AddFrame(BYTE *Data, INT Count);
    INT GetSamples(BYTE *Dest, INT Count);
    INT CreateBuffer();
    INT Reset();
    void SetVolume(FLOAT Volume);

    FVoiceSubsystem    *Subsystem;
    IDirectSoundBuffer *Buffer;
    DWORD               BufferBytes;
    DWORD               NextOffset;
    INT                 unk_10;
    DWORD               NotifyBytes;
    FVoiceFrame         Frames[20];
    FVoiceFrame        *WriteFrame;     // +0x1a08
    FVoiceFrame        *ReadFrame;
    INT                 FrameCount;
    INT                 bReceived;
    INT                 bPlaying;
    INT                 LastPlay;
    INT                 LastWrite;
    INT                 Remainder;      // bytes already taken from ReadFrame
    INT                 DeviceVolume;
};

// The messages received from one remote speaker, and the decoder that turns them into sound.
struct FVoiceChannel {
    BYTE     *Data;
    BYTE     *Read;
    BYTE     *Write;
    INT       Count;
    SpeexBits Bits;
    void     *Decoder;                  // +0x34
    _WORD     ChatterId;                // +0x38, 0xffff when the channel is free
    BYTE      unk_3c[4];
};

// The ring of captured sound waiting for the encoder.
class FVoiceBuffer {
public:
    FVoiceBuffer(FVoiceChat *InChat);
    ~FVoiceBuffer();
    INT Open();
    BYTE *GetFrame();
    void Fill();
    BYTE *DetectVoice(BYTE *Frame);
    void Decode();

    INT         QuietFrames;
    BYTE        Ring[VOICE_RING_BYTES];
    BYTE       *Read;                   // +0x784
    BYTE       *Write;
    INT         Count;
    SWORD       Decoded[VOICE_FRAME_SAMPLES];
    INT         unk_8d0;
    FVoiceChat *Chat;
};

// The voice chat object of the audio subsystem: 0x1780 bytes.
class FVoiceChat : public FVoiceBuffer {
public:
    FVoiceChat(FVoiceSubsystem *InSubsystem);
    ~FVoiceChat();
    void SetBitRate(INT Quality);
    void AddCaptured(BYTE *Data, INT Count);
    INT GetCaptured(BYTE *Dest, INT Count);
    INT Capture();
    INT OpenChannel(_WORD ChatterId);
    INT CloseChannel(_WORD ChatterId);
    BYTE *GetWritePointer(INT Channel);
    void AddMessage(INT Channel, BYTE Header);
    BYTE *GetMessage(INT Channel, INT *Length);
    void OpenDevice();
    void Start();
    UBOOL CanCapture();
    void Stop();
    DWORD FindChannel(_WORD ChatterId);
    INT Send(BYTE *Data, INT Count);
    INT SendCaptured();
    INT Receive();
    INT Tick();
    INT CreateCaptureBuffer();
    INT StartCapture();
    INT GetSamples(BYTE *Dest, INT *Count);
    void SetVolume(FLOAT Volume);
    UBOOL IsStarted();
    SpeexBits *GetBits(INT Channel);
    void *GetDecoder(INT Channel);

    SpeexBits                  EncoderBits; // +0x8d8
    void                      *Encoder;
    FVoiceSubsystem           *Subsystem;   // +0x900
    FVoiceChannel              Channels[VOICE_CHANNELS];
    UBOOL                      bStarted;    // +0xa04
    BYTE                       DeviceFlags; // +0xa08, bit 0: the capture device works
    BYTE                       unk_a0c[4];
    DWORD                      ReadPosition; // +0xa10
    IDirectSoundCapture       *CaptureDevice; // +0xa14
    WAVEFORMATEX               Format;
    IDirectSoundCaptureBuffer *CaptureBuffer; // +0xa2c
    DWORD                      NotifyBytes;
    DWORD                      CaptureBytes;
    DWORD                      NextOffset;
    IDirectSoundNotify        *Notify;      // +0xa3c
    DSBPOSITIONNOTIFY          Positions[VOICE_NOTIFICATIONS];
    HANDLE                     CaptureEvent; // +0xa68
    FVoiceFrame                Frames[10];
    FVoiceFrame               *WriteFrame;  // +0x1764
    FVoiceFrame               *ReadFrame;
    INT                        FrameCount;
    HANDLE                     Thread;      // +0x1770
    HANDLE                     StopEvent;
    FLOAT                      StartTime;
    FVoiceOutput              *Outputs;     // +0x177c
};

// The capture devices DirectSoundCaptureEnumerateW reported.
extern GUID GVoiceDevices[20];
extern DWORD GVoiceDeviceCount;

#endif
