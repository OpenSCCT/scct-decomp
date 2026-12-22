/* versus_speex_sb_encoder.c -- the sub-band encoder of Speex 1.1.6 (sb_celp.c): the upper band of
   wideband speech */
#include <math.h>
#include "versus_speex_arch.h"
#include "versus_speex_sb_celp.h"
#include "versus_speex_stack.h"

#define M_PI 3.14159265358979323846
#define VERY_SMALL 1e-30f
#define sqr(x) ((x) * (x))

#define SUBMODE(x) st->submodes[st->submodeID]->x

/* sb_encoder_init: makes the encoder of a wideband mode. */
void *sb_encoder_init(const SpeexMode *m)
{
    int i;
    SBEncState *st;
    const SpeexSBMode *mode;

    st = (SBEncState *)speex_alloc(sizeof(SBEncState) + 10000 * sizeof(spx_sig_t));
    st->mode = m;
    mode = (const SpeexSBMode *)m->mode;

    st->stack = ((char *)st) + sizeof(SBEncState);

    st->st_low = speex_encoder_init(mode->nb_mode);
    st->full_frame_size = 2 * mode->frameSize;
    st->frame_size = mode->frameSize;
    st->subframeSize = mode->subframeSize;
    st->nbSubframes = mode->frameSize / mode->subframeSize;
    st->windowSize = st->frame_size * 3 / 2;
    st->lpcSize = mode->lpcSize;
    st->bufSize = mode->bufSize;

    st->encode_submode = 1;
    st->submodes = mode->submodes;
    st->submodeSelect = st->submodeID = mode->defaultSubmode;

    i = 9;
    speex_encoder_ctl(st->st_low, SPEEX_SET_QUALITY, &i);

    st->lag_factor = mode->lag_factor;
    st->lpc_floor = mode->lpc_floor;
    st->gamma1 = mode->gamma1;
    st->gamma2 = mode->gamma2;
    st->first = 1;

    st->x0d = PUSH(st->stack, st->frame_size, spx_sig_t);
    st->x1d = PUSH(st->stack, st->frame_size, spx_sig_t);
    st->high = PUSH(st->stack, st->full_frame_size, spx_sig_t);
    st->y0 = PUSH(st->stack, st->full_frame_size, spx_sig_t);
    st->y1 = PUSH(st->stack, st->full_frame_size, spx_sig_t);

    st->h0_mem = PUSH(st->stack, QMF_ORDER, spx_word16_t);
    st->h1_mem = PUSH(st->stack, QMF_ORDER, spx_word32_t);
    st->g0_mem = PUSH(st->stack, QMF_ORDER, spx_word32_t);
    st->g1_mem = PUSH(st->stack, QMF_ORDER, spx_word32_t);

    st->buf = PUSH(st->stack, st->windowSize, spx_sig_t);
    st->excBuf = PUSH(st->stack, st->bufSize, spx_sig_t);
    st->exc = st->excBuf + st->bufSize - st->windowSize;

    st->res = PUSH(st->stack, st->frame_size, spx_sig_t);
    st->sw = PUSH(st->stack, st->frame_size, spx_sig_t);
    st->target = PUSH(st->stack, st->frame_size, spx_sig_t);
    {
        int part1;
        int part2;

        part1 = st->subframeSize * 7 / 2;
        part2 = st->subframeSize * 5 / 2;
        st->window = PUSH(st->stack, st->windowSize, float);
        for (i = 0; i < part1; i++) {
            st->window[i] = .54 - .46 * cos(M_PI * i / part1);
        }
        for (i = 0; i < part2; i++) {
            st->window[part1 + i] = .54 + .46 * cos(M_PI * i / part2);
        }
    }

    st->lagWindow = PUSH(st->stack, st->lpcSize + 1, float);
    for (i = 0; i < st->lpcSize + 1; i++) {
        st->lagWindow[i] = 16384 * exp(-.5 * sqr(2 * M_PI * st->lag_factor * i));
    }

    st->autocorr = PUSH(st->stack, st->lpcSize + 1, spx_word16_t);
    st->lpc = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->bw_lpc1 = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->bw_lpc2 = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->lsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->old_lsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->old_qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->interp_lsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->interp_qlsp = PUSH(st->stack, st->lpcSize, spx_lsp_t);
    st->interp_lpc = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->interp_qlpc = PUSH(st->stack, st->lpcSize + 1, spx_coef_t);
    st->pi_gain = PUSH(st->stack, st->nbSubframes, spx_word32_t);

    st->mem_sp = PUSH(st->stack, st->lpcSize, spx_mem_t);
    st->mem_sp2 = PUSH(st->stack, st->lpcSize, spx_mem_t);
    st->mem_sw = PUSH(st->stack, st->lpcSize, spx_mem_t);

    st->vbr_quality = 8;
    st->vbr_enabled = 0;
    st->vad_enabled = 0;
    st->abr_enabled = 0;
    st->relative_quality = 0;

    st->complexity = 2;
    speex_encoder_ctl(st->st_low, SPEEX_GET_SAMPLING_RATE, &st->sampling_rate);
    st->sampling_rate *= 2;
    return st;
}

