// low_pass_filter.cpp -- the stage that takes the high tones away

#include <math.h>

#include "low_pass_filter.h"

#define FILTER_PI 3.1415927f

// Tangent: the tangent of an angle
float Tangent(float angle)
{
    return (float)tan(angle);
}

// LowPassFilter::LowPassFilter
LowPassFilter::LowPassFilter()
{
    source = 0;
    out_1 = 0;
    out_2 = 0;
    in_1 = 0;
    in_2 = 0;
    in_factor_0 = 0;
    in_factor_1 = 0;
    in_factor_2 = 0;
    out_factor_1 = 0;
    out_factor_2 = 0;
    buffer_size = 0;
    sample_size = 0;
    buffer.samples = 0;
    buffer.data = 0;
    frequency = -1.0f;
}

// LowPassFilter::~LowPassFilter
LowPassFilter::~LowPassFilter()
{
    FreeBuffer();
}

// LowPassFilter::Reopen: gives the input another source, or the old one if the new one does not fit
int LowPassFilter::Reopen(MixSource *new_source, int input)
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

// LowPassFilter::Close: takes the source away
int LowPassFilter::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// LowPassFilter::SupportsFormat: one channel of 16 bits
int LowPassFilter::SupportsFormat(MixFormat *other)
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

// LowPassFilter::IsValidFormat: whether a format is that of the stage, apart from the channels
int LowPassFilter::IsValidFormat(MixFormat *other)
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

// LowPassFilter::GetTime: the time of the source
long LowPassFilter::GetTime()
{
    if (source) {
        return source->GetTime();
    }
    return MIX_NO_TIME;
}

// LowPassFilter::FindCoefficients: works out the factors for the frequency
void LowPassFilter::FindCoefficients()
{
    float k = Tangent(frequency / (float)(unsigned long)format.rate * FILTER_PI);
    float damping = 2.0f * (float)cos(FILTER_PI / 4.0f) * k;
    float k_square = k * k;
    float norm = 1.0f / (k_square + damping + 1.0f);
    in_factor_0 = in_factor_2 = k_square * norm;
    in_factor_1 = 2.0f * in_factor_0;
    float slope = 2.0f * (k_square - 1.0f);
    out_factor_1 = slope * norm;
    out_factor_2 = (1.0f - damping + k_square) * norm;
}

// LowPassFilter::GrowBuffer: makes room for the samples of the source
void LowPassFilter::GrowBuffer(MixBlock *block)
{
    unsigned long size = sample_size * block->samples;
    if (buffer_size < size) {
        buffer_size = size;
        if (buffer.data) {
            buffer.data = SND_fn_pvReAllocSnd(buffer.data, size);
        } else {
            buffer.data = SND_fn_pvMallocSnd(size);
        }
    }
    buffer.samples = block->samples;
}

// LowPassFilter::FreeBuffer: frees the memory for the samples of the source
void LowPassFilter::FreeBuffer()
{
    if (buffer.data) {
        SND_fn_vFreeSnd(buffer.data);
        buffer.data = 0;
    }
}

// LowPassFilter::Filter: takes the high tones out of a block
void LowPassFilter::Filter(const short *in, short *out, unsigned long *count)
{
    unsigned long i;
    for (i = 0; i < *count; i++) {
        float value = in[i] * in_factor_0 + in_factor_2 * in_2 + in_1 * in_factor_1 - out_factor_1 * out_1
            - out_factor_2 * out_2;
        out_2 = out_1;
        out_1 = value;
        in_2 = in_1;
        in_1 = in[i];
        if (value >= 32767.0f) {
            out[i] = 32767;
        } else if (value < -32768.0f) {
            out[i] = -32768;
        } else {
            out[i] = (short)value;
        }
    }
}

// LowPassFilter::Refresh: works out the factors again
void LowPassFilter::Refresh()
{
    FindCoefficients();
}

// CreateLowPassFilter: makes a stage that gives samples in a format
int CreateLowPassFilter(LowPassFilter **filter, MixFormat *format)
{
    LowPassFilter *new_filter = new LowPassFilter;
    if (new_filter) {
        if (!new_filter->SetFormat(format)) {
            delete new_filter;
            return -1;
        }
        *filter = new_filter;
        return 0;
    }
    return -1;
}

// LowPassFilter::Read: reads from the source and filters what it gave
int LowPassFilter::Read(MixBlock *block, unsigned long *written, void *owner)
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
    GrowBuffer(block);
    int result = source->Read(&buffer, written, this);
    switch (result) {
    case MIX_DATA:
        Filter((short *)buffer.data, (short *)block->data, written);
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
