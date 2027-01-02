// fade_filter.h -- the stage that moves the volume of a sound over time
#ifndef CAMPAIGN_LIB_DARE_FADE_FILTER_H
#define CAMPAIGN_LIB_DARE_FADE_FILTER_H

#include "mix_source.h"

// All names of this header are invented.

// Where a fade stands, to let another sound go on with it.
struct FadeState {
    long samples_left;
    long target_volume;
    int is_fading;
    long current_volume;
};

class FadeFilter : public MixSource {
public:
    FadeFilter();

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int SetFormat(MixFormat *new_format);
    virtual void SetVolume(long volume);
    virtual long GetTime();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~FadeFilter();

    void SetFixedVolume(long volume);
    void Fade(long time, long shape, long volume);
    void GetState(FadeState *state);
    void SetState(const FadeState *state);

private:
    long unk_20;
    MixSource *source;
    long base_volume;
    long samples_left;
    long target_volume;
    int is_fading;
    long fade_time;
    long fade_shape;
    long start_volume;
    long current_volume;
};

int CreateFadeFilter(FadeFilter **filter, MixFormat *format);
void DestroyFadeFilter(FadeFilter **filter);

#endif