/* sb_encoder_destroy: frees the encoder and the narrowband encoder below it. */
void sb_encoder_destroy(void *state)
{
    SBEncState *st = (SBEncState *)state;

    speex_encoder_destroy(st->st_low);
    speex_free(st);
}

/* sb_encode: codes one frame, the lower band with the narrowband encoder and the upper band here.
   Returns 0 when nothing needs to be sent. */
int sb_encode(void *state, void *vin, SpeexBits *bits)
{
    SBEncState *st;
    int i;
    int roots;
    int sub;
    char *stack;
    spx_mem_t *mem;
    spx_sig_t *innov;
    spx_sig_t *target;
    spx_word16_t *syn_resp;
    spx_word32_t *low_pi_gain;
    spx_sig_t *low_exc;
    spx_sig_t *low_innov;
    const SpeexSBMode *mode;
    int dtx;
    spx_word16_t *in = (spx_word16_t *)vin;

    st = (SBEncState *)state;
    stack = st->stack;
    mode = (const SpeexSBMode *)st->mode->mode;

    {
        spx_word16_t *low;

        low = PUSH(stack, st->frame_size, spx_word16_t);
        qmf_decomp(in, h0, st->x0d, st->x1d, st->full_frame_size, QMF_ORDER, st->h0_mem, stack);
        for (i = 0; i < st->frame_size; i++) {
            low[i] = PSHR(st->x0d[i], SIG_SHIFT);
        }

        speex_encode_native(st->st_low, low, bits);

        for (i = 0; i < st->frame_size; i++) {
            st->x0d[i] = SHL(low[i], SIG_SHIFT);
        }
    }
    for (i = 0; i < st->windowSize - st->frame_size; i++) {
        st->high[i] = st->high[st->frame_size + i];
    }
    for (i = 0; i < st->frame_size; i++) {
        st->high[st->windowSize - st->frame_size + i] = SATURATE(st->x1d[i], 536854528);
    }

    speex_move(st->excBuf, st->excBuf + st->frame_size,
               (st->bufSize - st->frame_size) * sizeof(spx_sig_t));

    low_pi_gain = PUSH(stack, st->nbSubframes, spx_word32_t);
    low_exc = PUSH(stack, st->frame_size, spx_sig_t);
    low_innov = PUSH(stack, st->frame_size, spx_sig_t);
    speex_encoder_ctl(st->st_low, SPEEX_GET_PI_GAIN, low_pi_gain);
    speex_encoder_ctl(st->st_low, SPEEX_GET_EXC, low_exc);
    speex_encoder_ctl(st->st_low, SPEEX_GET_INNOV, low_innov);

    speex_encoder_ctl(st->st_low, SPEEX_GET_LOW_MODE, &dtx);
    if (dtx == 0) {
        dtx = 1;
    } else {
        dtx = 0;
    }

    {
        spx_word16_t *w_sig;

        w_sig = PUSH(stack, st->windowSize, spx_word16_t);
        for (i = 0; i < st->windowSize; i++) {
            w_sig[i] = SHR(MULT16_16(SHR((spx_word32_t)(st->high[i]), SIG_SHIFT), st->window[i]),
                           SIG_SHIFT);
        }
        _spx_autocorr(w_sig, st->autocorr, st->lpcSize + 1, st->windowSize);
    }
    st->autocorr[0] = (spx_word16_t)(st->autocorr[0] * st->lpc_floor);
    for (i = 0; i < st->lpcSize + 1; i++) {
        st->autocorr[i] = MULT16_16_Q14(st->autocorr[i], st->lagWindow[i]);
    }

    _spx_lpc(st->lpc + 1, st->autocorr, st->lpcSize);
    st->lpc[0] = (spx_coef_t)LPC_SCALING;

    roots = lpc_to_lsp(st->lpc, st->lpcSize, st->lsp, 15, LSP_DELTA1, stack);
    if (roots != st->lpcSize) {
        roots = lpc_to_lsp(st->lpc, st->lpcSize, st->lsp, 11, LSP_DELTA2, stack);
        if (roots != st->lpcSize) {
            for (i = 0; i < st->lpcSize; i++) {
                st->lsp[i] = M_PI * ((float)(i + 1)) / (st->lpcSize + 1);
            }
        }
    }

    if ((st->vbr_enabled || st->vad_enabled) && !dtx) {
        float e_low = 0;
        float e_high = 0;
        float ratio;

        if (st->abr_enabled) {
            float qual_change = 0;

            if (st->abr_drift2 * st->abr_drift > 0) {
                qual_change = -.00001 * st->abr_drift / (1 + st->abr_count);
                if (qual_change > .1) {
                    qual_change = .1;
                }
                if (qual_change < -.1) {
                    qual_change = -.1;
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

        e_low = compute_rms(st->x0d, st->frame_size);
        e_high = compute_rms(st->high, st->frame_size);
        ratio = 2 * log((1 + e_high) / (1 + e_low));

        speex_encoder_ctl(st->st_low, SPEEX_GET_RELATIVE_QUALITY, &st->relative_quality);
        if (ratio < -4) {
            ratio = -4;
        }
        if (ratio > 2) {
            ratio = 2;
        }
        if (st->vbr_enabled) {
            int modeid;

            modeid = mode->nb_modes - 1;
            st->relative_quality += 1.0 * (ratio + 2);
            if (st->relative_quality < -1) {
                st->relative_quality = -1;
            }
            while (modeid) {
                int v1;
                float thresh;

                v1 = (int)floor(st->vbr_quality);
                if (v1 == 10) {
                    thresh = mode->vbr_thresh[modeid][v1];
                } else {
                    thresh = (st->vbr_quality - v1) * mode->vbr_thresh[modeid][v1 + 1]
                        + (1 + v1 - st->vbr_quality) * mode->vbr_thresh[modeid][v1];
                }
                if (st->relative_quality >= thresh) {
                    break;
                }
                modeid--;
            }
            speex_encoder_ctl(state, SPEEX_SET_HIGH_MODE, &modeid);
            if (st->abr_enabled) {
                int bitrate;

                speex_encoder_ctl(state, SPEEX_GET_BITRATE, &bitrate);
                st->abr_drift += (bitrate - st->abr_enabled);
                st->abr_drift2 = .95 * st->abr_drift2 + .05 * (bitrate - st->abr_enabled);
                st->abr_count += 1.0;
            }
        } else {
            int modeid;

            if (st->relative_quality < 2.0) {
                modeid = 1;
            } else {
                modeid = st->submodeSelect;
            }
            st->submodeID = modeid;
        }
    }

    if (st->encode_submode) {
        speex_bits_pack(bits, 1, 1);
        if (dtx) {
            speex_bits_pack(bits, 0, SB_SUBMODE_BITS);
        } else {
            speex_bits_pack(bits, st->submodeID, SB_SUBMODE_BITS);
        }
    }

    if (dtx || st->submodes[st->submodeID] == 0) {
        for (i = 0; i < st->frame_size; i++) {
            st->exc[i] = st->sw[i] = VERY_SMALL;
        }

        for (i = 0; i < st->lpcSize; i++) {
            st->mem_sw[i] = 0;
        }
        st->first = 1;

        iir_mem2(st->exc, st->interp_qlpc, st->high, st->frame_size, st->lpcSize, st->mem_sp);

        fir_mem_up(st->x0d, h0, st->y0, st->full_frame_size, QMF_ORDER, st->g0_mem, stack);
        fir_mem_up(st->high, h1, st->y1, st->full_frame_size, QMF_ORDER, st->g1_mem, stack);

        for (i = 0; i < st->full_frame_size; i++) {
            in[i] = 2 * (st->y0[i] - st->y1[i]);
        }

        if (dtx) {
            return 0;
        } else {
            return 1;
        }
    }

    SUBMODE(lsp_quant)(st->lsp, st->qlsp, st->lpcSize, bits);

    if (st->first) {
        for (i = 0; i < st->lpcSize; i++) {
            st->old_lsp[i] = st->lsp[i];
        }
        for (i = 0; i < st->lpcSize; i++) {
            st->old_qlsp[i] = st->qlsp[i];
        }
    }

    mem = PUSH(stack, st->lpcSize, spx_mem_t);
    syn_resp = PUSH(stack, st->subframeSize, spx_word16_t);
    innov = PUSH(stack, st->subframeSize, spx_sig_t);

    for (sub = 0; sub < st->nbSubframes; sub++) {
        spx_sig_t *exc;
        spx_sig_t *sp;
        spx_sig_t *res;
        spx_sig_t *sw;
        spx_word16_t filter_ratio;
        int offset;
        spx_word32_t rl;
        spx_word32_t rh;
        spx_word16_t eh = 0;

        offset = st->subframeSize * sub;
        sp = st->high + offset;
        exc = st->exc + offset;
        res = st->res + offset;
        target = st->target + offset;
        sw = st->sw + offset;

        lsp_interpolate(st->old_lsp, st->lsp, st->interp_lsp, st->lpcSize, sub, st->nbSubframes);
        lsp_interpolate(st->old_qlsp, st->qlsp, st->interp_qlsp, st->lpcSize, sub,
                        st->nbSubframes);

        lsp_enforce_margin(st->interp_lsp, st->lpcSize, LSP_MARGIN);
        lsp_enforce_margin(st->interp_qlsp, st->lpcSize, LSP_MARGIN);

        lsp_to_lpc(st->interp_lsp, st->interp_lpc, st->lpcSize, stack);
        lsp_to_lpc(st->interp_qlsp, st->interp_qlpc, st->lpcSize, stack);

        bw_lpc(st->gamma1, st->interp_lpc, st->bw_lpc1, st->lpcSize);
        bw_lpc(st->gamma2, st->interp_lpc, st->bw_lpc2, st->lpcSize);

        rh = LPC_SCALING;
        st->pi_gain[sub] = LPC_SCALING;
        for (i = 1; i <= st->lpcSize; i += 2) {
            rh += st->interp_qlpc[i + 1] - st->interp_qlpc[i];
            st->pi_gain[sub] += st->interp_qlpc[i] + st->interp_qlpc[i + 1];
        }

        rl = low_pi_gain[sub];
        filter_ratio = (rl + .01) / (rh + .01);

        fir_mem2(sp, st->interp_qlpc, exc, st->subframeSize, st->lpcSize, st->mem_sp2);
        eh = compute_rms(exc, st->subframeSize);

        if (!SUBMODE(innovation_quant)) {
            float g;
            spx_word16_t el;

            el = compute_rms(low_innov + offset, st->subframeSize);
            g = eh / (.01 + el);
            g *= filter_ratio;
            {
                int quant = (int)floor(.5 + 10 + 8.0 * log((g + .0001)));

                if (quant < 0) {
                    quant = 0;
                }
                if (quant > 31) {
                    quant = 31;
                }
                speex_bits_pack(bits, quant, 5);
            }
        } else {
            spx_word16_t gc;
            spx_word32_t scale;
            spx_word16_t el;

            el = compute_rms(low_exc + offset, st->subframeSize);
            gc = (1 + eh) * filter_ratio / (1 + el);
            if (st->subframeSize == 80) {
                gc *= .70711;
            }
            {
                int qgc = (int)floor(.5 + 3.7 * (log(gc) + 0.15556));

                if (qgc < 0) {
                    qgc = 0;
                }
                if (qgc > 15) {
                    qgc = 15;
                }
                speex_bits_pack(bits, qgc, 4);
                gc = exp((1 / 3.7) * qgc - 0.15556);
            }
            if (st->subframeSize == 80) {
                gc *= 1.4142;
            }
            scale = SIG_SCALING * gc / filter_ratio * (1 + el);

            for (i = 0; i < st->subframeSize; i++) {
                exc[i] = VERY_SMALL;
            }
            exc[0] = SIG_SCALING;
            syn_percep_zero(exc, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2, syn_resp,
                            st->subframeSize, st->lpcSize, stack);

            for (i = 0; i < st->subframeSize; i++) {
                exc[i] = VERY_SMALL;
            }

            for (i = 0; i < st->lpcSize; i++) {
                mem[i] = st->mem_sp[i];
            }
            iir_mem2(exc, st->interp_qlpc, exc, st->subframeSize, st->lpcSize, mem);

            for (i = 0; i < st->lpcSize; i++) {
                mem[i] = st->mem_sw[i];
            }
            filter_mem2(exc, st->bw_lpc1, st->bw_lpc2, res, st->subframeSize, st->lpcSize, mem);

            for (i = 0; i < st->lpcSize; i++) {
                mem[i] = st->mem_sw[i];
            }
            filter_mem2(sp, st->bw_lpc1, st->bw_lpc2, sw, st->subframeSize, st->lpcSize, mem);

            for (i = 0; i < st->subframeSize; i++) {
                target[i] = sw[i] - res[i];
            }

            for (i = 0; i < st->subframeSize; i++) {
                exc[i] = 0;
            }

            signal_div(target, target, scale, st->subframeSize);

            for (i = 0; i < st->subframeSize; i++) {
                innov[i] = 0;
            }

            SUBMODE(innovation_quant)(target, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2,
                                      SUBMODE(innovation_params), st->lpcSize, st->subframeSize,
                                      innov, syn_resp, bits, stack, (st->complexity + 1) >> 1);
            signal_mul(innov, innov, scale, st->subframeSize);

            for (i = 0; i < st->subframeSize; i++) {
                exc[i] += innov[i];
            }

            if (SUBMODE(double_codebook)) {
                char *tmp_stack = stack;
                spx_sig_t *innov2;

                innov2 = PUSH(tmp_stack, st->subframeSize, spx_sig_t);
                for (i = 0; i < st->subframeSize; i++) {
                    innov2[i] = 0;
                }
                for (i = 0; i < st->subframeSize; i++) {
                    target[i] *= 2.5;
                }
                SUBMODE(innovation_quant)(target, st->interp_qlpc, st->bw_lpc1, st->bw_lpc2,
                                          SUBMODE(innovation_params), st->lpcSize,
                                          st->subframeSize, innov2, syn_resp, bits, tmp_stack,
                                          (st->complexity + 1) >> 1);
                for (i = 0; i < st->subframeSize; i++) {
                    innov2[i] *= scale * (1 / 2.5) / SIG_SCALING;
                }
                for (i = 0; i < st->subframeSize; i++) {
                    exc[i] += innov2[i];
                }
            }
        }

        for (i = 0; i < st->lpcSize; i++) {
            mem[i] = st->mem_sp[i];
        }
        iir_mem2(exc, st->interp_qlpc, sp, st->subframeSize, st->lpcSize, st->mem_sp);

        filter_mem2(sp, st->bw_lpc1, st->bw_lpc2, sw, st->subframeSize, st->lpcSize, st->mem_sw);
    }

    fir_mem_up(st->x0d, h0, st->y0, st->full_frame_size, QMF_ORDER, st->g0_mem, stack);
    fir_mem_up(st->high, h1, st->y1, st->full_frame_size, QMF_ORDER, st->g1_mem, stack);

    for (i = 0; i < st->full_frame_size; i++) {
        in[i] = 2 * (st->y0[i] - st->y1[i]);
    }
    for (i = 0; i < st->lpcSize; i++) {
        st->old_lsp[i] = st->lsp[i];
    }
    for (i = 0; i < st->lpcSize; i++) {
        st->old_qlsp[i] = st->qlsp[i];
    }

    st->first = 0;
    return 1;
}
