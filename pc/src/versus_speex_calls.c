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

/* speex_encoder_destroy: frees an encoder. A state starts with a pointer to its mode. */
void speex_encoder_destroy(void *state)
{
    (*((SpeexMode **)state))->enc_destroy(state);
}

/* speex_decoder_destroy: frees a decoder. */
void speex_decoder_destroy(void *state)
{
    (*((SpeexMode **)state))->dec_destroy(state);
}

/* speex_encode_native: codes one frame in the codec's own sample format. */
int speex_encode_native(void *state, spx_word16_t *in, SpeexBits *bits)
{
    return (*((SpeexMode **)state))->enc(state, in, bits);
}

/* speex_decode_native: decodes one frame into the codec's own sample format. */
int speex_decode_native(void *state, SpeexBits *bits, spx_word16_t *out)
{
    return (*((SpeexMode **)state))->dec(state, bits, out);
}

/* speex_encode: codes one frame. */
int speex_encode(void *state, float *in, SpeexBits *bits)
{
    return (*((SpeexMode **)state))->enc(state, in, bits);
}

/* speex_decode: decodes one frame. */
int speex_decode(void *state, SpeexBits *bits, float *out)
{
    return (*((SpeexMode **)state))->dec(state, bits, out);
}

/* speex_encoder_ctl: reads or changes a setting of an encoder. */
int speex_encoder_ctl(void *state, int request, void *ptr)
{
    return (*((SpeexMode **)state))->enc_ctl(state, request, ptr);
}

/* speex_decoder_ctl: reads or changes a setting of a decoder. */
int speex_decoder_ctl(void *state, int request, void *ptr)
{
    return (*((SpeexMode **)state))->dec_ctl(state, request, ptr);
}

/* speex_mode_query: asks a mode for one of its values. */
int speex_mode_query(const SpeexMode *mode, int request, void *ptr)
{
    return mode->query(mode->mode, request, ptr);
}
