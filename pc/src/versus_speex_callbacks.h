/* versus_speex_callbacks.h -- handlers of the in-band requests of the Speex library */
#ifndef VERSUS_SPEEX_CALLBACKS_H
#define VERSUS_SPEEX_CALLBACKS_H

#include "versus_speex_bits.h"

/* A handler for in-band requests. */
typedef int (*speex_callback_func)(SpeexBits *bits, void *state, void *data);

typedef struct SpeexCallback {
    int callback_id;
    speex_callback_func func;
    void *data;
    void *unk_c;
    int unk_10;
} SpeexCallback;

#endif
