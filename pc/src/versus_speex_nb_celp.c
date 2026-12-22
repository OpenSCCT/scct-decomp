/* versus_speex_nb_celp.c -- set-up and control of the narrowband codec (Speex 1.1.6)

   Speex is an open source library: Copyright (C) 2002-2004 Jean-Marc Valin, BSD licence. The names
   are the library's own. */
#include <math.h>
#include "versus_speex_nb_celp.h"

#define M_PI 3.14159265358979323846

#define sqr(x) ((x) * (x))

/* nb_encoder_init: allocate the encoder and lay its buffers out behind it. */
void *nb_encoder_init(const SpeexMode *m) {
    EncState *st;
    const SpeexNBMode *mode;
    int i;

    mode = (const SpeexNBMode *)m->mode;
    st = (EncState *)speex_alloc(sizeof(EncState) + 8000 * sizeof(spx_sig_t));
    if (!st) {
        return 0;
    }

    st->stack = ((char *)st) + sizeof(EncState);

    st->mode = m;

    st->frameSize = mode->frameSize;
    st->windowSize = st->frameSize * 3 / 2;
    st->nbSubframes = mode->frameSize / mode->subframeSize;
    st->subframeSize = mode->subframeSize;
    st->lpcSize = mode->lpcSize;
    st->bufSize = mode->bufSize;
    st->gamma1 = mode->gamma1;
    st->gamma2 = mode->gamma2;
    st->min_pitch = mode->pitchStart;
    st->max_pitch = mode->pitchEnd;
    st->lag_factor = mode->lag_factor;
    st->lpc_floor = mode->lpc_floor;

    st->submodes = mode->submodes;
    st->submodeID = st->submodeSelect = mode->defaultSubmode;
    st->bounded_pitch = 1;

    st->encode_submode = 1;

    st->inBuf = PUSH(st->stack, st->bufSize, spx_sig_t);
    st->frame = st->inBuf + st->bufSize - st->windowSize;
    st->excBuf = PUSH(st->stack, st->bufSize, spx_sig_t);
    st->exc = st->excBuf + st->bufSize - st->windowSize;
    st->swBuf = PUSH(st->stack, st->bufSize, spx_sig_t);
    st->sw = st->swBuf + st->bufSize - st->windowSize;
    st->exc2Buf = PUSH(st->stack, st->bufSize, spx_sig_t);
    st->exc2 = st->exc2Buf + st->bufSize - st->windowSize;

    st->innov = PUSH(st->stack, st->frameSize, spx_sig_t);

    /* An asymmetric Hamming-like window. */
    {
        int part1, part2;

        part1 = st->frameSize - (st->subframeSize >> 1);
        part2 = (st->frameSize >> 1) + (st->subframeSize >> 1);
        st->window = PUSH(st->stack, st->windowSize, spx_word16_t);
        for (i = 0; i < part1; i++) {
            st->window[i] = (.54 - .46 * cos(M_PI * i / part1));
        }
        for (i = 0; i < part2; i++) {
            st->window[part1 + i] = (.54 + .46 * cos(M_PI * i / part2));
        }
    }

    st->lagWindow = PUSH(st->stack, st->lpcSize + 1, spx_word16_t);
    for (i = 0; i < st->lpcSize + 1; i++) {
        st->lagWindow[i] = 16384 * exp(-.5 * sqr(2 * M_PI * st->lag_factor * i));
    }

    st->autocorr = PUSH(st->stack, st->lpcSize + 1, spx_word16_t);

    st->buf2 = PUSH(st->stack, st->windowSize, spx_sig_t);

    st->lpc = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->interp_lpc = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->interp_qlpc = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->bw_lpc1 = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->bw_lpc2 = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);

    st->lsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->old_lsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->old_qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->interp_lsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->interp_qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);

    st->first = 1;
    for (i = 0; i < st->lpcSize; i++) {
        st->lsp[i] = (M_PI * ((float)(i + 1))) / (st->lpcSize + 1);
    }

    st->mem_sp = PUSH(st->stack, st->lpcSize, spx_mem_t);
    st->mem_sw = PUSH(st->stack, st->lpcSize, spx_mem_t);
    st->mem_sw_whole = PUSH(st->stack, st->lpcSize, spx_mem_t);
    st->mem_exc = PUSH(st->stack, st->lpcSize, spx_mem_t);

    st->pi_gain = PUSH(st->stack, st->nbSubframes, spx_word32_t);

    st->pitch = PUSH(st->stack, st->nbSubframes, int);

    st->vbr = PUSHS(st->stack, VBRState);
    vbr_init(st->vbr);
    st->vbr_quality = 8;
    st->vbr_enabled = 0;
    st->vad_enabled = 0;
    st->dtx_enabled = 0;
    st->abr_enabled = 0;
    st->abr_drift = 0;

    st->complexity = 2;
    st->sampling_rate = 8000;
    st->dtx_count = 0;

    return st;
}

