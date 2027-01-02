// modal_filter.h -- the stage that lets a body ring in its own tones
#ifndef CAMPAIGN_LIB_DARE_MODAL_FILTER_H
#define CAMPAIGN_LIB_DARE_MODAL_FILTER_H

#include "mix_source.h"
#include "resource_layout.h"

// All names of this header are invented, except that of the export.

extern "C" int __stdcall SND_Is_SSE_Supported();

// The filter of one mode and its last two samples.
struct Resonator {
    float square_radius;
    float feedback;
    float out_1;
    float out_2;
    float in_factor;
};

class ModalFilter : public MixSource {
public:
    ModalFilter();

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int IsValidFormat(MixFormat *other);
    virtual long GetTime();
    virtual int HasEnded();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~ModalFilter();

    void SetModes(float new_volume, const ModeList *new_modes);
    void Refresh();

private:
    void FindFactors();
    void GrowBuffers(MixBlock *block);
    void FreeBuffers();
    int IsLoud(const short *samples, unsigned long *count);
    int IsRinging();
    int IsAudible(const short *samples, unsigned long *count, int *is_silent);
    void ClearSums();
    void PackSums(const float *in, short *out, unsigned long *count);
    void Filter(const short *in, short *out, unsigned long *count);

    MixSource *source;
    unsigned long resonator_count;
    const ModeList *modes;
    Resonator *resonators;
    MixBlock buffer;
    float *sums;
    unsigned long sum_count;
    unsigned long buffer_size;
    long sample_size;
    int is_silent;
    int has_sse;
    float volume;
};

int CreateModalFilter(ModalFilter **filter, MixFormat *format);
void DestroyModalFilter(ModalFilter **filter);

#endif
