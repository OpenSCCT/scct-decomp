// modal_filter.cpp -- the stage that lets a body ring in its own tones

#include <math.h>

#include "modal_filter.h"

#define TWO_PI 6.2831855f

// ModalFilter::ModalFilter
ModalFilter::ModalFilter()
{
    source = 0;
    resonator_count = 0;
    modes = 0;
    resonators = 0;
    sums = 0;
    sum_count = 0;
    buffer_size = 0;
    sample_size = 0;
    is_silent = 0;
    has_sse = 0;
    volume = 1.0f;
    buffer.samples = 0;
    buffer.data = 0;
    has_sse = SND_Is_SSE_Supported();
}

// ModalFilter::Reopen: gives the input another source, or the old one if the new one does not fit
int ModalFilter::Reopen(MixSource *new_source, int input)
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

// ModalFilter::Close: takes the source away
int ModalFilter::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// ModalFilter::SupportsFormat: one channel of 16 bits
int ModalFilter::SupportsFormat(MixFormat *other)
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

// ModalFilter::IsValidFormat: whether a format is that of the stage, apart from the channels
int ModalFilter::IsValidFormat(MixFormat *other)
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

// ModalFilter::GetTime: the time of the source
long ModalFilter::GetTime()
{
    if (source) {
        return source->GetTime();
    }
    return MIX_NO_TIME;
}

// ModalFilter::FindFactors: makes a resonator for each mode
void ModalFilter::FindFactors()
{
    if (!modes) {
        return;
    }
    unsigned long count = modes->count;
    if (count > resonator_count) {
        if (resonators) {
            SND_fn_vFreeSnd(resonators);
        }
        resonators = (Resonator *)SND_fn_pvMallocSnd(count * sizeof(Resonator));
    }
    if (count != resonator_count) {
        for (unsigned long i = 0; i < count; i++) {
            resonators[i].out_2 = 0;
            resonators[i].out_1 = 0;
        }
    }
    resonator_count = count;
    float rate = (float)(unsigned long)format.rate;
    const Mode *mode = modes->modes;
    for (long i = 0; i < modes->count; i++, mode++) {
        float radius = (float)exp(mode->decay * (1.0f / rate));
        resonators[i].square_radius = radius * radius;
        float angle = mode->frequency * (1.0f / rate) * TWO_PI;
        resonators[i].feedback = 2.0f * (float)cos(angle) * radius;
        if (mode->frequency < rate * 0.5f) {
            resonators[i].in_factor = (float)sin(angle) * mode->volume * radius;
        } else {
            resonators[i].in_factor = 0;
        }
    }
}

// ModalFilter::HasEnded: whether nothing rings
int ModalFilter::HasEnded()
{
    return is_silent;
}

// ModalFilter::GrowBuffers: makes room for the samples of the source and for the sums
void ModalFilter::GrowBuffers(MixBlock *block)
{
    unsigned long size = sample_size * (block->samples + 1);
    if (buffer_size < size) {
        buffer_size = size;
        buffer.data = buffer.data ? SND_fn_pvReAllocSnd(buffer.data, size) : SND_fn_pvMallocSnd(size);
    }
    buffer.samples = block->samples;
    if (sum_count < block->samples) {
        if (sums) {
            sums = (float *)SND_fn_pvReAllocSnd(sums, block->samples * sizeof(float));
        } else {
            sums = (float *)SND_fn_pvMallocSnd(block->samples * sizeof(float));
        }
    }
    sum_count = block->samples;
}

// ModalFilter::FreeBuffers: frees the memory for the samples
void ModalFilter::FreeBuffers()
{
    if (buffer.data) {
        SND_fn_vFreeSnd(buffer.data);
        buffer.data = 0;
    }
    if (sums) {
        SND_fn_vFreeSnd(sums);
        sums = 0;
    }
    if (resonators) {
        SND_fn_vFreeSnd(resonators);
        resonators = 0;
    }
}

// ModalFilter::IsRinging: whether one of the modes can still be heard
int ModalFilter::IsRinging()
{
    int is_ringing = 0;
    for (unsigned long i = 0; i < resonator_count; i++) {
        if ((float)fabs(resonators[i].out_1) >= 32.0f || (float)fabs(resonators[i].out_2) >= 32.0f) {
            is_ringing = 1;
            break;
        }
    }
    return is_ringing;
}

// CreateModalFilter: makes a stage that gives samples in a format
int CreateModalFilter(ModalFilter **filter, MixFormat *format)
{
    ModalFilter *new_filter = new ModalFilter;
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

// ModalFilter::~ModalFilter
ModalFilter::~ModalFilter()
{
    FreeBuffers();
}

// ModalFilter::Refresh: works out the factors again
void ModalFilter::Refresh()
{
    FindFactors();
}

// ModalFilter::Read: reads from the source and lets the body ring
int ModalFilter::Read(MixBlock *block, unsigned long *written, void *owner)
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
    case MIX_SILENCE:
        SND_fn_vMemsetSnd(buffer.data, 0, *written * 2);
    case MIX_DATA: {
        int was_silence = result == MIX_SILENCE;
        is_silent = !IsAudible((short *)buffer.data, written, &was_silence);
        if (is_silent) {
            result = MIX_SILENCE;
            break;
        }
        Filter((short *)buffer.data, (short *)block->data, written);
        result = MIX_DATA;
        break;
    }
    case MIX_ERROR:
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
