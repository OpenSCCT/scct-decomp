/* versus_speex_sb_decode_lost.c -- how the sub-band decoder of Speex 1.1.6 (sb_celp.c) covers a lost
   frame, and how it joins its two bands */
#include "versus_speex_arch.h"
#include "versus_speex_sb_celp.h"
#include "versus_speex_stack.h"

#define SUBMODE(x) st->submodes[st->submodeID]->x

/* mix_and_saturate: joins the two bands and keeps the sum inside 16 bits. */
static void mix_and_saturate(spx_word32_t *x0, spx_word32_t *x1, spx_word16_t *out, int len)
{
    int i;

    for (i = 0; i < len; i++) {
        spx_word32_t tmp;

        tmp = 2 * (x0[i] - x1[i]);
        if (tmp > 32767) {
            out[i] = 32767;
        } else if (tmp < -32767) {
            out[i] = -32767;
        } else {
            out[i] = tmp;
        }
    }
}

/* sb_decode_lost: fills in the upper band of a frame that was lost or not sent. */
static void sb_decode_lost(SBDecState *st, spx_word16_t *out, int dtx, char *stack)
{
    int i;
    spx_coef_t *awk1;
    spx_coef_t *awk2;
    spx_coef_t *awk3;
    int saved_modeid = 0;

    if (dtx) {
        saved_modeid = st->submodeID;
        st->submodeID = 1;
    } else {
        bw_lpc(GAMMA_SCALING * 0.99, st->interp_qlpc, st->interp_qlpc, st->lpcSize);
    }

    st->first = 1;

    awk1 = PUSH(stack, st->lpcSize + 1, spx_coef_t);
    awk2 = PUSH(stack, st->lpcSize + 1, spx_coef_t);
    awk3 = PUSH(stack, st->lpcSize + 1, spx_coef_t);

    if (st->lpc_enh_enabled) {
        spx_word16_t k1;
        spx_word16_t k2;
        spx_word16_t k3;

        if (st->submodes[st->submodeID] != 0) {
            k1 = SUBMODE(lpc_enh_k1);
            k2 = SUBMODE(lpc_enh_k2);
            k3 = SUBMODE(lpc_enh_k3);
        } else {
            k1 = k2 = .7 * GAMMA_SCALING;
            k3 = 0;
        }
        bw_lpc(k1, st->interp_qlpc, awk1, st->lpcSize);
        bw_lpc(k2, st->interp_qlpc, awk2, st->lpcSize);
        bw_lpc(k3, st->interp_qlpc, awk3, st->lpcSize);
    }

    if (!dtx) {
        for (i = 0; i < st->frame_size; i++) {
            st->exc[i] *= .9;
        }
    }

    for (i = 0; i < st->frame_size; i++) {
        st->high[i] = st->exc[i];
    }

    if (st->lpc_enh_enabled) {
        filter_mem2(st->high, awk2, awk1, st->high, st->frame_size, st->lpcSize,
                    st->mem_sp + st->lpcSize);
        filter_mem2(st->high, awk3, st->interp_qlpc, st->high, st->frame_size, st->lpcSize,
                    st->mem_sp);
    } else {
        for (i = 0; i < st->lpcSize; i++) {
            st->mem_sp[st->lpcSize + i] = 0;
        }
        iir_mem2(st->high, st->interp_qlpc, st->high, st->frame_size, st->lpcSize, st->mem_sp);
    }

    fir_mem_up(st->x0d, h0, st->y0, st->full_frame_size, QMF_ORDER, st->g0_mem, stack);
    fir_mem_up(st->high, h1, st->y1, st->full_frame_size, QMF_ORDER, st->g1_mem, stack);

    mix_and_saturate(st->y0, st->y1, out, st->full_frame_size);

    if (dtx) {
        st->submodeID = saved_modeid;
    }
}

/* sb_decode: decodes one wideband frame. */
/* FAKEMATCH: the original is the whole sb_decode, 0x279450; only its uses of the two functions above
   are here, because they are static and need a caller. */
int sb_decode(void *state, SpeexBits *bits, void *vout)
{
    SBDecState *st = (SBDecState *)state;
    spx_word16_t *out = (spx_word16_t *)vout;
    int dtx;

    speex_decoder_ctl(st->st_low, SPEEX_GET_DTX_STATUS, &dtx);
    if (!bits) {
        sb_decode_lost(st, out, dtx, st->stack);
        return 0;
    }
    if (dtx) {
        sb_decode_lost(st, out, 1, st->stack);
        return 0;
    }
    mix_and_saturate(st->y0, st->y1, out, st->full_frame_size);
    return 0;
}
