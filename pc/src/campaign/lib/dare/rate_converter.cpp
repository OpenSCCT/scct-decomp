// rate_converter.cpp -- the stages that play samples at another rate

#include "rate_converter.h"

extern "C" {
long __stdcall SND_fn_rMulRealRealSnd(long first, long second);
long __stdcall SND_fn_rDivRealRealSnd(long first, long second);
}

// RateConverter::RateConverter: starts at the rate of the source
RateConverter::RateConverter()
{
    step = STEP_ONE;
    pitch = STEP_ONE;
    rate_ratio = 1 << 16;
    channels = 0;
    fraction = 0;
    is_fast = 1;
    source = 0;
    buffer_size = 0;
    block_size = 0;
    interpolation = 1;
    is_first_read = 1;
}

// RateConverter::~RateConverter
RateConverter::~RateConverter()
{
}

// CreateRateConverter: makes a converter that gives samples in a format
int CreateRateConverter(RateConverter **converter, MixFormat *format)
{
    if (CreateLinearRateConverter((LinearRateConverter **)converter) == 0) {
        RateConverter *new_converter = *converter;
        if (!new_converter->SetFormat(format)) {
            delete new_converter;
            return -1;
        }
        return 0;
    }
    return -1;
}

// RateConverter::SetFormat: takes a format and works out the size of a sample
int RateConverter::SetFormat(MixFormat *new_format)
{
    int is_valid = MixSource::SetFormat(new_format);
    if (is_valid) {
        if (new_format->bits == 16) {
            channels = new_format->channels;
        } else {
            is_valid = 0;
        }
        block_size = new_format->channels * 2;
    }
    return is_valid;
}

// RateConverter::Reopen: gives the input another source, or the old one if the new one does not fit
int RateConverter::Reopen(MixSource *new_source, int input)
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

// RateConverter::Close: takes the source away
int RateConverter::Close(int input)
{
    if (input_count && input == 0) {
        input_count--;
        source = 0;
        return 1;
    }
    return 0;
}

// RateConverter::SetTime: passes a time on to the source
void RateConverter::SetTime(long time)
{
    if (source) {
        source->SetTime(time);
    }
}

// RateConverter::GetTime: the time of the source
long RateConverter::GetTime()
{
    if (source) {
        return source->GetTime();
    }
    return MIX_NO_TIME;
}

// RateConverter::SupportsFormat: whether a format is that of the converter, apart from the rate
int RateConverter::SupportsFormat(MixFormat *other)
{
    if (other->type != format.type) {
        return 0;
    }
    if (other->bits != format.bits) {
        return 0;
    }
    if (other->channels != format.channels) {
        return 0;
    }
    return 1;
}

// RateConverter::SetFastMode: allows the quick ways for simple steps. Returns whether the mode is on as asked.
int RateConverter::SetFastMode(int mode)
{
    if (mode == 1) {
        unsigned long new_step = (unsigned long)(rate_ratio * step) >> 16;
        if (new_step == STEP_QUARTER || new_step == STEP_HALF || (new_step & STEP_FRACTION) == 0) {
            is_fast = 1;
            return 1;
        }
        is_fast = 0;
        return 0;
    }
    is_fast = mode;
    return 1;
}

// RateConverter::SetInterpolation
void RateConverter::SetInterpolation(int mode)
{
    interpolation = mode;
}

#define PITCH_MAX 128.0f
#define PITCH_MIN 0.008f

// RateConverter::SetPitch: changes the pitch, a 16.16 number, while the sound plays
void RateConverter::SetPitch(long new_pitch)
{
    float factor = new_pitch * (1.0f / 65536.0f);
    if (factor > PITCH_MAX || factor < PITCH_MIN) {
        SND_fn_vDisplayError(E_uwSndInvalidDynParamForResource, "Dynamic Pitch is too high or too low.");
        if (factor > PITCH_MAX) {
            factor = PITCH_MAX;
        } else if (factor < PITCH_MIN) {
            factor = PITCH_MIN;
        }
    }
    pitch = (long)(factor * STEP_ONE + 0.5f);
    step = SND_fn_rMulRealRealSnd(pitch, rate_ratio);
    if (STEPS_DIFFER(step, STEP_ONE)) {
        is_fast = 0;
    }
}

// RateConverter::Open: takes a source and works out the step from the two rates
int RateConverter::Open(MixSource *new_source)
{
    MixFormat source_format;
    if (input_count) {
        return MIX_NO_INPUT;
    }
    new_source->GetFormat(&source_format);
    if (!SupportsFormat(&source_format)) {
        return MIX_NO_INPUT;
    }
    input_count++;
    source = new_source;
    rate_ratio = SND_fn_rDivRealRealSnd(source_format.rate, format.rate);
    if (rate_ratio == 1 << 14 || rate_ratio == 1 << 15 || rate_ratio - (rate_ratio & 0xffff0000) == 0) {
        is_fast = 1;
    } else {
        is_fast = 0;
    }
    step = SND_fn_rMulRealRealSnd(pitch, rate_ratio);
    return 0;
}

