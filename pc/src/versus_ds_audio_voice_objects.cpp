// versus_ds_audio_voice_objects.cpp -- creation and destruction of the voice chat object
//
// Part of the original DS\DSAudioVoice.cpp, compiled without optimisation and with exception
// handling.
#include "versus_ds_audio_voice.h"

// The narrow-band codec description of the Speex library. Only its address is used here.
struct SpeexMode {
    const void *mode;
};

DWORD __stdcall VoiceCaptureThread(void *Parameter);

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
    UnkFunc_109042a0(Channels, sizeof(Channels));
    for (i = 0; i < VOICE_CHANNELS; i++)
        Channels[i].ChatterId = 0xffff;
    speex_bits_init(&EncoderBits);
    Encoder = speex_encoder_init(&speex_nb_mode);
    Rate = 3950;
    speex_encoder_ctl(Encoder, SPEEX_SET_ABR, &Rate);
    On = 1;
    speex_encoder_ctl(Encoder, SPEEX_SET_VAD, &On);
    speex_encoder_ctl(Encoder, SPEEX_SET_DTX, &On);
    UnkFunc_109042a0(GVoiceDevices, sizeof(GVoiceDevices));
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
    CaptureEvent = slot_CreateEventW(0, 0, 0, 0);
    Outputs = new FVoiceOutput[VOICE_CHANNELS];
    for (i = 0; i < VOICE_CHANNELS; i++)
        Outputs[i].Subsystem = InSubsystem;
    StopEvent = slot_CreateEventW(0, 0, 0, 0);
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
