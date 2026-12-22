/* versus_speex_nb_encoder.c -- encoding of one narrowband frame (Speex 1.1.6)

   Speex is an open source library: Copyright (C) 2002-2004 Jean-Marc Valin, BSD licence. The names
   are the library's own. */
#include <math.h>
#include "versus_speex_nb_celp.h"

#define VERY_SMALL 1e-30f
#define LSP_MARGIN .002f
#define LSP_DELTA1 .2f
#define LSP_DELTA2 .05f

#define ABS(x) ((x) < 0 ? (-(x)) : (x))
#define SUBMODE(x) st->submodes[st->submodeID]->x

/* misc.c */
void speex_move(void *dest, void *src, int n);
void speex_error(const char *str);

/* lpc.c, lsp.c */
void _spx_autocorr(const spx_word16_t *x, spx_word16_t *ac, int lag, int n);
spx_word32_t _spx_lpc(spx_coef_t *lpc, const spx_word16_t *ac, int p);
int lpc_to_lsp(spx_coef_t *a, int lpcrdr, spx_lsp_t *freq, int nb, spx_word16_t delta, char *stack);
void lsp_to_lpc(spx_lsp_t *freq, spx_coef_t *ak, int lpcrdr, char *stack);
void lsp_enforce_margin(spx_lsp_t *lsp, int len, spx_word16_t margin);
void lsp_interpolate(spx_lsp_t *old_lsp, spx_lsp_t *new_lsp, spx_lsp_t *interp_lsp, int len,
                     int subframe, int nb_subframes);

/* filters.c */
void bw_lpc(spx_word16_t gamma, const spx_coef_t *lpc_in, spx_coef_t *lpc_out, int order);
void signal_mul(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len);
void signal_div(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len);

/* ltp.c, vq.c, vbr.c, cb_search.c */
void open_loop_nbest_pitch(spx_sig_t *sw, int start, int end, int len, int *pitch,
                           spx_word16_t *gain, int N, char *stack);
int scal_quant(spx_word16_t in, const spx_word16_t *boundary, int entries);
float vbr_analysis(VBRState *vbr, spx_word16_t *sig, int len, int pitch, float pitch_coef);
void noise_codebook_quant(spx_sig_t target[], spx_coef_t ak[], spx_coef_t awk1[],
                          spx_coef_t awk2[], const void *par, int p, int nsf, spx_sig_t *exc,
                          spx_word16_t *r, SpeexBits *bits, char *stack, int complexity);

/* Tables, bound to the retail data. */
extern const float vbr_nb_thresh[9][11];
extern const float exc_gain_quant_scal3_bound[7];
extern const float exc_gain_quant_scal3[8];
extern const float exc_gain_quant_scal1_bound[1];
extern const float exc_gain_quant_scal1[2];

