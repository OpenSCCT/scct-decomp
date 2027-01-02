// mix_chain.h -- the stages a sound goes through before the mixer adds it to the others
#ifndef CAMPAIGN_LIB_DARE_MIX_CHAIN_H
#define CAMPAIGN_LIB_DARE_MIX_CHAIN_H

#include "decoder.h"
#include "fade_filter.h"
#include "pan_filter.h"
#include "rate_converter.h"

extern "C" {
#include "sndxdmic.h"
}

// All names of this header are invented.

// The order is decoder, rate converter, pan filter and fade filter.
class MixChain {
public:
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    MixChain();
    ~MixChain();

    int IsPcmFormat(MixFormat *format);
    void SetParam(const PrivateSoundParam *param);
    long GetTime();
    void SetTime(long time);
    void GetVolumes(long *left, long *right);
    void Fade(long time, long shape, long volume);
    void SetFixedVolume(long volume);
    void Pause();
    void Resume();
    int Open(MixSource *source);
    int Close(int input);
    MixSource *GetOutput();
    TDecoder *GetDecoder();
    void GetFadeState(FadeState *state);
    void SetFadeState(const FadeState *state);
    int SetFormats(MixFormat *new_input, MixFormat *new_output, int type, tdstBlockResourceMem *resource);
    int Reopen(MixFormat *new_input, MixFormat *new_output, int type, tdstBlockResourceMem *resource);

private:
    int Build(tdstBlockResourceMem *resource);
    int Fail();
    void FreeStages();
    int SetOutputFormat(MixFormat *format);
    int SetInputFormat(MixFormat *format);

    MixFormat input_format;
    MixFormat output_format;
    int decoder_type;
    TDecoder *decoder;
    RateConverter *converter;
    PanFilter *pan;
    FadeFilter *fade;
    int fade_input;
    int converter_input;
    int pan_input;
    long dolby_angle;
    long latency;
};

int CreateMixChain(MixChain **chain, MixFormat *input, MixFormat *output, int type, tdstBlockResourceMem *resource);
void DestroyMixChain(MixChain **chain);

#endif
