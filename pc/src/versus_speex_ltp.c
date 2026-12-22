/* versus_speex_ltp.c -- long-term (pitch) prediction of the Speex codec library */
#include <math.h>
#include "versus_speex_arith.h"
#include "versus_speex_bits.h"
#include "versus_speex_filters.h"
#include "versus_speex_pitch_gain.h"
#include "versus_speex_stack.h"

/* Pitch gain codebook of one sub-mode. */
typedef struct ltp_params {
    signed char *gain_cdbk;
    int gain_bits;
    int pitch_bits;
} ltp_params;

/* inner_prod: dot product of two vectors whose length is a multiple of four. */
static float inner_prod(const float *x, const float *y, int len) {
    int i;
    float sum = 0;

    for (i = 0; i < len; i += 4) {
        float part = 0;

        part += x[i] * y[i];
        part += x[i + 1] * y[i + 1];
        part += x[i + 2] * y[i + 2];
        part += x[i + 3] * y[i + 3];
        sum += part;
    }
    return sum;
}

/* pitch_xcorr: correlation of a signal with its own past, longest delay last. */
static void pitch_xcorr(const float *x, const float *y, float *corr, int len, int nb_pitch,
                        char *stack) {
    int i;

    for (i = 0; i < nb_pitch; i++) {
        corr[nb_pitch - 1 - i] = inner_prod(x, y + i, len);
    }
}

/* open_loop_nbest_pitch: the N most likely pitch periods of a signal, with their gains. */
void open_loop_nbest_pitch(float *sw, int start, int end, int len, int *pitch, float *gain, int N,
                           char *stack) {
    int i, j, k;
    float *best_score;
    float e0;
    float *corr;
    float *energy;
    float *score;

    best_score = PUSH(stack, N, float);
    corr = PUSH(stack, end - start + 1, float);
    energy = PUSH(stack, end - start + 2, float);
    score = PUSH(stack, end - start + 1, float);

    for (i = 0; i < N; i++) {
        best_score[i] = -1;
        gain[i] = 0;
        pitch[i] = start;
    }

    energy[0] = inner_prod(sw - start, sw - start, len);
    e0 = inner_prod(sw, sw, len);
    for (i = start; i <= end; i++) {
        energy[i - start + 1] = energy[i - start] + MULT16_16(sw[-i - 1], sw[-i - 1]) -
                                MULT16_16(sw[-i + len - 1], sw[-i + len - 1]);
    }
    for (i = start; i <= end; i++) {
        corr[i - start] = 0;
        score[i - start] = 0;
    }

    pitch_xcorr(sw, sw - end, corr, len, end - start + 1, stack);

    for (i = start; i <= end; i++) {
        float g = corr[i - start] / (1 + energy[i - start]);

        if (g > 16) {
            g = 16;
        } else if (g < -16) {
            g = -16;
        }
        score[i - start] = MULT16_16(g, corr[i - start]);
    }

    for (i = start; i <= end; i++) {
        if (score[i - start] > best_score[N - 1]) {
            for (j = 0; j < N; j++) {
                if (score[i - start] > best_score[j]) {
                    for (k = N - 1; k > j; k--) {
                        best_score[k] = best_score[k - 1];
                        pitch[k] = pitch[k - 1];
                    }
                    best_score[j] = score[i - start];
                    pitch[j] = i;
                    break;
                }
            }
        }
    }

    for (j = 0; j < N; j++) {
        float g;

        i = pitch[j];
        g = corr[i - start] / (10 + sqrt(e0) * sqrt(energy[i - start]));
        if (g < 0) {
            g = 0;
        }
        gain[j] = g;
    }
}

