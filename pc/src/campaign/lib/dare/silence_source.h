// silence_source.h -- plays a pause of a given length through the software mixer
#ifndef CAMPAIGN_LIB_DARE_SILENCE_SOURCE_H
#define CAMPAIGN_LIB_DARE_SILENCE_SOURCE_H

#include "sound_source.h"

// All names of this header are invented.

struct SilenceData {
    int unk_0;
    long unk_4;
    long sample_count;
};

// Gives no samples but tells when its time is over.
class SilenceStage : public MixSource {
public:
    SilenceStage();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual void SetTime(long new_time);
    virtual long GetTime();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~SilenceStage();

    int SetLength(const SilenceData *data);
    void SetRate(long new_rate);
    int SetNextData(const SourceData *data);
    int Restart(const SourceData *data, tdstBlockResourceMem *new_resource, long new_rate);
    int Pause();
    int Resume();
    void SetVolumes(long left, long right);
    void GetVolumes(long *left, long *right);
    void SetTrackVolume(long volume);
    void Fade(long new_time, long shape, long volume);
    void SetFixedVolume(long volume);

private:
    int is_fading;
    int was_end_told;
    long fade_time;
    long sample_count;
    long length;
    long time;
    long rate;
    long unk_3c;
    long track_volume;
    long left_volume;
    long right_volume;
    long unk_4c;
    long unk_50;
    long end_time;                  // so long before the end, the reader is told of it
};

int CreateSilenceStage(SilenceStage **stage, MixFormat *format, const SilenceData *data, long rate);
void DestroySilenceStage(SilenceStage **stage);

class SilenceSource : public ResourceSource {
public:
    SilenceSource();
    ~SilenceSource();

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

    int Init(MixFormat *new_format, tdstBlockResourceMem *new_resource);
    int Build();
    void FreeStages();
    long GetLength();

private:
    SilenceStage *stage;
};

int CreateSilenceSource(ResourceSource **source, MixFormat *format, tdstBlockResourceMem *resource,
                        const VoiceParam *param);
void DestroySilenceSource(ResourceSource **source);

#endif
