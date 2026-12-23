/* versus_speex_modes.h -- the description of a codec mode of the Speex library, with its entry points */
#ifndef VERSUS_SPEEX_MODES_H
#define VERSUS_SPEEX_MODES_H

#include "versus_speex_bits.h"

struct SpeexMode;

typedef int (*mode_query_func)(const void *mode, int request, void *ptr);
typedef void *(*encoder_init_func)(const struct SpeexMode *mode);
typedef void (*encoder_destroy_func)(void *st);
typedef int (*encode_func)(void *state, void *in, SpeexBits *bits);
typedef int (*encoder_ctl_func)(void *state, int request, void *ptr);
typedef void *(*decoder_init_func)(const struct SpeexMode *mode);
typedef void (*decoder_destroy_func)(void *st);
typedef int (*decode_func)(void *state, SpeexBits *bits, void *out);
typedef int (*decoder_ctl_func)(void *state, int request, void *ptr);

/* SpeexMode: a codec mode, its parameters and its entry points. */
typedef struct SpeexMode {
    const void *mode;
    mode_query_func query;
    char *modeName;
    int modeID;
    int bitstream_version;
    encoder_init_func enc_init;
    encoder_destroy_func enc_destroy;
    encode_func enc;
    decoder_init_func dec_init;
    decoder_destroy_func dec_destroy;
    decode_func dec;
    encoder_ctl_func enc_ctl;
    decoder_ctl_func dec_ctl;
} SpeexMode;

extern const SpeexMode speex_wb_mode;

#endif
