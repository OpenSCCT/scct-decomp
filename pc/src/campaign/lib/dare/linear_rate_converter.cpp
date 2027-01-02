// linear_rate_converter.cpp -- plays samples at another rate and draws straight lines between them

#include "rate_converter.h"

extern "C" __declspec(dllimport) void __stdcall DebugBreak(void);

// LinearRateConverter::ClearBuffer: starts without memory for the samples of the source
void LinearRateConverter::ClearBuffer()
{
    input.data = 0;
    input.samples = 0;
}

// LinearRateConverter::FreeBuffer: frees the memory for the samples of the source
void LinearRateConverter::FreeBuffer()
{
    if (input.data) {
        SND_fn_vFreeSnd(input.data);
        input.data = 0;
        input.samples = 0;
        buffer_size = 0;
    }
}

// LinearRateConverter::Convert: chooses the quickest way for the present step
__forceinline unsigned long LinearRateConverter::Convert(MixBlock *block)
{
    if (fraction == 0 && (step & STEP_FRACTION) == 0 && is_fast == 1) {
        return ConvertWholeSteps(block);
    }
    if ((!STEPS_DIFFER(step, STEP_HALF) || !STEPS_DIFFER(step, STEP_QUARTER)) && is_fast == 1 && interpolation == 0) {
        return ConvertHalfSteps(block);
    }
    return ConvertAnySteps(block);
}

// LinearRateConverter::Read: reads as many samples as the step asks for and converts them. The last two samples are
// kept for the next read.
int LinearRateConverter::Read(MixBlock *block, unsigned long *written, void *owner)
{
    unsigned long count = 0;
    int result;
    MixBlock rest;
    if (!source) {
        DebugBreak();
    }
    if (state == STATE_ENDED) {
        *written = 0;
        return MIX_ENDED;
    }
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    if (step == STEP_ONE) {
        is_first_read = 1;
        return source->Read(block, written, this);
    }
    unsigned long end = block->samples * step + fraction;
    unsigned long samples = (end >> STEP_SHIFT) + 1;
    if (end & STEP_FRACTION) {
        samples++;
    }
    if (buffer_size < samples * block_size) {
        buffer_size = samples * block_size;
        if (input.data) {
            input.data = SND_fn_pvReAllocSnd(input.data, buffer_size);
        } else {
            input.data = SND_fn_pvMallocSnd(buffer_size);
        }
    }
    input.samples = samples;
    if (is_first_read) {
        result = source->Read(&input, &count, this);
        rest.samples = input.samples;
    } else {
        short *data = (short *)input.data;
        if (fraction) {
            SND_fn_vMemCopySnd(data, previous_sample, format.channels * 2);
            SND_fn_vMemCopySnd(data + format.channels, last_sample, format.channels * 2);
        } else {
            SND_fn_vMemCopySnd(data, last_sample, format.channels * 2);
        }
        rest.samples = 0;
        if (samples > 1) {
            data = (short *)input.data;
            if (fraction == 0) {
                rest.samples = input.samples - 1;
                rest.data = data + format.channels;
                result = source->Read(&rest, &count, this);
            } else {
                rest.samples = input.samples - 2;
                rest.data = data + format.channels * 2;
                result = source->Read(&rest, &count, this);
            }
        } else {
            result = MIX_DATA;
        }
    }
    if (result == MIX_PART_END || result == MIX_DATA || (result == MIX_PART_START && count == rest.samples)) {
        short *data = (short *)input.data;
        if (input.samples >= 2) {
            SND_fn_vMemCopySnd(last_sample, data + (input.samples - 1) * format.channels, format.channels * 2);
            SND_fn_vMemCopySnd(previous_sample, data + (input.samples - 2) * format.channels, format.channels * 2);
        } else {
            SND_fn_vMemCopySnd(previous_sample, last_sample, format.channels * 2);
            SND_fn_vMemCopySnd(last_sample, data, format.channels * 2);
        }
        is_first_read = 0;
        count = Convert(block);
    }
    *written = count;
    if (count > block->samples) {
        *written = block->samples;
    }
    if ((((result == MIX_PAUSED || result == MIX_PART_START || result == MIX_ENDED) && count <= rest.samples) ||
         result == MIX_FINISHED) && count) {
        MixBlock part;
        part.data = block->data;
        part.samples = ((*written << STEP_SHIFT) - fraction) / step;
        if (part.samples > 0) {
            part.samples--;
        }
        short *data = (short *)input.data;
        if (*written >= 2) {
            SND_fn_vMemCopySnd(last_sample, data + (*written - 1) * format.channels, format.channels * 2);
            SND_fn_vMemCopySnd(previous_sample, data + (*written - 2) * format.channels, format.channels * 2);
        } else {
            SND_fn_vMemCopySnd(previous_sample, last_sample, format.channels * 2);
            SND_fn_vMemCopySnd(last_sample, data, format.channels * 2);
        }
        is_first_read = 0;
        *written = Convert(&part);
    }
    return result;
}

// LinearRateConverter::LinearRateConverter
LinearRateConverter::LinearRateConverter()
{
    interpolation = 0;
    for (int channel = 0; channel < 2; channel++) {
        last_sample[channel] = 0;
        previous_sample[channel] = 0;
    }
    ClearBuffer();
}

// LinearRateConverter::~LinearRateConverter
LinearRateConverter::~LinearRateConverter()
{
    FreeBuffer();
}
