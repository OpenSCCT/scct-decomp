/* ima_adpcm.c -- IMA ADPCM coder and decoder of the sound library, for one and two channels */
#include "ima_adpcm.h"

/* The tables were static. __declspec(selectany) puts each into a section of its own, so that every
   function can be proved alone. */

/* Step index change for each code; standard table of the IMA format. */
const __declspec(selectany) int ima_index_table[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8
};

/* Quantizer step sizes; standard table of the IMA format. */
const __declspec(selectany) int ima_step_size_table[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17,
    19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118,
    130, 143, 157, 173, 190, 209, 230, 253, 279, 307,
    337, 371, 408, 449, 494, 544, 598, 658, 724, 796,
    876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066,
    2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358,
    5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
};

/* Packs 16-bit samples of one channel into 4-bit codes, the first sample in the high half of a byte.
   The name is invented. */
void ima_adpcm_encode_mono(const short *samples, signed char *codes, int count, ImaAdpcmState *state)
{
    const short *input;
    signed char *output;
    int value;
    int sign;
    int delta;
    int difference;
    int step;
    int predicted;
    int change;
    int index;
    int output_buffer = 0;
    int high_half;

    if (count == 0)
        return;
    output = codes;
    input = samples;
    predicted = state->previous_value;
    index = state->step_index;
    step = ima_step_size_table[index];
    high_half = 1;
    for (; count > 0; count--) {
        value = *input++;
        difference = value - predicted;
        sign = (difference < 0) ? 8 : 0;
        if (sign)
            difference = -difference;
        delta = 0;
        change = step;
        if (difference >= step) {
            delta = 4;
            difference -= step;
        }
        step >>= 1;
        if (difference >= step) {
            delta |= 2;
            difference -= step;
        }
        step >>= 1;
        if (difference >= step)
            delta |= 1;
        change = ((delta * 2 + 1) * change) >> 3;
        if (sign)
            predicted -= change;
        else
            predicted += change;
        if (predicted > 32767)
            predicted = 32767;
        else if (predicted < -32768)
            predicted = -32768;
        delta |= sign;
        index += ima_index_table[delta];
        if (index < 0)
            index = 0;
        else if (index > 88)
            index = 88;
        step = ima_step_size_table[index];
        if (high_half)
            output_buffer = (delta & 0x0f) << 4;
        else
            *output++ = (signed char)((delta & 0x0f) | output_buffer);
        high_half = !high_half;
    }
    if (!high_half)
        *output = (signed char)output_buffer;
    state->previous_value = (short)predicted;
    state->step_index = (signed char)index;
}

/* Packs 16-bit samples of two channels into 4-bit codes, the left code in the high half of a byte.
   The name is invented. */
void ima_adpcm_encode_stereo(const short *samples, signed char *codes, int count, ImaAdpcmState *states)
{
    const short *input;
    signed char *output;
    int value;
    int sign;
    int delta;
    int difference;
    int step;
    int predicted;
    int change;
    int index;
    int output_buffer = 0;
    int left;
    int left_predicted;
    int left_index;
    int left_step;
    int right_predicted;
    int right_index;
    int right_step;

    if (count == 0)
        return;
    output = codes;
    input = samples;
    left_predicted = states[0].previous_value;
    left_index = states[0].step_index;
    left_step = ima_step_size_table[left_index];
    right_predicted = states[1].previous_value;
    right_index = states[1].step_index;
    right_step = ima_step_size_table[right_index];
    left = 1;
    for (; count > 0; count--) {
        value = *input++;
        if (left) {
            predicted = left_predicted;
            index = left_index;
            step = left_step;
        } else {
            predicted = right_predicted;
            index = right_index;
            step = right_step;
        }
        difference = value - predicted;
        sign = (difference < 0) ? 8 : 0;
        if (sign)
            difference = -difference;
        delta = 0;
        change = step;
        if (difference >= step) {
            delta = 4;
            difference -= step;
        }
        step >>= 1;
        if (difference >= step) {
            delta |= 2;
            difference -= step;
        }
        step >>= 1;
        if (difference >= step)
            delta |= 1;
        change = ((delta * 2 + 1) * change) >> 3;
        if (sign)
            predicted -= change;
        else
            predicted += change;
        if (predicted > 32767)
            predicted = 32767;
        else if (predicted < -32768)
            predicted = -32768;
        delta |= sign;
        index += ima_index_table[delta];
        if (index < 0)
            index = 0;
        else if (index > 88)
            index = 88;
        step = ima_step_size_table[index];
        if (left) {
            left_predicted = predicted;
            left_index = index;
            left_step = step;
            output_buffer = (delta & 0x0f) << 4;
            left = 0;
        } else {
            right_predicted = predicted;
            right_index = index;
            right_step = step;
            *output++ = (signed char)((delta & 0x0f) | output_buffer);
            left = 1;
        }
    }
    if (!left)
        *output = (signed char)output_buffer;
    states[0].previous_value = (short)left_predicted;
    states[0].step_index = (signed char)left_index;
    states[1].previous_value = (short)right_predicted;
    states[1].step_index = (signed char)right_index;
}

