// noise_stage.h -- the stage that makes noise that dies away
#ifndef CAMPAIGN_LIB_DARE_NOISE_STAGE_H
#define CAMPAIGN_LIB_DARE_NOISE_STAGE_H

#include "mix_source.h"

// All names of this header are invented.

class NoiseStage : public MixSource {
public:
    NoiseStage();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int IsValidFormat(MixFormat *other);
    virtual long GetTime();
    virtual int HasEnded();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~NoiseStage();

    void Start(float volume, float new_decay);
    void Stop();

private:
    int is_playing;
    float amplitude;
    float decay;
    unsigned long position;
};

int CreateNoiseStage(NoiseStage **stage, MixFormat *format);
void DestroyNoiseStage(NoiseStage **stage);

#endif
