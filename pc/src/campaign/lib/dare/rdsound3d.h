// rdsound3d.h -- the DirectSound renderer of the sound library
#ifndef CAMPAIGN_LIB_DARE_RDSOUND3D_H
#define CAMPAIGN_LIB_DARE_RDSOUND3D_H

#include "ds_buffer_ex.h"
#include "linked_list.h"
#include "sound_library.h"
#include "sound_list.h"
#include "voice_param.h"
#include "voice_pool.h"

// RDSound3D, GetDSObject and every member that starts with m_ are named in the program's error texts, and so are the
// interface calls. All other names of this header are invented.

class CachedBuffers;

// A sample as the game describes it. A streamed sample has its size in data_offset.
struct SampleDesc {
    long id;
    long unk_4;
    long unk_8;
    long unk_c;
    unsigned long data_offset;
    long volume;
    long has_pan;
    int is_3d;
    int has_room_effect;
    int streamed;
    int looped;
    int external;
    unsigned long loop_samples;
    unsigned long attack_size;
    unsigned long loop_sample_count;
    unsigned long loop_size;
    long unk_40;
    unsigned long rate;
    unsigned long bits;
    unsigned long channels;
    int sample_format;
    unsigned long stream_offset;
    unsigned long buffer_count;
    long voice_count;
};

// A sample as the renderer keeps it.
struct Sample {
    long id;
    long unk_4;
    long volume;
    int loaded;
    long has_pan;
    int has_room_effect;
    int is_3d;
    int looped;
    int external;
    unsigned long attack_size;
    unsigned long attack_samples;
    unsigned long rate;
    unsigned long bits;
    unsigned long channels;
    int streamed;
    unsigned char *stream_data;
    unsigned long stream_size;
    long bytes_per_second;
    unsigned long size;
    unsigned long sample_count;
    int sample_format;
    unsigned char *data;
    CachedBuffers **buffers;
    unsigned long buffer_count;
    long voice_count;
    VoicePool *voices;
};

// The attack part and the loop part of a sample in DirectSound buffers.
class CachedBuffers {
public:
    static void operator delete(void *memory);

    ~CachedBuffers();
    DSBufferEx *GetAttackBuffer();
    DSBufferEx *GetLoopBuffer();
};

class BufferCache {
public:
    static void operator delete(void *memory);

    BufferCache(unsigned long size);
    ~BufferCache();
    CachedBuffers *TakeKey(Sample *sample);
    CachedBuffers *PopLast();
    unsigned long GetUsage();

private:
    unsigned char unk_0[0x18];
};

// A playing sound.
struct Voice {
    enum State { STATE_CREATED = 1, STATE_READY = 2, STATE_PLAYING = 3 };

    State state;
    int in_loop;
    int paused;
    int stopped;
    long priority;
    Sample *sample;
    CachedBuffers *buffers;
    VoiceParam param;
    unsigned long occlusion_state[27];
    unsigned long stopped_position;
    long paused_time;
    Voice *next;
    Voice *previous;
    LinkedList<Voice> *list;
};

__forceinline void FreeVoice(Voice *voice)
{
    LinkedList<Voice>::Unlink(voice);
    SND_fn_vFreeSnd(voice);
}

// What a mixer input or output is made of.
struct MixFormat {
    long type;
    long bits;
    long channels;
    long rate;
};

struct MixBlock {
    unsigned long samples;
    void *data;
};

// A source the renderer mixes. Only the slots this file calls are named.
class MixSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);

    void GetFormat(MixFormat *format);
};

// A reverb of the game. The first 0x80 bytes are its name.
struct ReverbEffect {
    char name[0x80];
    long room;
    long room_hf;
    long room_lf;
    float room_rolloff;
    float decay_time;
    float decay_hf_ratio;
    float decay_lf_ratio;
    long reflections;
    float reflections_delay;
    EAXVECTOR reflections_pan;
    long reverb;
    float reverb_delay;
    EAXVECTOR reverb_pan;
    float environment_size;
    float environment_diffusion;
    float echo_time;
    float echo_depth;
    float modulation_depth;
    float modulation_time;
    float hf_reference;
    float lf_reference;
    float air_absorption;
    unsigned long flags;
};