/* Packs frames of one or two channels into 4-bit codes. The name is invented. */
void ima_adpcm_encode(const short *samples, signed char *codes, int frames, int stereo,
                      ImaAdpcmState *states)
{
    if (stereo == 1)
        ima_adpcm_encode_stereo(samples, codes, frames * 2, states);
    else
        ima_adpcm_encode_mono(samples, codes, frames, states);
}

/* Unpacks 4-bit codes of one channel into 16-bit samples, the first code in the high half of a byte.
   The name is invented. */
void ima_adpcm_decode_mono(const signed char *codes, short *samples, int count, ImaAdpcmState *state)
{
    const signed char *input;
    short *output;
    int sign;
    int delta;
    int step;
    int predicted;
    int change;
    int index;
    int input_buffer = 0;
    int low_half;

    if (count == 0)
        return;
    output = samples;
    input = codes;
    predicted = state->previous_value;
    index = state->step_index;
    step = ima_step_size_table[index];
    low_half = 0;
    for (; count > 0; count--) {
        if (low_half) {
            delta = input_buffer & 0x0f;
        } else {
            input_buffer = *input++;
            delta = (input_buffer >> 4) & 0x0f;
        }
        low_half = !low_half;
        index += ima_index_table[delta];
        if (index < 0)
            index = 0;
        else if (index > 88)
            index = 88;
        sign = delta & 8;
        delta = delta & 7;
        change = ((delta * 2 + 1) * step) >> 3;
        if (sign)
            predicted -= change;
        else
            predicted += change;
        if (predicted > 32767)
            predicted = 32767;
        else if (predicted < -32768)
            predicted = -32768;
        step = ima_step_size_table[index];
        *output++ = (short)predicted;
    }
    state->previous_value = (short)predicted;
    state->step_index = (signed char)index;
}

/* Unpacks 4-bit codes of two channels into 16-bit samples, the left code in the high half of a byte.
   The name is invented. */
void ima_adpcm_decode_stereo(const signed char *codes, short *samples, int count, ImaAdpcmState *states)
{
    const signed char *input;
    short *output;
    int sign;
    int delta;
    int step;
    int predicted;
    int change;
    int index;
    int input_buffer = 0;
    int left;
    int left_predicted;
    int left_index;
    int left_step;
    int right_predicted;
    int right_index;
    int right_step;

    if (count == 0)
        return;
    output = samples;
    input = codes;
    left_predicted = states[0].previous_value;
    left_index = states[0].step_index;
    left_step = ima_step_size_table[left_index];
    right_predicted = states[1].previous_value;
    right_index = states[1].step_index;
    right_step = ima_step_size_table[right_index];
    left = 1;
    for (; count > 0; count--) {
        if (left) {
            predicted = left_predicted;
            index = left_index;
            step = left_step;
            input_buffer = *input++;
            delta = (input_buffer >> 4) & 0x0f;
        } else {
            predicted = right_predicted;
            index = right_index;
            step = right_step;
            delta = input_buffer & 0x0f;
        }
        index += ima_index_table[delta];
        if (index < 0)
            index = 0;
        else if (index > 88)
            index = 88;
        sign = delta & 8;
        delta = delta & 7;
        change = ((delta * 2 + 1) * step) >> 3;
        if (sign)
            predicted -= change;
        else
            predicted += change;
        if (predicted > 32767)
            predicted = 32767;
        else if (predicted < -32768)
            predicted = -32768;
        step = ima_step_size_table[index];
        *output++ = (short)predicted;
        if (left) {
            left_predicted = predicted;
            left_index = index;
            left_step = step;
            left = 0;
        } else {
            right_predicted = predicted;
            right_index = index;
            right_step = step;
            left = 1;
        }
    }
    states[0].previous_value = (short)left_predicted;
    states[0].step_index = (signed char)left_index;
    states[1].previous_value = (short)right_predicted;
    states[1].step_index = (signed char)right_index;
}

/* Unpacks frames of one or two channels from 4-bit codes. The name is invented. */
void ima_adpcm_decode(const signed char *codes, short *samples, int frames, int stereo,
                      ImaAdpcmState *states)
{
    if (stereo == 1)
        ima_adpcm_decode_stereo(codes, samples, frames * 2, states);
    else
        ima_adpcm_decode_mono(codes, samples, frames, states);
}