/* nb_encode: encode one frame and leave the decoded signal in its place. */
int nb_encode(void *state, float *in, SpeexBits *bits) {
    EncState *st;
    int i, sub, roots;
    int ol_pitch;
    spx_word16_t ol_pitch_coef;
    spx_word32_t ol_gain;
    spx_sig_t *res, *target;
    spx_mem_t *mem;
    char *stack;
    spx_sig_t *syn_resp;
    spx_sig_t *orig;

    st = (EncState *)state;
    stack = st->stack;

    /* Copy new data in input buffer. */
    speex_move(st->inBuf, st->inBuf + st->frameSize,
               (st->bufSize - st->frameSize) * sizeof(spx_sig_t));
    for (i = 0; i < st->frameSize; i++) {
        st->inBuf[st->bufSize - st->frameSize + i] = SHL32((int)in[i], SIG_SHIFT);
    }

    /* Move signals one frame towards the past. */
    speex_move(st->exc2Buf, st->exc2Buf + st->frameSize,
               (st->bufSize - st->frameSize) * sizeof(spx_sig_t));
    speex_move(st->excBuf, st->excBuf + st->frameSize,
               (st->bufSize - st->frameSize) * sizeof(spx_sig_t));
    speex_move(st->swBuf, st->swBuf + st->frameSize,
               (st->bufSize - st->frameSize) * sizeof(spx_sig_t));

    {
        spx_word16_t *w_sig;

        w_sig = PUSH(stack, st->windowSize, spx_word16_t);
        /* Window for analysis. */
        for (i = 0; i < st->windowSize; i++) {
            w_sig[i] = SHR32(MULT16_16(SHR(st->frame[i], SIG_SHIFT), st->window[i]), SIG_SHIFT);
        }

        /* Compute auto-correlation. */
        _spx_autocorr(w_sig, st->autocorr, st->lpcSize + 1, st->windowSize);
    }

    /* Noise floor in auto-correlation domain. */
    st->autocorr[0] *= st->lpc_floor;

    /* Lag windowing: equivalent to filtering in the power-spectrum domain. */
    for (i = 0; i < st->lpcSize + 1; i++) {
        st->autocorr[i] = MULT16_16_Q14(st->autocorr[i], st->lagWindow[i]);
    }

    /* Levinson-Durbin. */
    _spx_lpc(st->lpc + 1, st->autocorr, st->lpcSize);
    st->lpc[0] = (spx_coef_t)1.f;

    /* LPC to LSPs (x-domain) transform. */
    roots = lpc_to_lsp(st->lpc, st->lpcSize, st->lsp, 15, LSP_DELTA1, stack);
    if (roots != st->lpcSize) {
        if (st->complexity > 1) {
            roots = lpc_to_lsp(st->lpc, st->lpcSize, st->lsp, 11, LSP_DELTA2, stack);
        }
        if (roots != st->lpcSize) {
            /* Without all the pairs, use the previous filter. */
            for (i = 0; i < st->lpcSize; i++) {
                st->lsp[i] = st->old_lsp[i];
            }
        }
    }

    /* LSP interpolation for the whole frame. */
    if (st->first) {
        for (i = 0; i < st->lpcSize; i++) {
            st->interp_lsp[i] = st->lsp[i];
        }
    } else {
        lsp_interpolate(st->old_lsp, st->lsp, st->interp_lsp, st->lpcSize, st->nbSubframes,
                        st->nbSubframes << 1);
    }

    lsp_enforce_margin(st->interp_lsp, st->lpcSize, LSP_MARGIN);

    /* Compute interpolated LPCs (unquantized) for whole frame. */
    lsp_to_lpc(st->interp_lsp, st->interp_lpc, st->lpcSize, stack);

    /* Open-loop pitch. */
    if (!st->submodes[st->submodeID] || st->vbr_enabled || st->vad_enabled ||
        SUBMODE(forced_pitch_gain) || SUBMODE(lbr_pitch) != -1) {
        int nol_pitch[6];
        spx_word16_t nol_pitch_coef[6];

        bw_lpc(st->gamma1, st->interp_lpc, st->bw_lpc1, st->lpcSize);
        bw_lpc(st->gamma2, st->interp_lpc, st->bw_lpc2, st->lpcSize);

        filter_mem2(st->frame, st->bw_lpc1, st->bw_lpc2, st->sw, st->frameSize, st->lpcSize,
                    st->mem_sw_whole);

        open_loop_nbest_pitch(st->sw, st->min_pitch, st->max_pitch, st->frameSize, nol_pitch,
                              nol_pitch_coef, 6, stack);
        ol_pitch = nol_pitch[0];
        ol_pitch_coef = nol_pitch_coef[0];
        /* Try to remove pitch multiples. */
        for (i = 1; i < 6; i++) {
            if ((nol_pitch_coef[i] > .85 * ol_pitch_coef) &&
                (ABS(2 * nol_pitch[i] - ol_pitch) <= 2 || ABS(3 * nol_pitch[i] - ol_pitch) <= 3 ||
                 ABS(4 * nol_pitch[i] - ol_pitch) <= 4 ||
                 ABS(5 * nol_pitch[i] - ol_pitch) <= 5)) {
                ol_pitch = nol_pitch[i];
            }
        }
    } else {
        ol_pitch = 0;
        ol_pitch_coef = 0;
    }

    /* Compute the "real" excitation. */
    fir_mem2(st->frame, st->interp_lpc, st->exc, st->frameSize, st->lpcSize, st->mem_exc);

    /* Compute open-loop excitation gain. */
    ol_gain = (compute_rms(st->exc, st->frameSize));

    /* Variable bit rate. */
    if (st->vbr && (st->vbr_enabled || st->vad_enabled)) {
        float lsp_dist = 0;

        for (i = 0; i < st->lpcSize; i++) {
            lsp_dist += (st->old_lsp[i] - st->lsp[i]) * (st->old_lsp[i] - st->lsp[i]);
        }

        if (st->abr_enabled) {
            float qual_change = 0;

            if (st->abr_drift2 * st->abr_drift > 0) {
                /* Only adapt if long-term and short-term drift are the same sign. */
                qual_change = -.00001 * st->abr_drift / (1 + st->abr_count);
                if (qual_change > .05) {
                    qual_change = .05;
                }
                if (qual_change < -.05) {
                    qual_change = -.05;
                }
            }
            st->vbr_quality += qual_change;
            if (st->vbr_quality > 10) {
                st->vbr_quality = 10;
            }
            if (st->vbr_quality < 0) {
                st->vbr_quality = 0;
            }
        }

        st->relative_quality = vbr_analysis(st->vbr, in, st->frameSize, ol_pitch, ol_pitch_coef);
        if (st->vbr_enabled) {
            int mode;
            int choice = 0;
            float min_diff = 100;

            mode = 8;
            while (mode) {
                int v1;
                float thresh;

                v1 = (int)floor(st->vbr_quality);
                if (v1 == 10) {
                    thresh = vbr_nb_thresh[mode][v1];
                } else {
                    thresh = (st->vbr_quality - v1) * vbr_nb_thresh[mode][v1 + 1] +
                             (1 + v1 - st->vbr_quality) * vbr_nb_thresh[mode][v1];
                }
                if (st->relative_quality > thresh && st->relative_quality - thresh < min_diff) {
                    choice = mode;
                    min_diff = st->relative_quality - thresh;
                }
                mode--;
            }
            mode = choice;
            if (mode == 0) {
                if (st->dtx_count == 0 || lsp_dist > .05 || !st->dtx_enabled ||
                    st->dtx_count > 20) {
                    mode = 1;
                    st->dtx_count = 1;
                } else {
                    mode = 0;
                    st->dtx_count++;
                }
            } else {
                st->dtx_count = 0;
            }

            speex_encoder_ctl(state, SPEEX_SET_MODE, &mode);

            if (st->abr_enabled) {
                int bitrate;

                speex_encoder_ctl(state, SPEEX_GET_BITRATE, &bitrate);
                st->abr_drift += (bitrate - st->abr_enabled);
                st->abr_drift2 = .95 * st->abr_drift2 + .05 * (bitrate - st->abr_enabled);
                st->abr_count += 1.0;
            }
        } else {
            /* Voice activity detection only. */
            int mode;

            if (st->relative_quality < 2) {
                if (st->dtx_count == 0 || lsp_dist > .05 || !st->dtx_enabled ||
                    st->dtx_count > 20) {
                    st->dtx_count = 1;
                    mode = 1;
                } else {
                    mode = 0;
                    st->dtx_count++;
                }
            } else {
                st->dtx_count = 0;
                mode = st->submodeSelect;
            }
            st->submodeID = mode;
        }
    } else {
        st->relative_quality = -1;
    }

    if (st->encode_submode) {
        /* First, transmit a zero for narrowband. */
        speex_bits_pack(bits, 0, 1);

        /* Transmit the sub-mode we use for this frame. */
        speex_bits_pack(bits, st->submodeID, NB_SUBMODE_BITS);
    }

    /* If null mode (no transmission), just set a couple of things to zero. */
    if (st->submodes[st->submodeID] == 0) {
        for (i = 0; i < st->frameSize; i++) {
            st->exc[i] = st->exc2[i] = st->sw[i] = VERY_SMALL;
        }

        for (i = 0; i < st->lpcSize; i++) {
            st->mem_sw[i] = 0;
        }
        st->first = 1;
        st->bounded_pitch = 1;

        /* Final signal synthesis from excitation. */
        iir_mem2(st->exc, st->interp_qlpc, st->frame, st->frameSize, st->lpcSize, st->mem_sp);

        for (i = 0; i < st->frameSize; i++) {
            in[i] = st->frame[i];
        }

        return 0;
    }

    /* Special case for first frame. */
    if (st->first) {
        for (i = 0; i < st->lpcSize; i++) {
            st->old_lsp[i] = st->lsp[i];
        }
    }

    /* Quantize LSPs. */
    SUBMODE(lsp_quant)(st->lsp, st->qlsp, st->lpcSize, bits);

    /* If we use low bit-rate pitch mode, transmit open-loop pitch. */
    if (SUBMODE(lbr_pitch) != -1) {
        speex_bits_pack(bits, ol_pitch - st->min_pitch, 7);
    }

    if (SUBMODE(forced_pitch_gain)) {
        int quant;

        quant = (int)floor(.5 + 15 * ol_pitch_coef);
        if (quant > 15) {
            quant = 15;
        }
        if (quant < 0) {
            quant = 0;
        }
        speex_bits_pack(bits, quant, 4);
        ol_pitch_coef = 0.066667 * quant;
    }

    /* Quantize and transmit open-loop excitation gain. */
    {
        int qe = (int)(floor(.5 + 3.5 * log(ol_gain)));

        if (qe < 0) {
            qe = 0;
        }
        if (qe > 31) {
            qe = 31;
        }
        ol_gain = exp(qe / 3.5);
        speex_bits_pack(bits, qe, 5);
    }

    /* Special case for first frame. */
    if (st->first) {
        for (i = 0; i < st->lpcSize; i++) {
            st->old_qlsp[i] = st->qlsp[i];
        }
    }

    /* Filter response. */
    res = PUSH(stack, st->subframeSize, spx_sig_t);
    /* Target signal. */
    target = PUSH(stack, st->subframeSize, spx_sig_t);
    syn_resp = PUSH(stack, st->subframeSize, spx_sig_t);
    mem = PUSH(stack, st->lpcSize, spx_mem_t);
    orig = PUSH(stack, st->frameSize, spx_sig_t);
    for (i = 0; i < st->frameSize; i++) {
        orig[i] = st->frame[i];
    }

    /* Loop on sub-frames. */
    for (sub = 0; sub < st->nbSubframes; sub++) {
        int offset;
        spx_sig_t *sp, *sw, *exc, *exc2;
        int pitch;

        /* Offset relative to start of frame. */
        offset = st->subframeSize * sub;
        /* Original signal. */
        sp = st->frame + offset;
        /* Excitation. */
        exc = st->exc + offset;
        /* Weighted signal. */
        sw = st->sw + offset;

        exc2 = st->exc2 + offset;

        /* LSP interpolation (quantized and unquantized). */
        lsp_interpolate(st->old_lsp, st->lsp, st->interp_lsp, st->lpcSize, sub, st->nbSubframes);
        lsp_interpolate(st->old_qlsp, st->qlsp, st->interp_qlsp, st->lpcSize, sub,
                        st->nbSubframes);

        /* Make sure the filters are stable. */
        lsp_enforce_margin(st->interp_lsp, st->lpcSize, LSP_MARGIN);
        lsp_enforce_margin(st->interp_qlsp, st->lpcSize, LSP_MARGIN);

        /* Compute interpolated LPCs (quantized and unquantized). */
        lsp_to_lpc(st->interp_lsp, st->interp_lpc, st->lpcSize, stack);

        lsp_to_lpc(st->interp_qlsp, st->interp_qlpc, st->lpcSize, stack);

        /* Compute analysis filter gain at w=pi (for use in SB-CELP). */
        {
            spx_word32_t pi_g = st->interp_qlpc[0];

            for (i = 1; i <= st->lpcSize; i += 2) {
                pi_g = ADD32(pi_g, SUB32(st->interp_qlpc[i + 1], st->interp_qlpc[i]));
            }
            st->pi_gain[sub] = pi_g;
        }

        /* Compute bandwidth-expanded (unquantized) LPCs for perceptual weighting. */
        bw_lpc(st->gamma1, st->interp_lpc, st->bw_lpc1, st->lpcSize);
        if (st->gamma2 >= 0) {
            bw_lpc(st->gamma2, st->interp_lpc, st->bw_lpc2, st->lpcSize);
        } else {
            st->bw_lpc2[0] = 1;
            for (i = 1; i <= st->lpcSize; i++) {
                st->bw_lpc2[i] = 0;
            }
        }

        /* Compute impulse response of A(z/g1) / ( A(z)*A(z/g2) ). */
        for (i = 0; i < st->subframeSize; i++) {
            exc[i] = VERY_SMALL;
        }
        exc[0] = 1.f;
        syn_percep_zero(exc, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2, syn_resp,
                        st->subframeSize, st->lpcSize, stack);

        /* Reset excitation. */
        for (i = 0; i < st->subframeSize; i++) {
            exc[i] = VERY_SMALL;
        }
        for (i = 0; i < st->subframeSize; i++) {
            exc2[i] = VERY_SMALL;
        }

        /* Compute zero response of A(z/g1) / ( A(z/g2) * A(z) ). */
        for (i = 0; i < st->lpcSize; i++) {
            mem[i] = st->mem_sp[i];
        }
        iir_mem2(exc, st->interp_qlpc, exc, st->subframeSize, st->lpcSize, mem);

        for (i = 0; i < st->lpcSize; i++) {
            mem[i] = st->mem_sw[i];
        }
        filter_mem2(exc, st->bw_lpc1, st->bw_lpc2, res, st->subframeSize, st->lpcSize, mem);

        /* Compute weighted signal. */
        for (i = 0; i < st->lpcSize; i++) {
            mem[i] = st->mem_sw[i];
        }
        filter_mem2(sp, st->bw_lpc1, st->bw_lpc2, sw, st->subframeSize, st->lpcSize, mem);

        /* Compute target signal. */
        for (i = 0; i < st->subframeSize; i++) {
            target[i] = sw[i] - res[i];
        }

        for (i = 0; i < st->subframeSize; i++) {
            exc[i] = exc2[i] = 0;
        }

        /* If we have a long-term predictor (otherwise, something's wrong). */
        if (SUBMODE(ltp_quant)) {
            int pit_min, pit_max;

            /* Long-term prediction. */
            if (SUBMODE(lbr_pitch) != -1) {
                /* Low bit-rate pitch handling. */
                int margin;

                margin = SUBMODE(lbr_pitch);
                if (margin) {
                    if (ol_pitch < st->min_pitch + margin - 1) {
                        ol_pitch = st->min_pitch + margin - 1;
                    }
                    if (ol_pitch > st->max_pitch - margin) {
                        ol_pitch = st->max_pitch - margin;
                    }
                    pit_min = ol_pitch - margin + 1;
                    pit_max = ol_pitch + margin;
                } else {
                    pit_min = pit_max = ol_pitch;
                }
            } else {
                pit_min = st->min_pitch;
                pit_max = st->max_pitch;
            }

            /* Force pitch to use only the current frame if needed. */
            if (st->bounded_pitch && pit_max > offset) {
                pit_max = offset;
            }

            /* Perform pitch search. */
            pitch = SUBMODE(ltp_quant)(target, sw, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2, exc,
                                       SUBMODE(ltp_params), pit_min, pit_max, ol_pitch_coef,
                                       st->lpcSize, st->subframeSize, bits, stack, exc2, syn_resp,
                                       st->complexity, 0);

            st->pitch[sub] = pitch;
        } else {
            speex_error("No pitch prediction, what's wrong");
        }

        /* Update target for adaptive codebook contribution. */
        syn_percep_zero(exc, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2, res, st->subframeSize,
                        st->lpcSize, stack);
        for (i = 0; i < st->subframeSize; i++) {
            target[i] = SUB32(target[i], res[i]);
        }

        /* Quantization of innovation. */
        {
            spx_sig_t *innov;
            spx_word32_t ener = 0;
            spx_word16_t fine_gain;

            innov = st->innov + st->subframeSize * sub;
            for (i = 0; i < st->subframeSize; i++) {
                innov[i] = 0;
            }

            residue_percep_zero(target, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2, st->buf2,
                                st->subframeSize, st->lpcSize, stack);

            ener = compute_rms(st->buf2, st->subframeSize);
            fine_gain = PDIV32_16(ener, ol_gain);

            /* Calculate gain correction for the sub-frame (if any). */
            if (SUBMODE(have_subframe_gain)) {
                int qe;

                if (SUBMODE(have_subframe_gain) == 3) {
                    qe = scal_quant(fine_gain, exc_gain_quant_scal3_bound, 8);
                    speex_bits_pack(bits, qe, 3);
                    ener = MULT16_32_Q14(exc_gain_quant_scal3[qe], ol_gain);
                } else {
                    qe = scal_quant(fine_gain, exc_gain_quant_scal1_bound, 2);
                    speex_bits_pack(bits, qe, 1);
                    ener = MULT16_32_Q14(exc_gain_quant_scal1[qe], ol_gain);
                }
            } else {
                ener = ol_gain;
            }

            /* Normalize innovation. */
            signal_div(target, target, ener, st->subframeSize);

            /* Quantize innovation. */
            if (SUBMODE(innovation_quant)) {
                /* Codebook search. */
                SUBMODE(innovation_quant)(target, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2,
                                          SUBMODE(innovation_params), st->lpcSize,
                                          st->subframeSize, innov, syn_resp, bits, stack,
                                          st->complexity);

                /* De-normalize innovation and update excitation. */
                signal_mul(innov, innov, ener, st->subframeSize);

                for (i = 0; i < st->subframeSize; i++) {
                    exc[i] += innov[i];
                }
            } else {
                speex_error("No fixed codebook");
            }

            /* In some (rare) modes, we do a second search (more bits) to reduce noise even more. */
            if (SUBMODE(double_codebook)) {
                char *tmp_stack = stack;
                spx_sig_t *innov2 = PUSH(tmp_stack, st->subframeSize, spx_sig_t);

                for (i = 0; i < st->subframeSize; i++) {
                    innov2[i] = 0;
                }
                for (i = 0; i < st->subframeSize; i++) {
                    target[i] *= 2.2;
                }
                SUBMODE(innovation_quant)(target, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2,
                                          SUBMODE(innovation_params), st->lpcSize,
                                          st->subframeSize, innov2, syn_resp, bits, tmp_stack,
                                          st->complexity);
                signal_mul(innov2, innov2, (spx_word32_t)(ener * (1 / 2.2)), st->subframeSize);
                for (i = 0; i < st->subframeSize; i++) {
                    exc[i] += innov2[i];
                }
            }

            signal_mul(target, target, ener, st->subframeSize);
        }

        /* Keep the previous memory. */
        for (i = 0; i < st->lpcSize; i++) {
            mem[i] = st->mem_sp[i];
        }
        /* Final signal synthesis from excitation. */
        iir_mem2(exc, st->interp_qlpc, sp, st->subframeSize, st->lpcSize, st->mem_sp);

        /* Compute weighted signal again, from synthesized speech. */
        filter_mem2(sp, st->bw_lpc1, st->bw_lpc2, sw, st->subframeSize, st->lpcSize, st->mem_sw);
        for (i = 0; i < st->subframeSize; i++) {
            exc2[i] = exc[i];
        }
    }

    /* Store the LSPs for interpolation in the next frame. */
    if (st->submodeID >= 1) {
        for (i = 0; i < st->lpcSize; i++) {
            st->old_lsp[i] = st->lsp[i];
        }
        for (i = 0; i < st->lpcSize; i++) {
            st->old_qlsp[i] = st->qlsp[i];
        }
    }

    if (st->submodeID == 1) {
        if (st->dtx_count) {
            speex_bits_pack(bits, 15, 4);
        } else {
            speex_bits_pack(bits, 0, 4);
        }
    }

    /* The next frame will not be the first. */
    st->first = 0;

    /* Replace input by synthesized speech. */
    for (i = 0; i < st->frameSize; i++) {
        spx_word32_t sig = PSHR32(st->frame[i], SIG_SHIFT);

        if (sig > 32767) {
            sig = 32767;
        }
        if (sig < -32767) {
            sig = -32767;
        }
        in[i] = sig;
    }

    if (SUBMODE(innovation_quant) == noise_codebook_quant || st->submodeID == 0) {
        st->bounded_pitch = 1;
    } else {
        st->bounded_pitch = 0;
    }

    return 1;
}
