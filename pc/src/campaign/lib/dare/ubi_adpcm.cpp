// ubi_adpcm.cpp -- the arithmetic of the publisher's own ADPCM format, an adaptive predictor for one channel

#include "ubi_adpcm.h"
#include <string.h>

#define SIGN(value) ((value) >= 0 ? 1 : -1)
#define MAGNITUDE(value) ((value) > 0 ? (value) : -(value))

// LimitPole: the first pole as the update of the second one sees it
long LimitPole(long pole)
{
    if (pole <= 0x200) {
        return pole << 2;
    }
    return SIGN(pole) << 11;
}

// ClampToShort: limits a value to 16 bits
static inline long ClampToShort(long value)
{
    if (value > 32767) {
        value = 32767;
    } else if (value < -32768) {
        value = -32768;
    }
    return value;
}

// UpdatePredictor: adapts the poles and zeros to the last difference
void UpdatePredictor(AdpcmState *state, long sum)
{
    if (sum + state->differences[0] != 0) {
        long sign1 = SIGN(state->differences[1] + state->sums[0]);
        long sign0 = SIGN(sum + state->differences[0]);
        long pole1 = state->poles[0] * 255;
        state->poles[0] = (short)((pole1 + ((3 * sign0 * sign1) << 10)) >> 8);
        long limit = LimitPole(state->poles[0]);
        long sign2 = SIGN(state->differences[2] + state->sums[1]);
        long pole2 = state->poles[1] * 127;
        state->poles[1] = (short)(((pole2 + sign0 * ((sign2 << 10) - sign1 * limit)) << 1) >> 8);
    } else {
        state->poles[0] = (short)((state->poles[0] * 255) >> 8);
        state->poles[1] = (short)((state->poles[1] * 254) >> 8);
    }
    if (MAGNITUDE(state->poles[1]) > 0x300) {
        state->poles[1] = (short)(SIGN(state->poles[1]) * 0x300);
    }
    if (MAGNITUDE(state->poles[0]) > 0x3c0 - state->poles[1]) {
        state->poles[0] = (short)(SIGN(state->poles[0]) * (0x3c0 - state->poles[1]));
    }
    long sign = SIGN(state->differences[0]) << 11;
    state->sums[1] = state->sums[0];
    state->sums[0] = sum;
    state->zeros[0] = (short)(ClampToShort(SIGN(state->differences[1]) * sign + state->zeros[0] * 255) >> 8);
    state->zeros[1] = (short)(ClampToShort(SIGN(state->differences[2]) * sign + state->zeros[1] * 255) >> 8);
    state->zeros[2] = (short)(ClampToShort(SIGN(state->differences[3]) * sign + state->zeros[2] * 255) >> 8);
    state->zeros[3] = (short)(ClampToShort(SIGN(state->differences[4]) * sign + state->zeros[3] * 255) >> 8);
}

// StoreSample: remembers a sample of a code of 4 bits and adapts the predictor and the step
void StoreSample(AdpcmState *state, long difference, long sample, long code, long, long sum)
{
    state->differences[4] = state->differences[3];
    state->differences[3] = state->differences[2];
    state->differences[2] = state->differences[1];
    state->differences[1] = state->differences[0];
    state->differences[0] = (short)difference;
    state->samples[1] = state->samples[0];
    state->samples[0] = (short)sample;
    UpdatePredictor(state, sum);
    state->step = (state->step * 0xf6 + GStepChanges4[MAGNITUDE(code)]) >> 8;
    if (state->step < MINIMUM_STEP) {
        state->step = MINIMUM_STEP;
    }
    if (state->step > MAXIMUM_STEP) {
        state->step = MAXIMUM_STEP;
    }
}

// ResetAdpcmState: gets ready for the first sample
void ResetAdpcmState(AdpcmState *state)
{
    memset(state, 0, sizeof(AdpcmState));
    for (int i = 0; i < 4; i++) {
        state->samples[i] = 0;
        state->differences[i] = 0;
        state->zeros[i] = 0;
    }
    state->poles[0] = 0;
    state->poles[1] = 0;
    state->sums[0] = 0;
    state->sums[1] = 0;
    state->step = 0x500;
}

// DequantizeCode: the difference that a code stands for
void DequantizeCode(long code, const long *levels, const AdpcmState *state, long *difference, long size)
{
    long level = levels[size];
    long exponent = (state->step + level) >> 8;

    if (exponent <= 0) {
        *difference = 0;
        return;
    }
    long fraction = (state->step - (exponent << 8) + level) >> 3;
    exponent--;
    if (code >= 0) {
        *difference = ((2 << exponent) * GPositivePowers[fraction]) >> 10;
    } else {
        *difference = ((2 << exponent) * GNegativePowers[fraction]) >> 10;
    }
}

// PredictFromPoles: the part of the prediction that the last samples give
long PredictFromPoles(const AdpcmState *state)
{
    return (state->samples[0] * state->poles[0] + state->samples[1] * state->poles[1]) >> 10;
}

// PredictFromZeros: the part of the prediction that the last differences give
long PredictFromZeros(const AdpcmState *state)
{
    return (state->differences[0] * state->zeros[0] + state->differences[1] * state->zeros[1]
            + state->differences[2] * state->zeros[2] + state->differences[3] * state->zeros[3]) >> 10;
}

// GetLastSample: the last sample of the channel
long GetLastSample(const AdpcmState *state)
{
    return state->samples[0];
}

// GetLastDifference: the last difference of the channel
long GetLastDifference(const AdpcmState *state)
{
    return state->differences[0];
}

// StoreSample6: remembers a sample of a code of 6 bits and adapts the step
void StoreSample6(AdpcmState *state, long difference, long sample, long code, long, long)
{
    state->differences[0] = (short)difference;
    state->samples[0] = (short)sample;
    state->step = (state->step * 0xf6 + GStepChanges6[MAGNITUDE(code)]) / 256;
    if (state->step < MINIMUM_STEP) {
        state->step = MINIMUM_STEP;
    }
    if (state->step > MAXIMUM_STEP) {
        state->step = MAXIMUM_STEP;
    }
}