/* nb_encoder_destroy: release the encoder. */
void nb_encoder_destroy(void *state) {
    EncState *st = (EncState *)state;

    vbr_destroy(st->vbr);
    speex_free(st);
}

/* nb_decoder_init: allocate the decoder and lay its buffers out behind it. */
void *nb_decoder_init(const SpeexMode *m) {
    DecState *st;
    const SpeexNBMode *mode;
    int i;

    mode = (const SpeexNBMode *)m->mode;
    st = (DecState *)speex_alloc(sizeof(DecState) + 4000 * sizeof(spx_sig_t));
    st->mode = m;

    st->stack = ((char *)st) + sizeof(DecState);

    st->encode_submode = 1;

    st->first = 1;
    st->frameSize = mode->frameSize;
    st->windowSize = st->frameSize * 3 / 2;
    st->nbSubframes = mode->frameSize / mode->subframeSize;
    st->subframeSize = mode->subframeSize;
    st->lpcSize = mode->lpcSize;
    st->bufSize = mode->bufSize;
    st->min_pitch = mode->pitchStart;
    st->max_pitch = mode->pitchEnd;

    st->submodes = mode->submodes;
    st->submodeID = mode->defaultSubmode;

    st->lpc_enh_enabled = 0;

    st->inBuf = PUSH(st->stack, st->bufSize, spx_sig_t);
    st->frame = st->inBuf + st->bufSize - st->windowSize;
    st->excBuf = PUSH(st->stack, st->bufSize, spx_sig_t);
    st->exc = st->excBuf + st->bufSize - st->windowSize;
    for (i = 0; i < st->bufSize; i++) {
        st->inBuf[i] = 0;
    }
    for (i = 0; i < st->bufSize; i++) {
        st->excBuf[i] = 0;
    }
    st->innov = PUSH(st->stack, st->frameSize, spx_sig_t);

    st->interp_qlpc = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->old_qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->interp_qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->mem_sp = PUSH(st->stack, 5 * st->lpcSize, spx_mem_t);
    st->comb_mem = PUSHS(st->stack, CombFilterMem);
    comb_filter_mem_init(st->comb_mem);

    st->pi_gain = PUSH(st->stack, st->nbSubframes, spx_word32_t);
    st->last_pitch = 40;
    st->count_lost = 0;
    st->pitch_gain_buf[0] = st->pitch_gain_buf[1] = st->pitch_gain_buf[2] = 0;
    st->pitch_gain_buf_idx = 0;

    st->sampling_rate = 8000;
    st->last_ol_gain = 0;

    st->user_callback.func = &speex_default_user_handler;
    st->user_callback.data = 0;
    for (i = 0; i < 16; i++) {
        st->speex_callbacks[i].func = 0;
    }

    st->voc_m1 = st->voc_m2 = st->voc_mean = 0;
    st->voc_offset = 0;
    st->dtx_enabled = 0;

    return st;
}

/* nb_decoder_destroy: release the decoder. */
void nb_decoder_destroy(void *state) {
    speex_free(state);
}

