/* versus_speex_calls.c -- the public calls of the Speex 1.1.6 codec that only enter the mode */
#include "versus_speex.h"

/* speex_encoder_init: starts an encoder of a mode. */
void *speex_encoder_init(const SpeexMode *mode)
{
    return mode->enc_init(mode);
}

/* speex_decoder_init: starts a decoder of a mode. */
void *speex_decoder_init(const SpeexMode *mode)
{
    return mode->dec_init(mode);
}

/* speex_encode: codes one frame. A state starts with a pointer to its mode. */
int speex_encode(void *state, float *in, SpeexBits *bits)
{
    return (*((SpeexMode **)state))->enc(state, in, bits);
}

/* speex_decode: decodes one frame. */
int speex_decode(void *state, SpeexBits *bits, float *out)
{
    return (*((SpeexMode **)state))->dec(state, bits, out);
}

/* speex_mode_query: asks a mode for one of its values. */
int speex_mode_query(const SpeexMode *mode, int request, void *ptr)
{
    return mode->query(mode->mode, request, ptr);
}