class SampleLoader;
class CHWStreamTool;

// The base of all renderers.
class SoundRenderer {
public:
    SoundRenderer();
    ~SoundRenderer();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int force);
    virtual int Close(int force);
    virtual int SupportsFormat(const MixFormat *format);
    virtual int SetOutputMode(long mode);
    virtual int SupportsOutputMode(long mode);
    virtual long GetOutputMode();
    virtual void GetVoiceCounts(long **counts, long *count);
    virtual long GetLatency();
    virtual long GetPeriod();
    virtual long GetVoiceCount();
    virtual void SetVoiceCount(long count);
    virtual void Update();
    virtual void SetRollOff(const RollOffParam *rolloff);
    virtual void SetDopplerFactor(long factor);
    virtual void StartListener(const MicroParam *listener);
    virtual void UpdateListener(const MicroParam *listener);
    virtual void StopListener();
    virtual int IsAvailable();
    virtual void Slot19();
    virtual void SetReverb(long id);
    virtual int Slot21(int value);
    virtual int Slot22(int first, int second);
    virtual int Slot23(int first, int second, int third, int fourth);
    virtual void LoadSample(SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream);
    virtual void UnloadSample(Sample *sample, int force);
    virtual SampleLoader *BeginLoad(SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream);
    virtual int ContinueLoad(SampleLoader *loader);
    virtual int SetFormat(const MixFormat *format);

    long output_mode;
    int open_count;
    MixFormat format;
};

class RDSound3D : public SoundRenderer {
public:
    static void operator delete(void *memory);