/* nb_encoder_ctl: read or change a setting of the encoder. */
int nb_encoder_ctl(void *state, int request, void *ptr) {
    EncState *st;

    st = (EncState *)state;
    switch (request) {
    case SPEEX_GET_FRAME_SIZE:
        (*(int *)ptr) = st->frameSize;
        break;
    case SPEEX_SET_LOW_MODE:
    case SPEEX_SET_MODE:
        st->submodeSelect = st->submodeID = (*(int *)ptr);
        break;
    case SPEEX_GET_LOW_MODE:
    case SPEEX_GET_MODE:
        (*(int *)ptr) = st->submodeID;
        break;
    case SPEEX_SET_VBR:
        st->vbr_enabled = (*(int *)ptr);
        break;
    case SPEEX_GET_VBR:
        (*(int *)ptr) = st->vbr_enabled;
        break;
    case SPEEX_SET_VAD:
        st->vad_enabled = (*(int *)ptr);
        break;
    case SPEEX_GET_VAD:
        (*(int *)ptr) = st->vad_enabled;
        break;
    case SPEEX_SET_DTX:
        st->dtx_enabled = (*(int *)ptr);
        break;
    case SPEEX_GET_DTX:
        (*(int *)ptr) = st->dtx_enabled;
        break;
    case SPEEX_SET_ABR:
        st->abr_enabled = (*(int *)ptr);
        st->vbr_enabled = 1;
        {
            int i = 10, rate, target;
            float vbr_qual;

            target = (*(int *)ptr);
            while (i >= 0) {
                speex_encoder_ctl(st, SPEEX_SET_QUALITY, &i);
                speex_encoder_ctl(st, SPEEX_GET_BITRATE, &rate);
                if (rate <= target) {
                    break;
                }
                i--;
            }
            vbr_qual = i;
            if (vbr_qual < 0) {
                vbr_qual = 0;
            }
            speex_encoder_ctl(st, SPEEX_SET_VBR_QUALITY, &vbr_qual);
            st->abr_count = 0;
            st->abr_drift = 0;
            st->abr_drift2 = 0;
        }
        break;
    case SPEEX_GET_ABR:
        (*(int *)ptr) = st->abr_enabled;
        break;
    case SPEEX_SET_VBR_QUALITY:
        st->vbr_quality = (*(float *)ptr);
        break;
    case SPEEX_GET_VBR_QUALITY:
        (*(float *)ptr) = st->vbr_quality;
        break;
    case SPEEX_SET_QUALITY: {
        int quality = (*(int *)ptr);

        if (quality < 0) {
            quality = 0;
        }
        if (quality > 10) {
            quality = 10;
        }
        st->submodeSelect = st->submodeID =
            ((const SpeexNBMode *)(st->mode->mode))->quality_map[quality];
        break;
    }
    case SPEEX_SET_COMPLEXITY:
        st->complexity = (*(int *)ptr);
        if (st->complexity < 1) {
            st->complexity = 1;
        }
        break;
    case SPEEX_GET_COMPLEXITY:
        (*(int *)ptr) = st->complexity;
        break;
    case SPEEX_SET_BITRATE: {
        int i = 10, rate, target;

        target = (*(int *)ptr);
        while (i >= 0) {
            speex_encoder_ctl(st, SPEEX_SET_QUALITY, &i);
            speex_encoder_ctl(st, SPEEX_GET_BITRATE, &rate);
            if (rate <= target) {
                break;
            }
            i--;
        }
        break;
    }
    case SPEEX_GET_BITRATE:
        if (st->submodes[st->submodeID]) {
            (*(int *)ptr) = st->sampling_rate * st->submodes[st->submodeID]->bits_per_frame /
                            st->frameSize;
        } else {
            (*(int *)ptr) = st->sampling_rate * (NB_SUBMODE_BITS + 1) / st->frameSize;
        }
        break;
    case SPEEX_SET_SAMPLING_RATE:
        st->sampling_rate = (*(int *)ptr);
        break;
    case SPEEX_GET_SAMPLING_RATE:
        (*(int *)ptr) = st->sampling_rate;
        break;
    case SPEEX_RESET_STATE: {
        int i;

        st->bounded_pitch = 1;
        st->first = 1;
        for (i = 0; i < st->lpcSize; i++) {
            st->lsp[i] = (M_PI * ((float)(i + 1))) / (st->lpcSize + 1);
        }
        for (i = 0; i < st->lpcSize; i++) {
            st->mem_sw[i] = st->mem_sw_whole[i] = st->mem_sp[i] = st->mem_exc[i] = 0;
        }
        for (i = 0; i < st->bufSize; i++) {
            st->excBuf[i] = st->swBuf[i] = st->inBuf[i] = st->exc2Buf[i] = 0;
        }
        break;
    }
    case SPEEX_SET_SUBMODE_ENCODING:
        st->encode_submode = (*(int *)ptr);
        break;
    case SPEEX_GET_SUBMODE_ENCODING:
        (*(int *)ptr) = st->encode_submode;
        break;
    case SPEEX_GET_LOOKAHEAD:
        (*(int *)ptr) = (st->windowSize - st->frameSize);
        break;
    case SPEEX_GET_PI_GAIN: {
        int i;
        float *g = (float *)ptr;

        for (i = 0; i < st->nbSubframes; i++) {
            g[i] = st->pi_gain[i];
        }
        break;
    }
    case SPEEX_GET_EXC: {
        int i;
        float *e = (float *)ptr;

        for (i = 0; i < st->frameSize; i++) {
            e[i] = st->exc[i];
        }
        break;
    }
    case SPEEX_GET_INNOV: {
        int i;
        float *e = (float *)ptr;

        for (i = 0; i < st->frameSize; i++) {
            e[i] = st->innov[i];
        }
        break;
    }
    case SPEEX_GET_RELATIVE_QUALITY:
        (*(float *)ptr) = st->relative_quality;
        break;
    default:
        speex_warning_int("Unknown nb_ctl request: ", request);
        return -1;
    }
    return 0;
}

