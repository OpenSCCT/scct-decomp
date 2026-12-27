// rate_converter.h -- the stages that play samples at another rate
#ifndef CAMPAIGN_LIB_DARE_RATE_CONVERTER_H
#define CAMPAIGN_LIB_DARE_RATE_CONVERTER_H

#include "mix_source.h"

// All names of this header are invented. A step of 0x1000 moves by one sample.

#define STEP_SHIFT 12
#define STEP_ONE 0x1000
#define STEP_HALF 0x800
#define STEP_QUARTER 0x400
#define STEP_FRACTION 0xfff
#define STEPS_DIFFER(first, second) ((first) ^ (second))

class RateConverter : public MixSource {
public:
    RateConverter();

    virtual int Open(MixSource *source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int SetFormat(MixFormat *new_format);
    virtual void SetTime(long time);
    virtual long GetTime();
    virtual ~RateConverter();
    virtual int SetFastMode(int mode);
    virtual void SetInterpolation(int mode);
    virtual void SetPitch(long new_pitch);
    virtual unsigned long ConvertWholeSteps(MixBlock *block) = 0;
    virtual unsigned long ConvertHalfSteps(MixBlock *block) = 0;
    virtual unsigned long ConvertAnySteps(MixBlock *block) = 0;

protected:
    unsigned long step;
    long pitch;
    long rate_ratio;
    long channels;
    unsigned long fraction;
    int is_fast;
    MixSource *source;
    unsigned long buffer_size;
    int is_first_read;
    long block_size;
    int interpolation;
};

class LinearRateConverter : public RateConverter {
public:
    LinearRateConverter();

    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~LinearRateConverter();
    virtual unsigned long ConvertWholeSteps(MixBlock *block);
    virtual unsigned long ConvertHalfSteps(MixBlock *block);
    virtual unsigned long ConvertAnySteps(MixBlock *block);

private:
    void ClearBuffer();
    void FreeBuffer();
    unsigned long Convert(MixBlock *block);

    MixBlock input;
    short last_sample[2];
    short previous_sample[2];
};

int CreateLinearRateConverter(LinearRateConverter **converter);
int CreateRateConverter(RateConverter **converter, MixFormat *format);
void DestroyRateConverter(RateConverter **converter);

#endif
