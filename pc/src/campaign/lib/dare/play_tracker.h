// play_tracker.h -- the stage that tells when the parts of a stream are heard
#ifndef CAMPAIGN_LIB_DARE_PLAY_TRACKER_H
#define CAMPAIGN_LIB_DARE_PLAY_TRACKER_H

#include "mix_source.h"

// All names of this header are invented.

class PlayTracker : public MixSource {
public:
    typedef void(__stdcall *Callback)(void *user);

    PlayTracker();

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int SetFormat(MixFormat *new_format);
    virtual void SetTime(long time);
    virtual long GetTime();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual void Reset();
    virtual ~PlayTracker();

    void SetPartReadCallback(Callback callback, void *user);
    void SetWaitCallback(Callback callback, void *user);
    void SetEndCallback(Callback callback, void *user);
    void SetPartHeardCallback(Callback callback, void *user);
    void StartWait(long time, long unk_4, long unk_8);
    long GetWaitedSamples();
    void Unk_1(long unk_0);

    int is_immediate;

private:
    MixSource *source;
    Callback part_read;
    Callback wait_done;
    Callback end;
    Callback part_heard;
    void *part_read_user;
    void *wait_done_user;
    void *end_user;
    void *part_heard_user;
    int is_waiting;
    long wait_samples;
    long unk_50;
    long waited_samples;
    int has_source_ended;
    int is_part_pending;
    int is_end_pending;
    long part_samples_left;
    int was_end_told;
    long unk_6c;
    long block_size;
    long played_samples;
    long latency_samples;
    int is_in_latency;
    long latency;
};

int CreatePlayTracker(PlayTracker **tracker, MixFormat *format);
void DestroyPlayTracker(PlayTracker **tracker);

#endif