/* pitch_gain_search_3tap: the best three-tap gain for one pitch period, returns its error. */
static float pitch_gain_search_3tap(const float *target, const float *ak, const float *awk1,
                                    const float *awk2, float *exc, const void *par, int pitch,
                                    int p, int nsf, SpeexBits *bits, char *stack,
                                    const float *exc2, const float *r, int *cdbk_index,
                                    int cdbk_offset) {
    int i, j;
    float *tmp, *tmp2;
    float *x[3];
    float *e[3];
    float corr[3];
    float A[3][3];
    int gain_cdbk_size;
    signed char *gain_cdbk;
    float gain[3];
    float err;

    ltp_params *params;

    params = (ltp_params *)par;
    gain_cdbk_size = 1 << params->gain_bits;
    gain_cdbk = params->gain_cdbk + 3 * gain_cdbk_size * cdbk_offset;
    tmp = PUSH(stack, 3 * nsf, float);
    tmp2 = PUSH(stack, 3 * nsf, float);

    x[0] = tmp;
    x[1] = tmp + nsf;
    x[2] = tmp + 2 * nsf;

    e[0] = tmp2;
    e[1] = tmp2 + nsf;
    e[2] = tmp2 + 2 * nsf;
    for (i = 2; i >= 0; i--) {
        int pp = pitch + 1 - i;

        for (j = 0; j < nsf; j++) {
            if (j - pp < 0) {
                e[i][j] = exc2[j - pp];
            } else if (j - pp - pitch < 0) {
                e[i][j] = exc2[j - pp - pitch];
            } else {
                e[i][j] = 0;
            }
        }

        if (i == 2) {
            syn_percep_zero(e[i], ak, awk1, awk2, x[i], nsf, p, stack);
        } else {
            for (j = 0; j < nsf - 1; j++) {
                x[i][j + 1] = x[i + 1][j];
            }
            x[i][0] = 0;
            for (j = 0; j < nsf; j++) {
                x[i][j] = ADD32(x[i][j], MULT16_16(r[j], e[i][0]));
            }
        }
    }

    for (i = 0; i < 3; i++) {
        corr[i] = inner_prod(x[i], target, nsf);
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j <= i; j++) {
            A[i][j] = A[j][i] = inner_prod(x[i], x[j], nsf);
        }
    }

    {
        float C[9];
        signed char *ptr = gain_cdbk;
        int best_cdbk = 0;
        float best_sum = 0;

        C[0] = corr[2];
        C[1] = corr[1];
        C[2] = corr[0];
        C[3] = A[1][2];
        C[4] = A[0][1];
        C[5] = A[0][2];
        C[6] = A[2][2];
        C[7] = A[1][1];
        C[8] = A[0][0];

        C[6] *= .5;
        C[7] *= .5;
        C[8] *= .5;
        for (i = 0; i < gain_cdbk_size; i++) {
            float sum = 0;
            float g0, g1, g2;

            ptr = gain_cdbk + i * 3;
            g0 = ptr[0] + 32;
            g1 = ptr[1] + 32;
            g2 = ptr[2] + 32;

            sum = ADD32(sum, MULT16_16(MULT16_16(g0, 64), C[0]));
            sum = ADD32(sum, MULT16_16(MULT16_16(g1, 64), C[1]));
            sum = ADD32(sum, MULT16_16(MULT16_16(g2, 64), C[2]));
            sum = SUB32(sum, MULT16_16(MULT16_16(g0, g1), C[3]));
            sum = SUB32(sum, MULT16_16(MULT16_16(g2, g1), C[4]));
            sum = SUB32(sum, MULT16_16(MULT16_16(g2, g0), C[5]));
            sum = SUB32(sum, MULT16_16(MULT16_16(g0, g0), C[6]));
            sum = SUB32(sum, MULT16_16(MULT16_16(g1, g1), C[7]));
            sum = SUB32(sum, MULT16_16(MULT16_16(g2, g2), C[8]));

            if (sum > best_sum || i == 0) {
                best_sum = sum;
                best_cdbk = i;
            }
        }
        gain[0] = 0.015625 * gain_cdbk[best_cdbk * 3] + .5;
        gain[1] = 0.015625 * gain_cdbk[best_cdbk * 3 + 1] + .5;
        gain[2] = 0.015625 * gain_cdbk[best_cdbk * 3 + 2] + .5;

        *cdbk_index = best_cdbk;
    }

    for (i = 0; i < nsf; i++) {
        exc[i] = gain[0] * e[2][i] + gain[1] * e[1][i] + gain[2] * e[0][i];
    }

    err = 0;
    for (i = 0; i < nsf; i++) {
        err += (target[i] - gain[2] * x[0][i] - gain[1] * x[1][i] - gain[0] * x[2][i]) *
               (target[i] - gain[2] * x[0][i] - gain[1] * x[1][i] - gain[0] * x[2][i]);
    }
    return err;
}

/* pitch_search_3tap: finds and packs the pitch period and its three-tap gain. */
int pitch_search_3tap(float *target, float *sw, float *ak, float *awk1, float *awk2, float *exc,
                      const void *par, int start, int end, float pitch_coef, int p, int nsf,
                      SpeexBits *bits, char *stack, float *exc2, float *r, int complexity,
                      int cdbk_offset) {
    int i, j;
    int cdbk_index, pitch = 0, best_gain_index = 0;
    float *best_exc;
    int best_pitch = 0;
    float err, best_err = -1;
    int N;
    ltp_params *params;
    int *nbest;
    float *gains;

    N = complexity;
    if (N > 10) {
        N = 10;
    }

    nbest = PUSH(stack, N, int);
    gains = PUSH(stack, N, float);
    params = (ltp_params *)par;

    if (N == 0 || end < start) {
        speex_bits_pack(bits, 0, params->pitch_bits);
        speex_bits_pack(bits, 0, params->gain_bits);
        for (i = 0; i < nsf; i++) {
            exc[i] = 0;
        }
        return start;
    }

    best_exc = PUSH(stack, nsf, float);

    if (N > end - start + 1) {
        N = end - start + 1;
    }
    open_loop_nbest_pitch(sw, start, end, nsf, nbest, gains, N, stack);
    for (i = 0; i < N; i++) {
        pitch = nbest[i];
        for (j = 0; j < nsf; j++) {
            exc[j] = 0;
        }
        err = pitch_gain_search_3tap(target, ak, awk1, awk2, exc, par, pitch, p, nsf, bits, stack,
                                     exc2, r, &cdbk_index, cdbk_offset);
        if (err < best_err || best_err < 0) {
            for (j = 0; j < nsf; j++) {
                best_exc[j] = exc[j];
            }
            best_err = err;
            best_pitch = pitch;
            best_gain_index = cdbk_index;
        }
    }

    speex_bits_pack(bits, best_pitch - start, params->pitch_bits);
    speex_bits_pack(bits, best_gain_index, params->gain_bits);
    for (i = 0; i < nsf; i++) {
        exc[i] = best_exc[i];
    }

    return pitch;
}

