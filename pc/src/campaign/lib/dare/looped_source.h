// looped_source.h -- plays a resource whose end repeats
#ifndef CAMPAIGN_LIB_DARE_LOOPED_SOURCE_H
#define CAMPAIGN_LIB_DARE_LOOPED_SOURCE_H

#include "play_tracker.h"
#include "sound_source.h"

// All names of this header are invented.

class LoopedSource : public SoundSource {
public:
    LoopedSource();
    ~LoopedSource();

    virtual void Pause();
    virtual void Resume();
    virtual void SetTime(long time);
    virtual void Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user);
    virtual void SetVolume(long volume);
    virtual long GetTime();
    virtual void GetVolumes(long *left, long *right);
    virtual MixSource *GetOutput();
    virtual int HasEnded();
    virtual void SetParam(const VoiceParam *new_param);
    virtual void SetTrackVolume(long volume, long time, long shape, long track, long group);
    virtual void FadeTrackVolume(long volume, long time, long shape, long track, long group);
    virtual void GetFadeState(FadeState *state);
    virtual void SetFadeState(const FadeState *state);

    int Build();
    void FreeStages();

    static long GetLoopStart(tdstBlockResourceMem *resource);

private:
    static void __stdcall PartEnds(void *user);
    static void __stdcall PartRead(void *user);
    static void __stdcall WaitDone(void *user);

public:
    SourceData first_data;
    SourceData loop_data;

private:
    ResourceSource *source;
    PlayTracker *tracker;
    int input;
    int is_in_loop;

public:
    long loop_start;

private:
    int is_loop_open;
    VoiceParam param;
};

void GetLoopData(SourceData *data, tdstBlockResourceMem *resource);
void GetFirstData(SourceData *data, tdstBlockResourceMem *resource);
int CreateLoopedSource(SoundSource **source, MixFormat *format, tdstBlockResourceMem *resource,
                       const VoiceParam *param);
void DestroyLoopedSource(SoundSource **source);

#endif
