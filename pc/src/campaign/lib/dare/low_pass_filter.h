// low_pass_filter.h -- the stage that takes the high tones away
#ifndef CAMPAIGN_LIB_DARE_LOW_PASS_FILTER_H
#define CAMPAIGN_LIB_DARE_LOW_PASS_FILTER_H

#include "mix_source.h"

// All names of this header are invented.

class LowPassFilter : public MixSource {
public:
    LowPassFilter();

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int IsValidFormat(MixFormat *other);
    virtual long GetTime();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~LowPassFilter();

    void SetFrequency(float new_frequency);
    void Refresh();

private:
    void FindCoefficients();
    void GrowBuffer(MixBlock *block);
    void FreeBuffer();
    void Filter(const short *in, short *out, unsigned long *count);

    MixSource *source;
    MixBlock buffer;
    float frequency;
    float out_1;                    // the last samples that were given and read
    float out_2;
    float in_1;
    float in_2;
    float in_factor_0;
    float in_factor_1;
    float in_factor_2;
    float out_factor_1;
    float out_factor_2;
    unsigned long buffer_size;
    long sample_size;
};

int CreateLowPassFilter(LowPassFilter **filter, MixFormat *format);
void DestroyLowPassFilter(LowPassFilter **filter);

#endif
