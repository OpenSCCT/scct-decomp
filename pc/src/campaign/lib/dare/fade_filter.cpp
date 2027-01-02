// fade_filter.cpp -- the stage that moves the volume of a sound over time

#include "fade_filter.h"
#include "volume_tables.h"

extern "C" {
#include "sndreal.h"
}

// FadeFilter::~FadeFilter
FadeFilter::~FadeFilter()
{
}

// FadeFilter::Reopen: gives the input another source, or the old one if the new one does not fit
int FadeFilter::Reopen(MixSource *new_source, int input)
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

// FadeFilter::Close: takes the source away
int FadeFilter::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// FadeFilter::SetFormat: takes a format that the stage can handle
int FadeFilter::SetFormat(MixFormat *new_format)
{
    if (!IsValidFormat(new_format)) {
        return 0;
    }
    format = *new_format;
    return 1;
}

// FadeFilter::SupportsFormat: the stage does not touch the samples, any format will do
int FadeFilter::SupportsFormat(MixFormat *other)
{
    return 1;
}

// FadeFilter::GetTime: the time of the source
long FadeFilter::GetTime()
{
    if (source) {
        return source->GetTime();
    }
    return MIX_NO_TIME;
}

// FadeFilter::Read: works out the volume for this block and passes it to the source
int FadeFilter::Read(MixBlock *block, unsigned long *written, void *owner)
{
    long volume;
    if (state == STATE_ENDED) {
        *written = 0;
        return MIX_ENDED;
    }
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    if (is_fading) {
        long position = (1 << 16) - SND_fn_rDivRealRealSnd(samples_left, SND_fn_rMulRealRealSnd(format.rate, fade_time));
        volume = InterpolateVolume(position, fade_shape, start_volume, target_volume);
        current_volume = volume;
        samples_left = samples_left - (long)block->samples;
        if (samples_left < 0) {
            is_fading = 0;
        }
    } else {
        volume = target_volume;
    }
    if (base_volume) {
        volume += base_volume;
    }
    source->SetVolume(volume);
    int result = source->Read(block, written, this);
    if (result == MIX_PART_START || result == MIX_ENDED) {
        state = STATE_ENDED;
    }
    return result;
}

// FadeFilter::SetVolume: sets the volume that every fade is added to
void FadeFilter::SetVolume(long volume)
{
    base_volume = volume;
}

// FadeFilter::SetFixedVolume: ends a fade at a volume
void FadeFilter::SetFixedVolume(long volume)
{
    target_volume = volume;
    is_fading = 0;
}

// FadeFilter::GetState: tells where the fade stands
void FadeFilter::GetState(FadeState *state)
{
    state->is_fading = is_fading;
    state->samples_left = samples_left;
    state->current_volume = current_volume;
    state->target_volume = target_volume;
}

// FadeFilter::SetState: goes on with the fade of another sound
void FadeFilter::SetState(const FadeState *state)
{
    is_fading = state->is_fading;
    samples_left = state->samples_left;
    target_volume = state->target_volume;
    current_volume = state->current_volume;
}

// FadeFilter::FadeFilter
inline FadeFilter::FadeFilter()
{
    source = 0;
    is_fading = 0;
    samples_left = 0;
    current_volume = 0;
    target_volume = 0;
    base_volume = 0;
}

// CreateFadeFilter: makes a stage that gives samples in a format
int CreateFadeFilter(FadeFilter **filter, MixFormat *format)
{
    FadeFilter *new_filter = new FadeFilter;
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
