// ds_buffer_ex.h -- a DirectSound buffer with its 3D and EAX interfaces
#ifndef CAMPAIGN_LIB_DARE_DS_BUFFER_EX_H
#define CAMPAIGN_LIB_DARE_DS_BUFFER_EX_H

#include "direct_sound.h"
#include "eax_properties.h"

// The occlusion part of the sound parameters: up to two ways the sound takes, each through up to five materials.
// All names are invented.
struct OcclusionPath {
    float weight;
    unsigned long material_count;
    struct {
        long id;
        float thickness;
    } materials[5];
};

struct OcclusionParam {
    unsigned long path_count;
    OcclusionPath paths[2];
    float obstruction;

    int operator==(const OcclusionParam &other) const;
    int operator!=(const OcclusionParam &other) const;
};

// The occlusion that a playing sound had last.
struct OcclusionState {
    OcclusionParam param;
    long volume;
};

// What a material takes from a sound that passes it. The library keeps a table of them; ids are invented names.
struct OcclusionValues {
    long id;
    long occlusion;
    float lf_ratio;
    float room_ratio;
    float direct_ratio;
    float volume;           // in decibels
};

// A write into a DirectSound buffer that takes several steps, at most 0x10480 bytes each. The members whose names
// start with m_ are named in the program's error texts; the other names are invented.
class AsyncBufferWrite {
public:
    enum State { STATE_LOCK, STATE_COPY, STATE_UNLOCK, STATE_FAILED, STATE_DONE };
    enum Result { RESULT_NONE, RESULT_FAILED, RESULT_PENDING, RESULT_DONE };

    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    AsyncBufferWrite(IDirectSoundBuffer8 *buffer, const unsigned char *data, unsigned long size);
    ~AsyncBufferWrite();

    Result GetResult();
    void Step();

private:
    void Lock();
    void Unlock();
    void Copy();

    const unsigned char *data;
    unsigned long m_dwNbBytes;
    unsigned long m_dwBytes1;
    unsigned long m_dwBytes2;
    void *m_lpvPtr1;
    void *m_lpvPtr2;
    unsigned long copied1;
    unsigned long copied2;
    State state;
    IDirectSoundBuffer8 *m_lpDSBuffer8;
};

// The name is taken from the variables lpDSBufferEx of the program's error texts, which also name the methods called
// through them and the interface members. The other names are invented.
class DSBufferEx {
public:
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    DSBufferEx();
    virtual ~DSBufferEx();

    int Is3D();
    void Enable3D(int enable);
    long Play(unsigned long reserved, unsigned long priority, unsigned long flags);
    long SetPan(long pan);
    long SetVolume(long volume);
    long SetFrequency(unsigned long frequency);
    long SetCurrentPosition(unsigned long position);
    long GetCurrentPosition(unsigned long *play, unsigned long *write);
    long Stop();
    long AcquireResources(unsigned long flags, unsigned long count, unsigned long *results);
    long GetStatus(unsigned long *status);
    AsyncBufferWrite *BeginWrite(const unsigned char *data, unsigned long size);
    int SetBuffer(IDirectSoundBuffer *pDSBuffer, int is3d, int useEAX);
    int SetRoom();
    int ApplyOcclusion(int always);
    AsyncBufferWrite::Result ContinueWrite(AsyncBufferWrite *write);
    void SetOcclusion(const OcclusionParam *param);
    int Write(const unsigned char *data, unsigned long size);

    int was_played;
    int has_3d;
    int is_3d;
    int has_room_effect;
    IDirectSoundBuffer8 *m_lpDSBuffer8;
    IDirectSound3DBuffer *m_lpDSBuffer3D8;
    int obstruction_changed;
    int occlusion_changed;
    float obstruction;
    OcclusionValues occlusion;
    IKsPropertySet *m_lpEAXBuffer;
    long timer;
    unsigned long material_count;
    float thickness;
    OcclusionValues previous_occlusion;
};

#endif
