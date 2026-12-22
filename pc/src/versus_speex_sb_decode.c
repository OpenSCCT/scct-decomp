/* versus_speex_sb_decode.c -- sb_decode of Speex 1.1.6 (sb_celp.c): decodes a wideband frame,
   with the two static functions it calls */
#include <math.h>
#include "versus_speex_arch.h"
#include "versus_speex_sb_celp.h"
#include "versus_speex_stack.h"

#define VERY_SMALL 1e-30f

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

/* sb_decode: decodes one frame, the lower band with the narrowband decoder and the upper band
   here. Without a bit stream the frame counts as lost. */
int sb_decode(void *state, SpeexBits *bits, spx_word16_t *out)
{
    int i;
    int sub;
    SBDecState *st;
    int wideband;
    int ret;
    char *stack;
    spx_word32_t *low_pi_gain;
    spx_sig_t *low_exc;
    spx_sig_t *low_innov;
    spx_coef_t *awk1;
    spx_coef_t *awk2;
    spx_coef_t *awk3;
    int dtx;
    const SpeexSBMode *mode;

    st = (SBDecState *)state;
    stack = st->stack;
    mode = (const SpeexSBMode *)st->mode->mode;

    {
        spx_word16_t *low;

        low = PUSH(stack, st->frame_size, spx_word16_t);

        ret = speex_decode_native(st->st_low, bits, low);

        for (i = 0; i < st->frame_size; i++) {
            st->x0d[i] = low[i];
        }
    }

    speex_decoder_ctl(st->st_low, SPEEX_GET_DTX_STATUS, &dtx);

    if (ret != 0) {
        return ret;
    }

    if (!bits) {
        sb_decode_lost(st, out, dtx, stack);
        return 0;
    }

    if (st->encode_submode) {
        if (speex_bits_remaining(bits) > 0 && speex_bits_peek(bits)) {
            wideband = speex_bits_unpack_unsigned(bits, 1);
            st->submodeID = speex_bits_unpack_unsigned(bits, SB_SUBMODE_BITS);
        } else {
            st->submodeID = 0;
        }
        if (st->submodeID != 0 && st->submodes[st->submodeID] == 0) {
            speex_warning("Invalid mode encountered: corrupted stream?");
            return -2;
        }
    }

    if (st->submodes[st->submodeID] == 0) {
        if (dtx) {
            sb_decode_lost(st, out, 1, stack);
            return 0;
        }

        for (i = 0; i < st->frame_size; i++) {
            st->exc[i] = VERY_SMALL;
        }

        st->first = 1;

        iir_mem2(st->exc, st->interp_qlpc, st->high, st->frame_size, st->lpcSize, st->mem_sp);

        fir_mem_up(st->x0d, h0, st->y0, st->full_frame_size, QMF_ORDER, st->g0_mem, stack);
        fir_mem_up(st->high, h1, st->y1, st->full_frame_size, QMF_ORDER, st->g1_mem, stack);

        mix_and_saturate(st->y0, st->y1, out, st->full_frame_size);

        return 0;
    }

    for (i = 0; i < st->frame_size; i++) {
        st->exc[i] = 0;
    }

    low_pi_gain = PUSH(stack, st->nbSubframes, spx_word32_t);
    low_exc = PUSH(stack, st->frame_size, spx_sig_t);
    low_innov = PUSH(stack, st->frame_size, spx_sig_t);
    speex_decoder_ctl(st->st_low, SPEEX_GET_PI_GAIN, low_pi_gain);
    speex_decoder_ctl(st->st_low, SPEEX_GET_EXC, low_exc);
    speex_decoder_ctl(st->st_low, SPEEX_GET_INNOV, low_innov);

    SUBMODE(lsp_unquant)(st->qlsp, st->lpcSize, bits);

    if (st->first) {
        for (i = 0; i < st->lpcSize; i++) {
            st->old_qlsp[i] = st->qlsp[i];
        }
    }

    awk1 = PUSH(stack, st->lpcSize + 1, spx_coef_t);
    awk2 = PUSH(stack, st->lpcSize + 1, spx_coef_t);
    awk3 = PUSH(stack, st->lpcSize + 1, spx_coef_t);

    for (sub = 0; sub < st->nbSubframes; sub++) {
        spx_sig_t *exc;
        spx_sig_t *sp;
        spx_word16_t filter_ratio;
        spx_word16_t el = 0;
        int offset;
        spx_word32_t rl = 0;
        spx_word32_t rh = 0;

        offset = st->subframeSize * sub;
        sp = st->high + offset;
        exc = st->exc + offset;

        lsp_interpolate(st->old_qlsp, st->qlsp, st->interp_qlsp, st->lpcSize, sub,
                        st->nbSubframes);

        lsp_enforce_margin(st->interp_qlsp, st->lpcSize, LSP_MARGIN);

        lsp_to_lpc(st->interp_qlsp, st->interp_qlpc, st->lpcSize, stack);

        if (st->lpc_enh_enabled) {
            spx_word16_t k1;
            spx_word16_t k2;
            spx_word16_t k3;

            k1 = SUBMODE(lpc_enh_k1);
            k2 = SUBMODE(lpc_enh_k2);
            k3 = SUBMODE(lpc_enh_k3);
            bw_lpc(k1, st->interp_qlpc, awk1, st->lpcSize);
            bw_lpc(k2, st->interp_qlpc, awk2, st->lpcSize);
            bw_lpc(k3, st->interp_qlpc, awk3, st->lpcSize);
        }

        rh = LPC_SCALING;
        st->pi_gain[sub] = LPC_SCALING;
        for (i = 1; i <= st->lpcSize; i += 2) {
            rh += st->interp_qlpc[i + 1] - st->interp_qlpc[i];
            st->pi_gain[sub] += st->interp_qlpc[i] + st->interp_qlpc[i + 1];
        }

        rl = low_pi_gain[sub];
        filter_ratio = (rl + .01) / (rh + .01);

        for (i = 0; i < st->subframeSize; i++) {
            exc[i] = 0;
        }
        if (!SUBMODE(innovation_unquant)) {
            float g;
            int quant;

            quant = speex_bits_unpack_unsigned(bits, 5);
            g = exp(((float)quant - 10) / 8.0);
            g /= filter_ratio;

            for (i = 0; i < st->subframeSize; i++) {
                exc[i] = mode->folding_gain * g * low_innov[offset + i];
            }
        } else {
            spx_word16_t gc;
            spx_word32_t scale;
            int qgc = speex_bits_unpack_unsigned(bits, 4);

            el = compute_rms(low_exc + offset, st->subframeSize);

            gc = exp((1 / 3.7) * qgc - 0.15556);
            if (st->subframeSize == 80) {
                gc *= 1.4142;
            }
            scale = (gc / filter_ratio) * (1 + el);

            SUBMODE(innovation_unquant)(exc, SUBMODE(innovation_params), st->subframeSize, bits,
                                        stack);

            signal_mul(exc, exc, scale, st->subframeSize);

            if (SUBMODE(double_codebook)) {
                char *tmp_stack = stack;
                spx_sig_t *innov2;

                innov2 = PUSH(tmp_stack, st->subframeSize, spx_sig_t);
                for (i = 0; i < st->subframeSize; i++) {
                    innov2[i] = 0;
                }
                SUBMODE(innovation_unquant)(innov2, SUBMODE(innovation_params), st->subframeSize,
                                            bits, tmp_stack);
                for (i = 0; i < st->subframeSize; i++) {
                    innov2[i] *= scale * (1 / 2.5);
                }
                for (i = 0; i < st->subframeSize; i++) {
                    exc[i] += innov2[i];
                }
            }
        }

        for (i = 0; i < st->subframeSize; i++) {
            sp[i] = exc[i];
        }
        if (st->lpc_enh_enabled) {
            filter_mem2(sp, awk2, awk1, sp, st->subframeSize, st->lpcSize,
                        st->mem_sp + st->lpcSize);
            filter_mem2(sp, awk3, st->interp_qlpc, sp, st->subframeSize, st->lpcSize, st->mem_sp);
        } else {
            for (i = 0; i < st->lpcSize; i++) {
                st->mem_sp[st->lpcSize + i] = 0;
            }
            iir_mem2(sp, st->interp_qlpc, sp, st->subframeSize, st->lpcSize, st->mem_sp);
        }
    }

    fir_mem_up(st->x0d, h0, st->y0, st->full_frame_size, QMF_ORDER, st->g0_mem, stack);
    fir_mem_up(st->high, h1, st->y1, st->full_frame_size, QMF_ORDER, st->g1_mem, stack);

    mix_and_saturate(st->y0, st->y1, out, st->full_frame_size);

    for (i = 0; i < st->lpcSize; i++) {
        st->old_qlsp[i] = st->qlsp[i];
    }

    st->first = 0;
    return 0;
}
