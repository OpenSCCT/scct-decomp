// sample_source.h -- plays a sample through the software mixer
#ifndef CAMPAIGN_LIB_DARE_SAMPLE_SOURCE_H
#define CAMPAIGN_LIB_DARE_SAMPLE_SOURCE_H

#include "data_source.h"
#include "mix_chain.h"
#include "sound_source.h"

// All names of this header are invented.

class SampleSource : public ResourceSource {
public:
    SampleSource();
    ~SampleSource();

    virtual void Pause();
    virtual void Resume();
    virtual void SetTime(long time);
    virtual void Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user);
    virtual void SetVolume(long volume);
    virtual long GetTime();
    virtual void GetVolumes(long *left, long *right);
    virtual MixSource *GetOutput();
    virtual void SetParam(const VoiceParam *param);
    virtual void SetTrackVolume(long volume, long time, long shape, long track, long group);
    virtual void FadeTrackVolume(long volume, long time, long shape, long track, long group);
    virtual void GetFadeState(FadeState *state);
    virtual void SetFadeState(const FadeState *state);
    virtual int SetNextData(const SourceData *next_data, tdstBlockResourceMem *next_resource);
    virtual int Restart(const SourceData *new_data, tdstBlockResourceMem *new_resource);

    int Init(const SourceData *new_data, MixFormat *new_format, tdstBlockResourceMem *new_resource);
    int Build();
    void FreeStages();
    long GetLength();

private:
    int input;
    DataSource *source;
    DataSource *next_source;
    MixChain *chain;
};

int CreateSampleSource(ResourceSource **source, const SourceData *data, MixFormat *format,
                       tdstBlockResourceMem *resource, const VoiceParam *param);
void DestroySampleSource(ResourceSource **source);

#endif
