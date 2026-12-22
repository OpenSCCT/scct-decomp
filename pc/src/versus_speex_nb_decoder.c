/* versus_speex_nb_decoder.c -- decoding of one narrowband frame (Speex 1.1.6)

   Speex is an open source library: Copyright (C) 2002-2004 Jean-Marc Valin, BSD licence. The names
   are the library's own. */
#include <math.h>
#include "versus_speex_nb_celp.h"
#include "versus_speex_pitch_gain.h"

#define LSP_MARGIN .002f
#define SB_SUBMODE_BITS 3
#define SPEEX_SUBMODE_BITS_PER_FRAME 1

#define SUBMODE(x) st->submodes[st->submodeID]->x

/* modes.c, misc.c, bits.c, speex_callbacks.c */
extern const SpeexMode speex_wb_mode;
int speex_mode_query(const SpeexMode *mode, int request, void *ptr);
void speex_move(void *dest, void *src, int n);
void speex_error(const char *str);
void speex_rand_vec(float std, spx_sig_t *data, int len);
float speex_rand(float std);
int speex_bits_remaining(SpeexBits *bits);
void speex_bits_advance(SpeexBits *bits, int n);
int speex_inband_handler(SpeexBits *bits, SpeexCallback *callback_list, void *state);

/* lsp.c, filters.c, ltp.c */
void lsp_to_lpc(spx_lsp_t *freq, spx_coef_t *ak, int lpcrdr, char *stack);
void lsp_enforce_margin(spx_lsp_t *lsp, int len, spx_word16_t margin);
void lsp_interpolate(spx_lsp_t *old_lsp, spx_lsp_t *new_lsp, spx_lsp_t *interp_lsp, int len,
                     int subframe, int nb_subframes);
void bw_lpc(spx_word16_t gamma, const spx_coef_t *lpc_in, spx_coef_t *lpc_out, int order);
void signal_mul(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len);
void comb_filter(spx_sig_t *exc, spx_sig_t *new_exc, spx_coef_t *ak, int p, int nsf, int pitch,
                 spx_word16_t *pitch_gain, spx_word16_t comb_gain, CombFilterMem *mem);

/* Tables, bound to the retail data. */
extern const float exc_gain_quant_scal3[8];
extern const float exc_gain_quant_scal1[2];

/* median3: the middle one of three values. */
#define median3(a, b, c) \
    ((a) < (b) ? ((b) < (c) ? (b) : ((a) < (c) ? (c) : (a))) \
               : ((c) < (b) ? (b) : ((c) < (a) ? (c) : (a))))