/* nb_decoder_ctl: read or change a setting of the decoder. */
int nb_decoder_ctl(void *state, int request, void *ptr) {
    DecState *st;

    st = (DecState *)state;
    switch (request) {
    case SPEEX_SET_LOW_MODE:
    case SPEEX_SET_MODE:
        st->submodeID = (*(int *)ptr);
        break;
    case SPEEX_GET_LOW_MODE:
    case SPEEX_GET_MODE:
        (*(int *)ptr) = st->submodeID;
        break;
    case SPEEX_SET_ENH:
        st->lpc_enh_enabled = *((int *)ptr);
        break;
    case SPEEX_GET_ENH:
        *((int *)ptr) = st->lpc_enh_enabled;
        break;
    case SPEEX_GET_FRAME_SIZE:
        (*(int *)ptr) = st->frameSize;
        break;
    case SPEEX_GET_BITRATE:
        if (st->submodes[st->submodeID]) {
            (*(int *)ptr) = st->sampling_rate * st->submodes[st->submodeID]->bits_per_frame /
                            st->frameSize;
        } else {
            (*(int *)ptr) = st->sampling_rate * (NB_SUBMODE_BITS + 1) / st->frameSize;
        }
        break;
    case SPEEX_SET_SAMPLING_RATE:
        st->sampling_rate = (*(int *)ptr);
        break;
    case SPEEX_GET_SAMPLING_RATE:
        (*(int *)ptr) = st->sampling_rate;
        break;
    case SPEEX_SET_HANDLER: {
        SpeexCallback *c = (SpeexCallback *)ptr;

        st->speex_callbacks[c->callback_id].func = c->func;
        st->speex_callbacks[c->callback_id].data = c->data;
        st->speex_callbacks[c->callback_id].callback_id = c->callback_id;
        break;
    }
    case SPEEX_SET_USER_HANDLER: {
        SpeexCallback *c = (SpeexCallback *)ptr;

        st->user_callback.func = c->func;
        st->user_callback.data = c->data;
        st->user_callback.callback_id = c->callback_id;
        break;
    }
    case SPEEX_RESET_STATE: {
        int i;

        for (i = 0; i < 2 * st->lpcSize; i++) {
            st->mem_sp[i] = 0;
        }
        for (i = 0; i < st->bufSize; i++) {
            st->excBuf[i] = st->inBuf[i] = 0;
        }
        break;
    }
    case SPEEX_SET_SUBMODE_ENCODING:
        st->encode_submode = (*(int *)ptr);
        break;
    case SPEEX_GET_SUBMODE_ENCODING:
        (*(int *)ptr) = st->encode_submode;
        break;
    case SPEEX_GET_PI_GAIN: {
        int i;
        float *g = (float *)ptr;

        for (i = 0; i < st->nbSubframes; i++) {
            g[i] = st->pi_gain[i];
        }
        break;
    }
    case SPEEX_GET_EXC: {
        int i;
        float *e = (float *)ptr;

        for (i = 0; i < st->frameSize; i++) {
            e[i] = st->exc[i];
        }
        break;
    }
    case SPEEX_GET_INNOV: {
        int i;
        float *e = (float *)ptr;

        for (i = 0; i < st->frameSize; i++) {
            e[i] = st->innov[i];
        }
        break;
    }
    case SPEEX_GET_DTX_STATUS:
        *((int *)ptr) = st->dtx_enabled;
        break;
    default:
        speex_warning_int("Unknown nb_ctl request: ", request);
        return -1;
    }
    return 0;
}
