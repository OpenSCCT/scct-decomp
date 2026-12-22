/* versus_speex_codec.c -- the public calls and the mode queries of the Speex 1.1.6 codec */
#include <math.h>
#include "versus_speex_sb_celp.h"

/* The longest frame a caller can code. */
#define MAX_IN_SAMPLES 640

#define SPEEX_MODE_FRAME_SIZE 0
#define SPEEX_SUBMODE_BITS_PER_FRAME 1

/* nb_mode_query: tells the frame size of the narrowband mode or the bits of one bit rate. */
int nb_mode_query(const void *mode, int request, void *ptr)
{
    const SpeexNBMode *m = (const SpeexNBMode *)mode;

    switch (request) {
    case SPEEX_MODE_FRAME_SIZE:
        *((int *)ptr) = m->frameSize;
        break;
    case SPEEX_SUBMODE_BITS_PER_FRAME:
        if (*((int *)ptr) == 0) {
            *((int *)ptr) = NB_SUBMODE_BITS + 1;
        } else if (m->submodes[*((int *)ptr)] == 0) {
            *((int *)ptr) = -1;
        } else {
            *((int *)ptr) = m->submodes[*((int *)ptr)]->bits_per_frame;
        }
        break;
    default:
        speex_warning_int("Unknown nb_mode_query request: ", request);
        return -1;
    }
    return 0;
}

/* wb_mode_query: the same for the modes built over the narrowband one. */
int wb_mode_query(const void *mode, int request, void *ptr)
{
    const SpeexSBMode *m = (const SpeexSBMode *)mode;

    switch (request) {
    case SPEEX_MODE_FRAME_SIZE:
        *((int *)ptr) = 2 * m->frameSize;
        break;
    case SPEEX_SUBMODE_BITS_PER_FRAME:
        if (*((int *)ptr) == 0) {
            *((int *)ptr) = SB_SUBMODE_BITS + 1;
        } else if (m->submodes[*((int *)ptr)] == 0) {
            *((int *)ptr) = -1;
        } else {
            *((int *)ptr) = m->submodes[*((int *)ptr)]->bits_per_frame;
        }
        break;
    default:
        speex_warning_int("Unknown wb_mode_query request: ", request);
        return -1;
    }
    return 0;
}

/* speex_encode_int: codes one frame of 16-bit samples. */
int speex_encode_int(void *state, short *in, SpeexBits *bits)
{
    int i;
    int N;
    float float_in[MAX_IN_SAMPLES];

    (*((SpeexMode **)state))->enc_ctl(state, SPEEX_GET_FRAME_SIZE, &N);
    for (i = 0; i < N; i++) {
        float_in[i] = in[i];
    }
    return (*((SpeexMode **)state))->enc(state, float_in, bits);
}

/* speex_decode_int: decodes one frame into 16-bit samples. */
int speex_decode_int(void *state, SpeexBits *bits, short *out)
{
    int i;
    int N;
    float float_out[MAX_IN_SAMPLES];
    int ret;

    (*((SpeexMode **)state))->dec_ctl(state, SPEEX_GET_FRAME_SIZE, &N);
    ret = (*((SpeexMode **)state))->dec(state, bits, float_out);
    for (i = 0; i < N; i++) {
        if (float_out[i] > 32767.f) {
            out[i] = 32767;
        } else if (float_out[i] < -32768.f) {
            out[i] = -32768;
        } else {
            out[i] = (short)floor(.5 + float_out[i]);
        }
    }
    return ret;
}
