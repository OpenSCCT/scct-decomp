/* versus_speex_callbacks.c -- in-band requests of the Speex codec library */
#include "versus_speex_bits.h"

#define SPEEX_SET_ENH 0
#define SPEEX_SET_MODE 6
#define SPEEX_SET_LOW_MODE 8
#define SPEEX_SET_HIGH_MODE 10
#define SPEEX_SET_VBR 12
#define SPEEX_SET_VBR_QUALITY 14

typedef int (*speex_callback_func)(SpeexBits *bits, void *state, void *data);

/* Handler of one in-band request. */
typedef struct SpeexCallback {
    int callback_id;
    speex_callback_func func;
    void *data;
    void *unk_c;
    int unk_10;
} SpeexCallback;

int speex_encoder_ctl(void *state, int request, void *ptr);
int speex_decoder_ctl(void *state, int request, void *ptr);
void _speex_putc(int ch, void *file);

/* speex_inband_handler: runs the handler of a request, or skips the request. */
int speex_inband_handler(SpeexBits *bits, SpeexCallback *callback_list, void *state) {
    int id;
    SpeexCallback *callback;

    id = speex_bits_unpack_unsigned(bits, 4);
    callback = callback_list + id;

    if (callback->func) {
        return callback->func(bits, state, callback->data);
    } else {
        int adv;

        if (id < 2) {
            adv = 1;
        } else if (id < 8) {
            adv = 4;
        } else if (id < 10) {
            adv = 8;
        } else if (id < 12) {
            adv = 16;
        } else if (id < 14) {
            adv = 32;
        } else {
            adv = 64;
        }
        speex_bits_advance(bits, adv);
    }
    return 0;
}

/* speex_std_mode_request_handler: sets the encoder's mode. */
int speex_std_mode_request_handler(SpeexBits *bits, void *state, void *data) {
    int m;

    m = speex_bits_unpack_unsigned(bits, 4);
    speex_encoder_ctl(data, SPEEX_SET_MODE, &m);
    return 0;
}

/* speex_std_low_mode_request_handler: sets the encoder's low band mode. */
int speex_std_low_mode_request_handler(SpeexBits *bits, void *state, void *data) {
    int m;

    m = speex_bits_unpack_unsigned(bits, 4);
    speex_encoder_ctl(data, SPEEX_SET_LOW_MODE, &m);
    return 0;
}

/* speex_std_high_mode_request_handler: sets the encoder's high band mode. */
int speex_std_high_mode_request_handler(SpeexBits *bits, void *state, void *data) {
    int m;

    m = speex_bits_unpack_unsigned(bits, 4);
    speex_encoder_ctl(data, SPEEX_SET_HIGH_MODE, &m);
    return 0;
}

/* speex_std_vbr_request_handler: turns the variable bit rate on or off. */
int speex_std_vbr_request_handler(SpeexBits *bits, void *state, void *data) {
    int vbr;

    vbr = speex_bits_unpack_unsigned(bits, 1);
    speex_encoder_ctl(data, SPEEX_SET_VBR, &vbr);
    return 0;
}

/* speex_std_enh_request_handler: turns the decoder's enhancement on or off. */
int speex_std_enh_request_handler(SpeexBits *bits, void *state, void *data) {
    int enh;

    enh = speex_bits_unpack_unsigned(bits, 1);
    speex_decoder_ctl(data, SPEEX_SET_ENH, &enh);
    return 0;
}

/* speex_std_vbr_quality_request_handler: sets the variable bit rate's quality. */
int speex_std_vbr_quality_request_handler(SpeexBits *bits, void *state, void *data) {
    int qual;

    qual = speex_bits_unpack_unsigned(bits, 4);
    speex_encoder_ctl(data, SPEEX_SET_VBR_QUALITY, &qual);
    return 0;
}

/* speex_std_char_handler: writes a received character to a file. */
int speex_std_char_handler(SpeexBits *bits, void *state, void *data) {
    unsigned char ch;

    ch = speex_bits_unpack_unsigned(bits, 8);
    _speex_putc(ch, data);
    return 0;
}

/* speex_default_user_handler: skips a user request. */
int speex_default_user_handler(SpeexBits *bits, void *state, void *data) {
    int req_size = speex_bits_unpack_unsigned(bits, 4);

    speex_bits_advance(bits, 5 + 8 * req_size);
    return 0;
}