/* pitch_unquant_3tap: decodes the pitch period and its gain, and predicts the excitation. */
void pitch_unquant_3tap(float *exc, int start, int end, float pitch_coef, const void *par, int nsf,
                        int *pitch_val, float *gain_val, SpeexBits *bits, char *stack,
                        int count_lost, int subframe_offset, float last_pitch_gain,
                        int cdbk_offset) {
    int i;
    int pitch;
    int gain_index;
    float gain[3];
    signed char *gain_cdbk;
    int gain_cdbk_size;
    ltp_params *params;

    params = (ltp_params *)par;
    gain_cdbk_size = 1 << params->gain_bits;
    gain_cdbk = params->gain_cdbk + 3 * gain_cdbk_size * cdbk_offset;

    pitch = speex_bits_unpack_unsigned(bits, params->pitch_bits);
    pitch += start;
    gain_index = speex_bits_unpack_unsigned(bits, params->gain_bits);
    gain[0] = 0.015625 * gain_cdbk[gain_index * 3] + .5;
    gain[1] = 0.015625 * gain_cdbk[gain_index * 3 + 1] + .5;
    gain[2] = 0.015625 * gain_cdbk[gain_index * 3 + 2] + .5;

    if (count_lost && pitch > subframe_offset) {
        float gain_sum;
        float tmp = count_lost < 4 ? last_pitch_gain : 0.4 * last_pitch_gain;

        if (tmp > .95) {
            tmp = .95;
        }
        gain_sum = gain_3tap_to_1tap(gain);
        if (gain_sum > tmp) {
            float fact = tmp / gain_sum;

            for (i = 0; i < 3; i++) {
                gain[i] *= fact;
            }
        }
    }

    *pitch_val = pitch;
    gain_val[0] = gain[0];
    gain_val[1] = gain[1];
    gain_val[2] = gain[2];

    {
        float *e[3];
        float *tmp2;

        tmp2 = PUSH(stack, 3 * nsf, float);
        e[0] = tmp2;
        e[1] = tmp2 + nsf;
        e[2] = tmp2 + 2 * nsf;

        for (i = 0; i < 3; i++) {
            int j;
            int pp = pitch + 1 - i;
            int tmp1, tmp3;

            tmp1 = nsf;
            if (tmp1 > pp) {
                tmp1 = pp;
            }
            for (j = 0; j < tmp1; j++) {
                e[i][j] = exc[j - pp];
            }
            tmp3 = nsf;
            if (tmp3 > pp + pitch) {
                tmp3 = pp + pitch;
            }
            for (j = tmp1; j < tmp3; j++) {
                e[i][j] = exc[j - pp - pitch];
            }
            for (j = tmp3; j < nsf; j++) {
                e[i][j] = 0;
            }
        }
        for (i = 0; i < nsf; i++) {
            exc[i] = gain[0] * e[2][i] + gain[1] * e[1][i] + gain[2] * e[0][i];
        }
    }
}

/* forced_pitch_quant: predicts with a fixed pitch period and gain. */
int forced_pitch_quant(float *target, float *sw, float *ak, float *awk1, float *awk2, float *exc,
                       const void *par, int start, int end, float pitch_coef, int p, int nsf,
                       SpeexBits *bits, char *stack, float *exc2, float *r, int complexity,
                       int cdbk_offset) {
    int i;
    float coef = pitch_coef;

    if (coef > .99) {
        coef = .99;
    }
    for (i = 0; i < nsf; i++) {
        exc[i] = exc[i - start] * coef;
    }
    return start;
}

/* forced_pitch_unquant: the decoder's side of forced_pitch_quant. */
void forced_pitch_unquant(float *exc, int start, int end, float pitch_coef, const void *par,
                          int nsf, int *pitch_val, float *gain_val, SpeexBits *bits, char *stack,
                          int count_lost, int subframe_offset, float last_pitch_gain,
                          int cdbk_offset) {
    int i;
    float coef = pitch_coef;

    if (coef > .99) {
        coef = .99;
    }
    for (i = 0; i < nsf; i++) {
        exc[i] = exc[i - start] * coef;
    }
    *pitch_val = start;
    gain_val[0] = gain_val[2] = 0;
    gain_val[1] = pitch_coef;
}
