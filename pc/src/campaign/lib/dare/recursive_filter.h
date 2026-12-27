// recursive_filter.h -- the stage that filters samples with a list of factors
#ifndef CAMPAIGN_LIB_DARE_RECURSIVE_FILTER_H
#define CAMPAIGN_LIB_DARE_RECURSIVE_FILTER_H

#include "mix_source.h"
#include "resource_layout.h"

// All names of this header are invented.

// The factors of a filter and the last samples that it read and gave.
struct FilterTaps {
    FilterTaps(unsigned long new_count, const float *new_out_factors, const float *new_in_factors);
    FilterTaps(const FactorList *list);
    ~FilterTaps();

    static void *operator new(unsigned int size) { return SND_fn_pvMallocSnd(size); }
    static void operator delete(void *memory) { SND_fn_vFreeSnd(memory); }

    unsigned long count;
    float *out_factors;
    float *in_factors;
    float *last_in;
    float *last_out;
};

class RecursiveFilter : public MixSource {
public:
    RecursiveFilter();

    virtual int Open(MixSource *new_source);
    virtual int Reopen(MixSource *new_source, int input);
    virtual int Close(int input);
    virtual int SupportsFormat(MixFormat *other);
    virtual int IsValidFormat(MixFormat *other);
    virtual long GetTime();
    virtual int Read(MixBlock *block, unsigned long *written, void *owner);
    virtual ~RecursiveFilter();

    void SetTaps(const FactorList *list);
    void SetTaps(unsigned long count, const float *out_factors, const float *in_factors);

private:
    void GrowBuffers(MixBlock *block);
    void FreeBuffers();
    void Filter(const short *in, float *out, unsigned long *count);
    void FilterBlock(const short *in, short *out, unsigned long *count);

    MixSource *source;
    MixBlock buffer;
    float *sums;
    unsigned long buffer_size;
    long sample_size;
    FilterTaps *taps;
};

int CreateRecursiveFilter(RecursiveFilter **filter, MixFormat *format);
void DestroyRecursiveFilter(RecursiveFilter **filter);

#endif
