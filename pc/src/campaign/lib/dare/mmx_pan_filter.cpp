// mmx_pan_filter.cpp -- sets the volume of the speakers with MMX instructions

#include "pan_filter.h"

extern "C" {
#include "sndreal.h"
}

// These three are written in assembly.
void CopyMonoToStereo(const void *samples, void *target, unsigned long size);
void ScaleMonoToStereo(const void *samples, void *target, unsigned long size, long left, long right);
void ScaleStereo(const void *samples, void *target, unsigned long size, long left, long right);

// MmxPanFilter::ClearBuffer: starts without memory for the samples of the source
void MmxPanFilter::ClearBuffer()
{
    input.samples = 0;
    input.data = 0;
    buffer_size = 0;
}

// MmxPanFilter::FreeBuffer: frees the memory for the samples of the source
void MmxPanFilter::FreeBuffer()
{
    if (input.data) {
        SND_fn_vFreeSnd(input.data);
        input.data = 0;
        buffer_size = 0;
    }
}

// MmxPanFilter::Read: reads a block and spreads it to the speakers
int MmxPanFilter::Read(MixBlock *block, unsigned long *written, void *owner)
{
    if (state == STATE_ENDED) {
        *written = 0;
        return MIX_ENDED;
    }
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    if (base_volume != VOLUME_ONE) {
        left_volume = SND_fn_rMulRealRealSnd(base_volume, wanted_left_volume);
        right_volume = SND_fn_rMulRealRealSnd(base_volume, wanted_right_volume);
    } else {
        left_volume = wanted_left_volume;
        right_volume = wanted_right_volume;
    }
    left_gain = left_volume >> 2;
    right_gain = right_volume >> 2;
    if (buffer_size < block->samples * source_block_size) {
        buffer_size = block->samples * source_block_size;
        if (input.data) {
            input.data = SND_fn_pvReAllocSnd(input.data, buffer_size);
        } else {
            input.data = SND_fn_pvMallocSnd(buffer_size);
        }
    }
    unsigned long count;
    input.samples = block->samples;
    int result = source->Read(&input, &count, this);
    if (result == MIX_SILENCE) {
        *written = block->samples;
        return result;
    }
    if (result == MIX_PART_START || result == MIX_ENDED) {
        state = STATE_ENDED;
    }
    if (count == 0) {
        *written = 0;
        return result;
    }
    void *target = block->data;
    void *samples = input.data;
    if (source_channels == 1) {
        if (format.channels == 1) {
            ScaleMono((short *)samples, (short *)target, count);
        } else {
            if (left_gain == GAIN_ONE && right_gain == GAIN_ONE) {
                CopyMonoToStereo(samples, target, count * source_block_size);
            } else {
                ScaleMonoToStereo(samples, target, count * source_block_size, left_gain, right_gain);
            }
        }
    } else {
        if (left_gain == GAIN_ONE && right_gain == GAIN_ONE) {
            SND_fn_vMemCopySnd(target, samples, count * source_block_size);
        } else {
            ScaleStereo(samples, target, count * source_block_size, left_gain, right_gain);
        }
    }
    *written = count;
    return result;
}

// MmxPanFilter::MmxPanFilter
inline MmxPanFilter::MmxPanFilter()
{
    ClearBuffer();
}

// MmxPanFilter::~MmxPanFilter
MmxPanFilter::~MmxPanFilter()
{
    FreeBuffer();
}

// CreateMmxPanFilter: makes the stage in the form that uses the MMX instructions
int CreateMmxPanFilter(MmxPanFilter **filter)
{
    MmxPanFilter *new_filter = new MmxPanFilter;
    if (new_filter) {
        *filter = new_filter;
        return 0;
    }
    return -1;
}