/* nb_decode_lost: make up a frame in place of one that was lost. */
static void nb_decode_lost(DecState *st, spx_word16_t *out, char *stack) {
    int i, sub;
    spx_coef_t *awk1, *awk2, *awk3;
    float pitch_gain, fact;
    spx_word16_t gain_med;

    fact = exp(-.04 * st->count_lost * st->count_lost);
    gain_med = median3(st->pitch_gain_buf[0], st->pitch_gain_buf[1], st->pitch_gain_buf[2]);
    if (gain_med < st->last_pitch_gain) {
        st->last_pitch_gain = gain_med;
    }

    pitch_gain = st->last_pitch_gain;
    if (pitch_gain > .95) {
        pitch_gain = .95;
    }

    pitch_gain = fact * pitch_gain;

    /* Shift all buffers by one frame. */
    speex_move(st->inBuf, st->inBuf + st->frameSize,
               (st->bufSize - st->frameSize) * sizeof(spx_sig_t));
    speex_move(st->excBuf, st->excBuf + st->frameSize,
               (st->bufSize - st->frameSize) * sizeof(spx_sig_t));

    awk1 = PUSH(stack, (st->lpcSize + 1), spx_coef_t);
    awk2 = PUSH(stack, (st->lpcSize + 1), spx_coef_t);
    awk3 = PUSH(stack, (st->lpcSize + 1), spx_coef_t);

    for (sub = 0; sub < st->nbSubframes; sub++) {
        int offset;
        spx_sig_t *sp, *exc;

        /* Offset relative to start of frame. */
        offset = st->subframeSize * sub;
        /* Original signal. */
        sp = st->frame + offset;
        /* Excitation. */
        exc = st->exc + offset;

        /* Calculate perceptually enhanced LPC filter. */
        if (st->lpc_enh_enabled) {
            spx_word16_t k1, k2, k3;

            if (st->submodes[st->submodeID] != 0) {
                k1 = SUBMODE(lpc_enh_k1);
                k2 = SUBMODE(lpc_enh_k2);
                k3 = SUBMODE(lpc_enh_k3);
            } else {
                k1 = k2 = .7f;
                k3 = 0;
            }
            bw_lpc(k1, st->interp_qlpc, awk1, st->lpcSize);
            bw_lpc(k2, st->interp_qlpc, awk2, st->lpcSize);
            bw_lpc(k3, st->interp_qlpc, awk3, st->lpcSize);
        }

        /* Make up a plausible excitation. */
        {
            float innov_gain = 0;

            for (i = 0; i < st->frameSize; i++) {
                float tmp = st->innov[i];

                innov_gain += tmp * tmp;
            }
            innov_gain = sqrt(innov_gain / st->frameSize);
            for (i = 0; i < st->subframeSize; i++) {
                exc[i] = pitch_gain * exc[i - st->last_pitch] +
                         fact * sqrt(1 - pitch_gain) * speex_rand(innov_gain);
            }
        }
        for (i = 0; i < st->subframeSize; i++) {
            sp[i] = exc[i];
        }

        /* Signal synthesis. */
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

    for (i = 0; i < st->frameSize; i++) {
        spx_word32_t sig = PSHR32(st->frame[i], SIG_SHIFT);

        if (sig > 32767) {
            sig = 32767;
        }
        if (sig < -32767) {
            sig = -32767;
        }
        out[i] = sig;
    }

    st->first = 0;
    st->count_lost++;
    st->pitch_gain_buf[st->pitch_gain_buf_idx++] = pitch_gain;
    if (st->pitch_gain_buf_idx > 2) {
        st->pitch_gain_buf_idx = 0;
    }
}

/* nb_decode: decode one frame; without a packet, conceal its loss. */
int nb_decode(void *state, SpeexBits *bits, void *vout) {
    DecState *st;
    int i, sub;
    int pitch;
    spx_word16_t pitch_gain[3];
    spx_word32_t ol_gain;
    int ol_pitch = 0;
    spx_word16_t ol_pitch_coef = 0;
    int best_pitch = 40;
    spx_word16_t best_pitch_gain = 0;
    int wideband;
    int m;
    char *stack;
    spx_coef_t *awk1, *awk2, *awk3;
    spx_word16_t pitch_average = 0;
    spx_word16_t *out = (spx_word16_t *)vout;

    st = (DecState *)state;
    stack = st->stack;

    if (st->encode_submode) {
        /* Check if we're in DTX mode. */
        if (!bits && st->dtx_enabled) {
            st->submodeID = 0;
        } else {
            /* If bits is NULL, consider the packet to be lost. */
            if (!bits) {
                nb_decode_lost(st, out, stack);
                return 0;
            }

            /* Search for next narrowband block (handle requests, skip wideband blocks). */
            do {
                if (speex_bits_remaining(bits) < 5) {
                    return -1;
                }
                wideband = speex_bits_unpack_unsigned(bits, 1);
                if (wideband) {
                    /* Skip wideband block (for compatibility). */
                    int submode;
                    int advance;

                    advance = submode = speex_bits_unpack_unsigned(bits, SB_SUBMODE_BITS);
                    speex_mode_query(&speex_wb_mode, SPEEX_SUBMODE_BITS_PER_FRAME, &advance);
                    if (advance < 0) {
                        speex_warning("Invalid wideband mode encountered. Corrupted stream?");
                        return -2;
                    }
                    advance -= (SB_SUBMODE_BITS + 1);
                    speex_bits_advance(bits, advance);

                    if (speex_bits_remaining(bits) < 5) {
                        return -1;
                    }
                    wideband = speex_bits_unpack_unsigned(bits, 1);
                    if (wideband) {
                        advance = submode = speex_bits_unpack_unsigned(bits, SB_SUBMODE_BITS);
                        speex_mode_query(&speex_wb_mode, SPEEX_SUBMODE_BITS_PER_FRAME, &advance);
                        if (advance < 0) {
                            speex_warning("Invalid wideband mode encountered: corrupted stream?");
                            return -2;
                        }
                        advance -= (SB_SUBMODE_BITS + 1);
                        speex_bits_advance(bits, advance);
                        wideband = speex_bits_unpack_unsigned(bits, 1);
                        if (wideband) {
                            speex_warning(
                                "More than two wideband layers found: corrupted stream?");
                            return -2;
                        }
                    }
                }
                if (speex_bits_remaining(bits) < 4) {
                    return -1;
                }
                m = speex_bits_unpack_unsigned(bits, 4);
                if (m == 15) {
                    /* We found a terminator. */
                    return -1;
                } else if (m == 14) {
                    /* Speex in-band request. */
                    int ret = speex_inband_handler(bits, st->speex_callbacks, state);

                    if (ret) {
                        return ret;
                    }
                } else if (m == 13) {
                    /* User in-band request. */
                    int ret = st->user_callback.func(bits, state, st->user_callback.data);

                    if (ret) {
                        return ret;
                    }
                } else if (m > 8) {
                    /* Invalid mode. */
                    speex_warning("Invalid mode encountered: corrupted stream?");
                    return -2;
                }
            } while (m > 8);

            /* Get the sub-mode that was used. */
            st->submodeID = m;
        }
    }

    /* Shift all buffers by one frame. */
    speex_move(st->inBuf, st->inBuf + st->frameSize,
               (st->bufSize - st->frameSize) * sizeof(spx_sig_t));
    speex_move(st->excBuf, st->excBuf + st->frameSize,
               (st->bufSize - st->frameSize) * sizeof(spx_sig_t));

    /* If null mode (no transmission), just set a couple of things to zero. */
    if (st->submodes[st->submodeID] == 0) {
        spx_coef_t *lpc;

        lpc = PUSH(stack, 11, spx_coef_t);
        bw_lpc(.93f, st->interp_qlpc, lpc, 10);
        {
            float innov_gain = 0;

            for (i = 0; i < st->frameSize; i++) {
                float tmp = st->innov[i];

                innov_gain += tmp * tmp;
            }
            innov_gain = sqrt(innov_gain / st->frameSize);
            for (i = 0; i < st->frameSize; i++) {
                st->exc[i] = 0;
            }
            speex_rand_vec(innov_gain, st->exc, st->frameSize);
        }

        st->first = 1;

        /* Final signal synthesis from excitation. */
        iir_mem2(st->exc, lpc, st->frame, st->frameSize, st->lpcSize, st->mem_sp);

        for (i = 0; i < st->frameSize; i++) {
            spx_word32_t sig = PSHR32(st->frame[i], SIG_SHIFT);

            if (sig > 32767) {
                sig = 32767;
            }
            if (sig < -32767) {
                sig = -32767;
            }
            out[i] = sig;
        }

        st->count_lost = 0;
        return 0;
    }

    /* Unquantize LSPs. */
    SUBMODE(lsp_unquant)(st->qlsp, st->lpcSize, bits);

    /* Damp memory if a frame was lost and the LSP changed too much. */
    if (st->count_lost) {
        float fact;
        float lsp_dist = 0;

        for (i = 0; i < st->lpcSize; i++) {
            lsp_dist += fabs(st->old_qlsp[i] - st->qlsp[i]);
        }
        fact = .6 * exp(-.2 * lsp_dist);
        for (i = 0; i < 2 * st->lpcSize; i++) {
            st->mem_sp[i] = fact * st->mem_sp[i];
        }
    }

    /* Handle first frame and lost-packet case. */
    if (st->first || st->count_lost) {
        for (i = 0; i < st->lpcSize; i++) {
            st->old_qlsp[i] = st->qlsp[i];
        }
    }

    /* Get open-loop pitch estimation for low bit-rate pitch coding. */
    if (SUBMODE(lbr_pitch) != -1) {
        ol_pitch = st->min_pitch + speex_bits_unpack_unsigned(bits, 7);
    }

    if (SUBMODE(forced_pitch_gain)) {
        int quant;

        quant = speex_bits_unpack_unsigned(bits, 4);
        ol_pitch_coef = 0.066667 * quant;
    }

    /* Get global excitation gain. */
    {
        int qe;

        qe = speex_bits_unpack_unsigned(bits, 5);
        ol_gain = exp(qe / 3.5);
    }

    awk1 = PUSH(stack, st->lpcSize + 1, spx_coef_t);
    awk2 = PUSH(stack, st->lpcSize + 1, spx_coef_t);
    awk3 = PUSH(stack, st->lpcSize + 1, spx_coef_t);

    if (st->submodeID == 1) {
        int extra;

        extra = speex_bits_unpack_unsigned(bits, 4);

        if (extra == 15) {
            st->dtx_enabled = 1;
        } else {
            st->dtx_enabled = 0;
        }
    }
    if (st->submodeID > 1) {
        st->dtx_enabled = 0;
    }

    /* Loop on subframes. */
    for (sub = 0; sub < st->nbSubframes; sub++) {
        int offset;
        spx_sig_t *sp, *exc;
        spx_word16_t tmp;

        /* Offset relative to start of frame. */
        offset = st->subframeSize * sub;
        /* Original signal. */
        sp = st->frame + offset;
        /* Excitation. */
        exc = st->exc + offset;

        /* LSP interpolation (quantized and unquantized). */
        lsp_interpolate(st->old_qlsp, st->qlsp, st->interp_qlsp, st->lpcSize, sub,
                        st->nbSubframes);

        /* Make sure the LSP's are stable. */
        lsp_enforce_margin(st->interp_qlsp, st->lpcSize, LSP_MARGIN);

        /* Compute interpolated LPCs (unquantized). */
        lsp_to_lpc(st->interp_qlsp, st->interp_qlpc, st->lpcSize, stack);

        /* Compute enhanced synthesis filter. */
        if (st->lpc_enh_enabled) {
            bw_lpc(SUBMODE(lpc_enh_k1), st->interp_qlpc, awk1, st->lpcSize);
            bw_lpc(SUBMODE(lpc_enh_k2), st->interp_qlpc, awk2, st->lpcSize);
            bw_lpc(SUBMODE(lpc_enh_k3), st->interp_qlpc, awk3, st->lpcSize);
        }

        /* Compute analysis filter at w=pi. */
        {
            spx_word32_t pi_g = st->interp_qlpc[0];

            for (i = 1; i <= st->lpcSize; i += 2) {
                pi_g = ADD32(pi_g, st->interp_qlpc[i + 1] - st->interp_qlpc[i]);
            }
            st->pi_gain[sub] = pi_g;
        }

        /* Reset excitation. */
        for (i = 0; i < st->subframeSize; i++) {
            exc[i] = 0;
        }

        /* Adaptive codebook contribution. */
        if (SUBMODE(ltp_unquant)) {
            int pit_min, pit_max;

            /* Handle pitch constraints if any. */
            if (SUBMODE(lbr_pitch) != -1) {
                int margin;

                margin = SUBMODE(lbr_pitch);
                if (margin) {
                    pit_min = ol_pitch - margin + 1;
                    if (pit_min < st->min_pitch) {
                        pit_min = st->min_pitch;
                    }
                    pit_max = ol_pitch + margin;
                    if (pit_max > st->max_pitch) {
                        pit_max = st->max_pitch;
                    }
                } else {
                    pit_min = pit_max = ol_pitch;
                }
            } else {
                pit_min = st->min_pitch;
                pit_max = st->max_pitch;
            }

            SUBMODE(ltp_unquant)(exc, pit_min, pit_max, ol_pitch_coef, SUBMODE(ltp_params),
                                 st->subframeSize, &pitch, &pitch_gain[0], bits, stack,
                                 st->count_lost, offset, st->last_pitch_gain, 0);

            /* If we had lost frames, check energy of last received frame. */
            if (st->count_lost && ol_gain < st->last_ol_gain) {
                float fact = ol_gain / (st->last_ol_gain + 1);

                for (i = 0; i < st->subframeSize; i++) {
                    exc[i] = fact * exc[i];
                }
            }

            tmp = gain_3tap_to_1tap(pitch_gain);

            pitch_average += tmp;
            if (tmp > best_pitch_gain) {
                best_pitch = pitch;
                best_pitch_gain = tmp;
            }
        } else {
            speex_error("No pitch prediction, what's wrong");
        }

        /* Unquantize the innovation. */
        {
            int q_energy;
            spx_word32_t ener;
            spx_sig_t *innov;

            innov = st->innov + sub * st->subframeSize;
            for (i = 0; i < st->subframeSize; i++) {
                innov[i] = 0;
            }

            /* Decode sub-frame gain correction. */
            if (SUBMODE(have_subframe_gain) == 3) {
                q_energy = speex_bits_unpack_unsigned(bits, 3);
                ener = MULT16_32_Q14(exc_gain_quant_scal3[q_energy], ol_gain);
            } else if (SUBMODE(have_subframe_gain) == 1) {
                q_energy = speex_bits_unpack_unsigned(bits, 1);
                ener = MULT16_32_Q14(exc_gain_quant_scal1[q_energy], ol_gain);
            } else {
                ener = ol_gain;
            }

            if (SUBMODE(innovation_unquant)) {
                /* Fixed codebook contribution. */
                SUBMODE(innovation_unquant)(innov, SUBMODE(innovation_params), st->subframeSize,
                                            bits, stack);
            } else {
                speex_error("No fixed codebook");
            }

            /* De-normalize innovation and update excitation. */
            signal_mul(innov, innov, ener, st->subframeSize);

            /* Vocoder mode. */
            if (st->submodeID == 1) {
                float g = ol_pitch_coef;

                for (i = 0; i < st->subframeSize; i++) {
                    exc[i] = 0;
                }
                while (st->voc_offset < st->subframeSize) {
                    if (st->voc_offset >= 0) {
                        exc[st->voc_offset] = (sqrt(1.0 * ol_pitch));
                    }
                    st->voc_offset += ol_pitch;
                }
                st->voc_offset -= st->subframeSize;

                g = .5 + 2 * (g - .6);
                if (g < 0) {
                    g = 0;
                }
                if (g > 1) {
                    g = 1;
                }
                for (i = 0; i < st->subframeSize; i++) {
                    float exci = exc[i];

                    exc[i] = g * ((.8 * exc[i] + .6 * st->voc_m1) * ol_gain + .5 * innov[i]) -
                             .5 * g * st->voc_m2 + (1 - g) * innov[i];
                    st->voc_m1 = exci;
                    st->voc_m2 = innov[i];
                    st->voc_mean = .95 * st->voc_mean + .05 * exc[i];
                    exc[i] -= st->voc_mean;
                }
            } else {
                for (i = 0; i < st->subframeSize; i++) {
                    exc[i] += innov[i];
                }
            }
            /* Decode second codebook (only for some modes). */
            if (SUBMODE(double_codebook)) {
                char *tmp_stack = stack;
                spx_sig_t *innov2 = PUSH(tmp_stack, st->subframeSize, spx_sig_t);

                for (i = 0; i < st->subframeSize; i++) {
                    innov2[i] = 0;
                }
                SUBMODE(innovation_unquant)(innov2, SUBMODE(innovation_params), st->subframeSize,
                                            bits, tmp_stack);
                signal_mul(innov2, innov2, (spx_word32_t)(ener * (1 / 2.2)), st->subframeSize);
                for (i = 0; i < st->subframeSize; i++) {
                    exc[i] += innov2[i];
                }
            }
        }

        for (i = 0; i < st->subframeSize; i++) {
            sp[i] = exc[i];
        }

        /* Signal synthesis. */
        if (st->lpc_enh_enabled && SUBMODE(comb_gain) > 0) {
            comb_filter(exc, sp, st->interp_qlpc, st->lpcSize, st->subframeSize, pitch,
                        pitch_gain, SUBMODE(comb_gain), st->comb_mem);
        }
        if (st->lpc_enh_enabled) {
            /* Use enhanced LPC filter. */
            filter_mem2(sp, awk2, awk1, sp, st->subframeSize, st->lpcSize,
                        st->mem_sp + st->lpcSize);
            filter_mem2(sp, awk3, st->interp_qlpc, sp, st->subframeSize, st->lpcSize, st->mem_sp);
        } else {
            /* Use regular filter. */
            for (i = 0; i < st->lpcSize; i++) {
                st->mem_sp[st->lpcSize + i] = 0;
            }
            iir_mem2(sp, st->interp_qlpc, sp, st->subframeSize, st->lpcSize, st->mem_sp);
        }
    }

    /* Copy output signal. */
    for (i = 0; i < st->frameSize; i++) {
        spx_word32_t sig = PSHR32(st->frame[i], SIG_SHIFT);

        if (sig > 32767) {
            sig = 32767;
        }
        if (sig < -32767) {
            sig = -32767;
        }
        out[i] = sig;
    }

    /* Store the LSPs for interpolation in the next frame. */
    for (i = 0; i < st->lpcSize; i++) {
        st->old_qlsp[i] = st->qlsp[i];
    }

    /* The next frame will not be the first. */
    st->first = 0;
    st->count_lost = 0;
    st->last_pitch = best_pitch;
    st->last_pitch_gain = .25 * pitch_average;
    st->pitch_gain_buf[st->pitch_gain_buf_idx++] = st->last_pitch_gain;
    if (st->pitch_gain_buf_idx > 2) {
        st->pitch_gain_buf_idx = 0;
    }

    st->last_ol_gain = ol_gain;

    return 0;
}
