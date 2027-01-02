// recursive_filter.cpp -- the stage that filters samples with a list of factors

#include "recursive_filter.h"

// FilterTaps::FilterTaps: copies the factors of a filter
FilterTaps::FilterTaps(unsigned long new_count, const float *new_out_factors, const float *new_in_factors)
{
    count = new_count;
    out_factors = (float *)SND_fn_pvMallocSnd(new_count * sizeof(float));
    in_factors = (float *)SND_fn_pvMallocSnd(new_count * sizeof(float));
    last_in = (float *)SND_fn_pvMallocSnd(new_count * sizeof(float));
    last_out = (float *)SND_fn_pvMallocSnd(new_count * sizeof(float));
    SND_fn_vMemCopySnd(out_factors, new_out_factors, new_count * sizeof(float));
    SND_fn_vMemCopySnd(in_factors, new_in_factors, new_count * sizeof(float));
    for (unsigned long i = 0; i < count; i++) {
        last_out[i] = 0;
        last_in[i] = 0;
    }
}

// FilterTaps::FilterTaps: copies the factors of a filter that takes only the present sample
FilterTaps::FilterTaps(const FactorList *list)
{
    unsigned long size = list->count * sizeof(float);
    count = list->count;
    out_factors = (float *)SND_fn_pvMallocSnd(size);
    in_factors = (float *)SND_fn_pvMallocSnd(size);
    last_in = (float *)SND_fn_pvMallocSnd(size);
    last_out = (float *)SND_fn_pvMallocSnd(size);
    const float *factors = list->factors;
    for (long i = 0; i < list->count; i++, factors++) {
        out_factors[i] = *factors;
        in_factors[i] = i == 0 ? 1.0f : 0.0f;
        last_out[i] = 0;
        last_in[i] = 0;
    }
}

// FilterTaps::~FilterTaps
FilterTaps::~FilterTaps()
{
    if (out_factors) {
        SND_fn_vFreeSnd(out_factors);
    }
    if (in_factors) {
        SND_fn_vFreeSnd(in_factors);
    }
    if (last_in) {
        SND_fn_vFreeSnd(last_in);
    }
    if (last_out) {
        SND_fn_vFreeSnd(last_out);
    }
}

// RecursiveFilter::Reopen: gives the input another source, or the old one if the new one does not fit
int RecursiveFilter::Reopen(MixSource *new_source, int input)
{
    MixSource *old_source = source;
    if (Close(input)) {
        if (Open(new_source) == MIX_NO_INPUT) {
            Open(old_source);
            return 0;
        }
        return 1;
    }
    return 0;
}

// RecursiveFilter::Close: takes the source away
int RecursiveFilter::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// RecursiveFilter::SupportsFormat: one channel of 16 bits
int RecursiveFilter::SupportsFormat(MixFormat *other)
{
    if (other->type != MIX_FORMAT_PCM) {
        return 0;
    }
    if (other->bits != 16) {
        return 0;
    }
    if (other->channels != 1) {
        return 0;
    }
    return 1;
}

// RecursiveFilter::IsValidFormat: whether a format is that of the stage, apart from the channels
int RecursiveFilter::IsValidFormat(MixFormat *other)
{
    if (other->type != format.type) {
        return 0;
    }
    if (other->bits != format.bits) {
        return 0;
    }
    if (other->rate != format.rate) {
        return 0;
    }
    return 1;
}

// RecursiveFilter::GetTime: the time of the source
long RecursiveFilter::GetTime()
{
    if (source) {
        return source->GetTime();
    }
    return MIX_NO_TIME;
}

// RecursiveFilter::SetTaps: takes the factors of a filter
void RecursiveFilter::SetTaps(unsigned long count, const float *out_factors, const float *in_factors)
{
    delete taps;
    taps = new FilterTaps(count, out_factors, in_factors);
}

// RecursiveFilter::FreeBuffers: frees the memory for the samples
void RecursiveFilter::FreeBuffers()
{
    if (buffer.data) {
        SND_fn_vFreeSnd(buffer.data);
        buffer.data = 0;
    }
    if (sums) {
        SND_fn_vFreeSnd(sums);
        sums = 0;
    }
}

// RecursiveFilter::Filter: adds up the products of the factors and the last samples
void RecursiveFilter::Filter(const short *in, float *out, unsigned long *count)
{
    unsigned long tap_count = taps->count;
    unsigned long i;
    unsigned long j;
    unsigned long k;
    for (i = 0; i < tap_count && i < *count; i++) {
        out[i] = 0;
        for (j = 0; j <= i; j++) {
            out[i] += in[i - j] * taps->in_factors[j];
        }
        for (j = 1; j <= i; j++) {
            out[i] -= taps->out_factors[j] * out[i - j];
        }
        for (j = i + 1, k = 0; j < tap_count; j++, k++) {
            out[i] += taps->last_in[k] * taps->in_factors[j] - taps->last_out[k] * taps->out_factors[j];
        }
    }
    for (i = tap_count; i < *count; i++) {
        out[i] = 0;
        for (j = 0; j < tap_count; j++) {
            out[i] += in[i - j] * taps->in_factors[j];
        }
        for (j = 1; j < tap_count; j++) {
            out[i] -= taps->out_factors[j] * out[i - j];
        }
    }
    k = 0;
    if (*count <= tap_count) {
        k = tap_count - *count;
    }
    for (i = 0; i < k; i++) {
        taps->last_in[i] = *(taps->last_in + (k + i));
        taps->last_out[i] = *(taps->last_out + (k + i));
    }
    for (i = k; i < tap_count; i++) {
        taps->last_in[i] = in[*count - i - 1];
        taps->last_out[i] = out[*count - i - 1];
    }
}

// RecursiveFilter::~RecursiveFilter
RecursiveFilter::~RecursiveFilter()
{
    FreeBuffers();
    delete taps;
}

// RecursiveFilter::FilterBlock: filters a block and keeps the result within 16 bits
void RecursiveFilter::FilterBlock(const short *in, short *out, unsigned long *count)
{
    float *sum = sums;
    Filter(in, sum, count);
    short *target = out;
    for (unsigned long i = 0; i < *count; i++, sum++, target++) {
        float value = *sum;
        if (value >= 32767.0f) {
            *target = 32767;
        } else if (value < -32768.0f) {
            *target = -32768;
        } else {
            *target = (short)value;
        }
    }
}

// RecursiveFilter::Read: reads from the source and filters what it gave
int RecursiveFilter::Read(MixBlock *block, unsigned long *written, void *owner)
{
    switch (state) {
    case STATE_PLAYING:
        break;
    case STATE_PAUSED:
        *written = 0;
        return MIX_PAUSED;
    case STATE_ENDED:
        *written = 0;
        return MIX_ENDED;
    default:
        *written = 0;
        return MIX_ERROR;
    }
    GrowBuffers(block);
    int result = source->Read(&buffer, written, this);
    switch (result) {
    case MIX_DATA:
        FilterBlock((short *)buffer.data, (short *)block->data, written);
        break;
    case MIX_ERROR:
    case MIX_SILENCE:
        break;
    case MIX_PAUSED:
    case MIX_ENDED:
    case MIX_PART_START:
    case MIX_PART_END:
    case MIX_FINISHED:
    case MIX_SILENT_PART_START:
    case MIX_SILENT_PART_END:
        *written = 0;
        break;
    default:
        *written = 0;
        break;
    }
    return result;
}
