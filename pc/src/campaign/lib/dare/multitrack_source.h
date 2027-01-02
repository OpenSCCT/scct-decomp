// multitrack_source.h -- plays a resource of several tracks through the software mixer
#ifndef CAMPAIGN_LIB_DARE_MULTITRACK_SOURCE_H
#define CAMPAIGN_LIB_DARE_MULTITRACK_SOURCE_H

#include "data_source.h"
#include "mix_chain.h"
#include "software_mixer.h"
#include "sound_source.h"
#include "track_splitter.h"

// All names of this header are invented.

class MultiTrackSource : public ResourceSource {
public:
    MultiTrackSource();
    ~MultiTrackSource();

    virtual void Pause();
    virtual void Resume();
    virtual void SetTime(long time);
    virtual void Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user);
    virtual void SetVolume(long volume);
    virtual long GetTime();
    virtual void GetVolumes(long *left, long *right);
    virtual MixSource *GetOutput();
    virtual void SetParam(const VoiceParam *param);
    virtual void SetTrackVolume(long volume, long time, long shape, long track, long track_group);
    virtual void FadeTrackVolume(long volume, long time, long shape, long track, long track_group);
    virtual void GetFadeState(FadeState *state);
    virtual void SetFadeState(const FadeState *state);
    virtual int SetNextData(const SourceData *next_data, tdstBlockResourceMem *next_resource);
    virtual int Restart(const SourceData *new_data, tdstBlockResourceMem *new_resource);

    void AllocateTracks();
    int BuildSource(tdstBlockResourceMem *new_resource);
    int BuildChains();
    int BuildFades();
    int BuildMixer();
    int BuildFade();
    int BuildPan();
    int BuildConverter();
    int AddReaders();
    int RemoveReaders();
    void FreeStages();
    void UpdateVolumes();
    void UpdateTracks();
    long GetTrackVolume(unsigned long track);
    void FindRate(tdstBlockResourceMem *new_resource);
    void Start();
    void SetFirstParam(const VoiceParam *new_param);
    int BuildSplitter(tdstBlockResourceMem *new_resource);
    int Build(tdstBlockResourceMem *new_resource);

private:
    DataSource *source;
    DataSource *next_source;
    TrackSplitter *splitter;
    RateConverter *converter;
    SoftwareMixer *mixer;
    PanFilter *pan;
    FadeFilter *fade;
    FadeFilter **track_fades;
    MixChain **chains;
    int source_input;
    int mixer_input;
    int converter_input;
    int pan_input;
    int *track_inputs;
    int *chain_inputs;
    int *splitter_inputs;
    unsigned long track_count;
    unsigned long rate;
    int *is_new;

public:
    long group;

private:
    PrivateSoundParam sound_param;
};

int CreateMultiTrackSource(ResourceSource **source, const SourceData *data, MixFormat *format,
                           tdstBlockResourceMem *resource, const VoiceParam *param);
void DestroyMultiTrackSource(ResourceSource **source);

#endif
