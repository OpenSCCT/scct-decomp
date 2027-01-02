// pan_filter.cpp -- the stage that sets the volume of the left and the right speaker

#include "pan_filter.h"

#include "volume_tables.h"

// CreatePanFilter: makes a stage that gives samples in a format
int CreatePanFilter(PanFilter **filter, MixFormat *format)
{
    if (CreateMmxPanFilter((MmxPanFilter **)filter) == 0) {
        PanFilter *new_filter = *filter;
        if (!new_filter->SetFormat(format)) {
            delete new_filter;
            return -1;
        }
        return 0;
    }
    return -1;
}

// PanFilter::PanFilter
PanFilter::PanFilter()
{
    source = 0;
    source_block_size = 0;
    block_size = 0;
    wanted_left_volume = VOLUME_ONE;
    wanted_right_volume = VOLUME_ONE;
    left_volume = VOLUME_ONE;
    right_volume = VOLUME_ONE;
    left_gain = GAIN_ONE;
    right_gain = GAIN_ONE;
    base_volume = VOLUME_ONE;
    source_channels = 1;
}

// PanFilter::~PanFilter
PanFilter::~PanFilter()
{
}

// PanFilter::SetFormat: takes a format and works out the size of a sample
int PanFilter::SetFormat(MixFormat *new_format)
{
    if (!IsValidFormat(new_format)) {
        return 0;
    }
    format = *new_format;
    block_size = format.channels * 2;
    return 1;
}

// PanFilter::SetVolumes: sets the volume of each speaker
void PanFilter::SetVolumes(long left, long right)
{
    wanted_left_volume = left;
    wanted_right_volume = right;
}

// PanFilter::GetWantedVolumes: the volumes that were set last
void PanFilter::GetWantedVolumes(long *left, long *right)
{
    *left = wanted_left_volume;
    *right = wanted_right_volume;
}

// PanFilter::GetVolumes: the volumes of the last block
void PanFilter::GetVolumes(long *left, long *right)
{
    *left = left_volume;
    *right = right_volume;
}

// PanFilter::SetTime: passes a time on to the source
void PanFilter::SetTime(long time)
{
    if (source) {
        source->SetTime(time);
    }
}

// PanFilter::GetTime: the time of the source
long PanFilter::GetTime()
{
    if (source) {
        return source->GetTime();
    }
    return MIX_NO_TIME;
}

// PanFilter::Reopen: gives the input another source, or the old one if the new one does not fit
int PanFilter::Reopen(MixSource *new_source, int input)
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

// PanFilter::Close: takes the source away
int PanFilter::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// PanFilter::SupportsFormat: whether a format is that of the stage, apart from the channels
int PanFilter::SupportsFormat(MixFormat *other)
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

// PanFilter::SetVolume: sets the volume, in decibels, that both speakers share
void PanFilter::SetVolume(long volume)
{
    base_volume = ConvertDecibelToLinear(volume);
}

// PanFilter::ScaleMono: copies samples and applies the volume of the left speaker
void PanFilter::ScaleMono(const short *samples, short *target, unsigned long count)
{
    if (left_gain == GAIN_ONE && right_gain == GAIN_ONE) {
        SND_fn_vMemCopySnd(target, samples, source_block_size * count);
        return;
    }
    for (unsigned long sample = 0; sample < count; sample++) {
        *target = (short)((*samples * left_gain) >> GAIN_SHIFT);
        samples++;
        target++;
    }
}
