// impact_noise.h -- the stage that makes the noise of an impact
#ifndef CAMPAIGN_LIB_DARE_IMPACT_NOISE_H
#define CAMPAIGN_LIB_DARE_IMPACT_NOISE_H

#include "noise_stage.h"
#include "pan_filter.h"
#include "recursive_filter.h"
#include "software_mixer.h"
#include "tone_stage.h"

// All names of this header are invented.

class ImpactNoise : public MixSource {
public:
    ImpactNoise();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int IsValidFormat(MixFormat *other);
    virtual long GetTime();
    virtual int HasEnded();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~ImpactNoise();
    virtual void Pause();
    virtual void Resume();

    void Start(float volume, float decay, float frequency, float noise_volume, const FactorList *factors);
    void Stop();
    int Build(MixFormat *new_format);
    void FreeStages();

private:
    PanFilter *noise_volume_filter;
    NoiseStage *noise;
    RecursiveFilter *first_filter;
    RecursiveFilter *second_filter;
    ToneStage *tone;
    SoftwareMixer *mixer;
};

int CreateImpactNoise(ImpactNoise **stage, MixFormat *format);
void DestroyImpactNoise(ImpactNoise **stage);

#endif