    RDSound3D();
    ~RDSound3D();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int force);
    virtual int Close(int force);
    virtual int SupportsFormat(const MixFormat *format);
    virtual int SetOutputMode(long mode);
    virtual int SupportsOutputMode(long mode);
    virtual long GetOutputMode();
    virtual void GetVoiceCounts(long **counts, long *count);
    virtual long GetLatency();
    virtual long GetPeriod();
    virtual long GetVoiceCount();
    virtual void SetVoiceCount(long count);
    virtual void Update();
    virtual void SetRollOff(const RollOffParam *rolloff);
    virtual void SetDopplerFactor(long factor);
    virtual void StartListener(const MicroParam *listener);
    virtual void UpdateListener(const MicroParam *listener);
    virtual void StopListener();
    virtual int IsAvailable();
    virtual void Slot19();
    virtual void SetReverb(long id);
    virtual int Slot21(int value);
    virtual int Slot22(int first, int second);
    virtual int Slot23(int first, int second, int third, int fourth);
    virtual void LoadSample(SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream);
    virtual void UnloadSample(Sample *sample, int force);
    virtual SampleLoader *BeginLoad(SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream);
    virtual int ContinueLoad(SampleLoader *loader);
    virtual int SetFormat(const MixFormat *format);

    static IDirectSound8 *GetDSObject() { return m_lpDSObject8; }
    static IDirectSound8 *GetOpenDevice();
    static int IsEAXSupported();
    static GUID Get3DAlgorithm();
    static void Set3DAlgorithm(int quality);
    static void SetSoftwareOnly(int software);
    static int IsSoftwareOnly();

    int IsSoftwareVoice(Voice *voice);
    void AdjustParam(Voice *voice, VoiceParam *param);
    void Mix(int block_count);
    int UpdateToolBuffer();
    int ClearToolBuffer();
    void Release();
    int PlayBuffers(DSBufferEx *attack, DSBufferEx *loop, long lPrio, unsigned long rate);
    int StopBuffer(DSBufferEx *lpDSBufferEx);
    unsigned long GetBufferPosition(DSBufferEx *lpDSBufferEx);
    int SetBufferPosition(DSBufferEx *lpDSBufferEx, unsigned long ulPos);
    int IsBufferPlaying(DSBufferEx *lpDSBufferEx);
    void Enable3D(DSBufferEx *lpDSBufferEx, const VoiceParam *param);
    int Is3DVoice(const Sample *sample, const VoiceParam *param);
    int IsAttackDone(DSBufferEx *lpDSBufferEx, const Sample *sample);
    int CreateEAXListener();
    void SetReverbTarget(const ReverbEffect *effect);
    void UpdateReverb();
    void InitDisabledReverb();
    int CheckEAX();
    int EnableEAX(int enable);
    int IsVoiceActive(Voice *voice);
    void StopVoice(Voice *voice);
    long GetVoiceTime(Voice *voice);
    int PrepareSample(SampleDesc *desc, Sample *sample, unsigned char *data);
    int Start(const MixFormat *output, HWND hwnd);
    int OpenDevice(const MixFormat *output, HWND hwnd);
    int CreateDevice(const MixFormat *output, HWND hwnd);
    int PrepareVoice(DSBufferEx *attack, DSBufferEx *loop, const VoiceParam *param, long priority, unsigned long rate);
    void StartLoop(Voice *voice);
    void UpdateLoops();
    Voice *CreateVoice(Sample *sample, const VoiceParam *param, long priority);
    int UpdateVoice(Voice *voice, const VoiceParam *param);
    void PauseVoice(Voice *voice);
    void ResumeVoice(Voice *voice);
    CachedBuffers *AcquireBuffers(Sample *sample, const VoiceParam *param);
    CachedBuffers *CreateBuffers(Sample *sample, int flags);
    void ReturnBuffers(CachedBuffers *buffers);
    CachedBuffers *TakeBuffers(Sample *sample)
    {
        CachedBuffers *buffers = 0;
        if (cache) {
            buffers = cache->TakeKey(sample);
        }
        return buffers;
    }
    int UpdateStreams(int state);
    void DeleteStreams();

    BufferCache *cache;
    int listener_state;
    IDirectSound3DListener *m_lpListener3D;
    float min_distance;
    float max_distance;
    unsigned char unk_30[0x60];
    IDirectSoundBuffer *m_lpDSPrimBuff;
    IDirectSoundBuffer *m_lpDSSecondBuff;
    IDirectSoundBuffer8 *m_lpDSSecondBuff8;
    IDirectSoundBuffer *m_pDummyListenerSecondaryBuffer;
    IDirectSound3DBuffer *m_pDummy3DBuffer;
    DSBUFFERDESC m_lDSPrimBufferDesc;
    DSBUFFERDESC m_lDSSecondBufferDesc;
    unsigned long write_position;
    unsigned long last_play_position;
    long lead;
    long elapsed;
    long elapsed_wrapped;
    unsigned long updates_since_lag;
    float average_elapsed;
    float average_deviation;
    long latency;
    MixSource *source;
    unsigned long block_align;
    DWORD thread_id;
    void *thread;
    unsigned int timer_event;
    int eax_enabled;
    unsigned int quit_message;
    EAXLISTENERPROPERTIES m_EAXDisabledPreset;
    IKsPropertySet *m_lpEAXListener;
    EAXLISTENERPROPERTIES m_lCurrentEAXReverb;
    EAXLISTENERPROPERTIES target_reverb;
    EAXLISTENERPROPERTIES m_lTransitingEAXReverb;
    int reverb_is_default;
    int reverb_transiting;
    int reverb_changed;
    long reverb_timer;
    unsigned long tool_read;
    unsigned long tool_write;
    unsigned long tool_filled;
    unsigned long tool_size;
    unsigned char *tool_buffer;
    long unk_314;
    HWND window;
    void *mutex;
    float bytes_per_second;
    long update_count;

    static RDSound3D *instance;
    static IDirectSound8 *m_lpDSObject8;
    static int eax_supported;
    static int created;
    static int software_only;
    static LinkedList<Voice> voices;
    static SoundList<CHWStreamTool *> streams;
};

// Not members: the functions other files of the renderer share.
void SetBufferFrequency(DSBufferEx *lpDSBufferEx, const VoiceParam *param, unsigned long rate);
void SetBufferParam(DSBufferEx *lpDSBufferEx, const VoiceParam *param, unsigned long rate);

#endif
