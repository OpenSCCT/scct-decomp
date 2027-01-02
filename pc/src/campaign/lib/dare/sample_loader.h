// sample_loader.h -- loads a sample into the memory of the DirectSound renderer, step by step
#ifndef CAMPAIGN_LIB_DARE_SAMPLE_LOADER_H
#define CAMPAIGN_LIB_DARE_SAMPLE_LOADER_H

#include "rdsound3d.h"

// Creates the two DirectSound buffers of a sample and fills them. The members whose names start with m_ are named in
// the program's error texts; the other names are invented.
class SampleBufferLoader {
public:
    enum State {
        STATE_INIT,
        STATE_CREATE_ATTACK,
        STATE_WRITE_ATTACK,
        STATE_CREATE_LOOP,
        STATE_WRITE_LOOP,
        STATE_UNUSED,
        STATE_FAILED,
        STATE_DONE
    };
    enum Result { RESULT_NONE, RESULT_FAILED, RESULT_PENDING, RESULT_DONE };

    SampleBufferLoader(IDirectSound8 *device, Sample *sample);
    ~SampleBufferLoader() {}

    Result GetResult();
    void Step();
    void Cancel();
    void TakeBuffers(DSBufferEx **attack_buffer, DSBufferEx **loop_buffer);

private:
    void Init();
    void CreateAttackBuffer();
    void WriteAttackBuffer();
    void CreateLoopBuffer();
    void WriteLoopBuffer();
    void Release();

    AsyncBufferWrite *write;
    unsigned long attack_size;
    unsigned long loop_size;
    int is_3d;
    IDirectSound8 *m_lpDSObject8;
    DSBUFFERDESC m_dsBufferDesc;
    DSBufferEx *attack;
    DSBufferEx *loop;
    WAVEFORMATEX format;
    State state;
    const unsigned char *data;
    Sample *sample;
};

// Fills the buffers of a sample for the cache. All names are invented.
class CachedBuffersLoader {
public:
    enum State { STATE_LOADING, STATE_LOADED, STATE_FAILED, STATE_DONE };
    enum Result { RESULT_NONE, RESULT_FAILED, RESULT_PENDING, RESULT_DONE };

    CachedBuffersLoader(IDirectSound8 *device, Sample *sample, int reusable);

    Result GetResult();
    void Step();
    void Release();
    CachedBuffers *GetBuffers();

private:
    void Wait();
    void Finish();

    CachedBuffers *buffers;
    SampleBufferLoader *loader;
    Sample *sample;
    IDirectSound8 *device;
    int reusable;
    State state;
};

// Fills a sample from its description. All names are invented.
class SampleLoader {
public:
    enum State { STATE_INIT, STATE_BEGIN_BUFFERS, STATE_LOAD_BUFFERS, STATE_FAILED, STATE_DONE };
    enum Result { RESULT_NONE, RESULT_FAILED, RESULT_PENDING, RESULT_DONE };

    SampleLoader(IDirectSound8 *device, SampleDesc *desc, Sample *sample, unsigned char *data, unsigned char *stream);
    ~SampleLoader();

    Result GetResult();
    void Step();

private:
    void Init();
    void BeginBuffers();
    void LoadBuffers();

    CachedBuffersLoader *buffer_loader;
    SampleDesc *desc;
    Sample *sample;
    unsigned char *data;
    unsigned char *stream;
    IDirectSound8 *device;
    State state;
    unsigned long loaded_buffers;
};

#endif
