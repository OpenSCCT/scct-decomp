// voice_pool.h -- shares the few voices of a sample between the sounds that want to play it
#ifndef CAMPAIGN_LIB_DARE_VOICE_POOL_H
#define CAMPAIGN_LIB_DARE_VOICE_POOL_H

#include "linked_list.h"
#include "voice_param.h"

// All names are invented.
struct Sample;
struct Voice;

// The functions the pool calls to work on the real voices.
struct VoicePoolCallbacks {
    Voice *(*create)(void *owner, Sample **sample, const VoiceParam *param, long priority, long unknown);
    void (*stop)(Voice *voice, void *owner, int drop);
    int (*update)(Voice *voice, void *owner, const VoiceParam *param);
    void (*pause)(Voice *voice, void *owner);
    void (*resume)(Voice *voice, void *owner);
    long (*get_time)(Voice *voice, void *owner);
    int (*is_active)(Voice *voice, void *owner);
    int (*can_wait)(void *owner, Sample **sample);
    long (*get_group)(Sample **sample, void *owner);
};

struct PooledVoice {
    enum State { STATE_NEW, STATE_PLAYING, STATE_WAITING, STATE_DROPPED };

    unsigned long cost;
    Voice *voice;
    void *owner;
    long volume;
    long priority;
    long unk_14;
    long age;
    Sample *sample;
    VoiceParam param;
    long group;
    int state;
    int paused;
    PooledVoice *next;
    PooledVoice *previous;
    LinkedList<PooledVoice> *list;
};

struct VoiceGroup {
    unsigned long limit;
    unsigned long used;
};

class VoicePool {
public:
    VoicePool();
    ~VoicePool();

    int Init(const VoicePoolCallbacks *callbacks, long count);
    int Init(const VoicePoolCallbacks *callbacks, long capacity, const long *limits, long group_count);
    PooledVoice *CreateVoice(Sample *sample, void *owner, const VoiceParam *param, long priority, long unknown);
    int UpdateVoice(PooledVoice *voice, const VoiceParam *param);
    int IsVoiceActive(PooledVoice *voice);
    void StopVoice(PooledVoice *voice);
    void PauseVoice(PooledVoice *voice);
    void ResumeVoice(PooledVoice *voice);
    void Update();
    long GetTime(PooledVoice *voice);
    int SetLimits(long capacity, const long *limits, long group_count);
    void End();

private:
    void Free(PooledVoice *voice);
    void Start(PooledVoice *voice);
    void Suspend(PooledVoice *voice, int drop);
    void Sort(PooledVoice *voice);
    void Share();

    int initialized;
    LinkedList<PooledVoice> voices;
    long next_age;
    unsigned long capacity;
    const VoicePoolCallbacks *callbacks;
    VoiceGroup *groups;
    unsigned long group_count;
};

extern const VoicePoolCallbacks GVoicePoolCallbacks;

#endif
