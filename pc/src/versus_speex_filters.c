/* versus_speex_filters.c -- filter routines of the Speex codec library */
#include <math.h>
#include "versus_speex_filters.h"
#include "versus_speex_stack.h"

/* bw_lpc: widens the bandwidth of a predictor by gamma. */
void bw_lpc(float gamma, const float *lpc_in, float *lpc_out, int order) {
    int i;
    float tmp = 1;

    for (i = 0; i < order + 1; i++) {
        lpc_out[i] = tmp * lpc_in[i];
        tmp *= gamma;
    }
}

/* signal_mul: scales a signal. */
void signal_mul(const float *x, float *y, float scale, int len) {
    int i;

    for (i = 0; i < len; i++) {
        y[i] = scale * x[i];
    }
}

/* signal_div: divides a signal. */
void signal_div(const float *x, float *y, float scale, int len) {
    int i;
    float scale_1 = 1 / scale;

    for (i = 0; i < len; i++) {
        y[i] = scale_1 * x[i];
    }
}

/* compute_rms: root mean square of a signal, never zero. */
float compute_rms(const float *x, int len) {
    int i;
    float sum = 0;

    for (i = 0; i < len; i++) {
        sum += x[i] * x[i];
    }
    return sqrt(.1 + sum / len);
}

/* filter_mem2: pole-zero filter with its memory. */
void filter_mem2(const float *x, const float *num, const float *den, float *y, int N, int ord,
                 float *mem) {
    int i, j;
    float xi, yi;

    for (i = 0; i < N; i++) {
        xi = x[i];
        y[i] = num[0] * xi + mem[0];
        yi = y[i];
        for (j = 0; j < ord - 1; j++) {
            mem[j] = mem[j + 1] + num[j + 1] * xi - den[j + 1] * yi;
        }
        mem[ord - 1] = num[ord] * xi - den[ord] * yi;
    }
}

/* iir_mem2: all-pole filter with its memory. */
void iir_mem2(const float *x, const float *den, float *y, int N, int ord, float *mem) {
    int i, j;

    for (i = 0; i < N; i++) {
        y[i] = x[i] + mem[0];
        for (j = 0; j < ord - 1; j++) {
            mem[j] = mem[j + 1] - den[j + 1] * y[i];
        }
        mem[ord - 1] = -den[ord] * y[i];
    }
}

/* fir_mem2: all-zero filter with its memory. */
void fir_mem2(const float *x, const float *num, float *y, int N, int ord, float *mem) {
    int i, j;
    float xi;

    for (i = 0; i < N; i++) {
        xi = x[i];
        y[i] = num[0] * xi + mem[0];
        for (j = 0; j < ord - 1; j++) {
            mem[j] = mem[j + 1] + num[j + 1] * xi;
        }
        mem[ord - 1] = num[ord] * xi;
    }
}

/* syn_percep_zero: synthesis and perceptual weighting from a zero state. */
void syn_percep_zero(const float *xx, const float *ak, const float *awk1, const float *awk2,
                     float *y, int N, int ord, char *stack) {
    int i;
    float *mem = PUSH(stack, ord, float);

    for (i = 0; i < ord; i++) {
        mem[i] = 0;
    }
    iir_mem2(xx, ak, y, N, ord, mem);
    for (i = 0; i < ord; i++) {
        mem[i] = 0;
    }
    filter_mem2(y, awk1, awk2, y, N, ord, mem);
}

/* residue_percep_zero: the inverse of syn_percep_zero. */
void residue_percep_zero(const float *xx, const float *ak, const float *awk1, const float *awk2,
                         float *y, int N, int ord, char *stack) {
    int i;
    float *mem = PUSH(stack, ord, float);

    for (i = 0; i < ord; i++) {
        mem[i] = 0;
    }
    filter_mem2(xx, ak, awk1, y, N, ord, mem);
    for (i = 0; i < ord; i++) {
        mem[i] = 0;
    }
    fir_mem2(y, awk2, y, N, ord, mem);
}

/* qmf_decomp: splits a signal into its low and high bands. */
void qmf_decomp(const float *xx, const float *aa, float *y1, float *y2, int N, int M, float *mem,
                char *stack) {
    int i, j, k, M2;
    float *a;
    float *x;
    float *x2;

    a = PUSH(stack, M, float);
    x = PUSH(stack, N + M - 1, float);
    x2 = x + M - 1;
    M2 = M >> 1;
    for (i = 0; i < M; i++) {
        a[M - i - 1] = aa[i];
    }
    for (i = 0; i < M - 1; i++) {
        x[i] = mem[M - i - 2];
    }
    for (i = 0; i < N; i++) {
        x[M + i - 1] = (xx[i]);
    }
    for (i = 0, k = 0; i < N; i += 2, k++) {
        y1[k] = 0;
        y2[k] = 0;
        for (j = 0; j < M2; j++) {
            y1[k] += a[j] * (x[i + j] + x2[i - j]);
            y2[k] -= a[j] * (x[i + j] - x2[i - j]);
            j++;
            y1[k] += a[j] * (x[i + j] + x2[i - j]);
            y2[k] += a[j] * (x[i + j] - x2[i - j]);
        }
    }
    for (i = 0; i < M - 1; i++) {
        mem[i] = xx[N - i - 1];
    }
}

/* fir_mem_up: doubles the sampling rate with a FIR filter. */
void fir_mem_up(const float *x, const float *a, float *y, int N, int M, float *mem, char *stack) {
    int i, j;
    float *xx;

    xx = PUSH(stack, M + N - 1, float);

    for (i = 0; i < N / 2; i++) {
        xx[2 * i] = x[N / 2 - 1 - i];
    }
    for (i = 0; i < M - 1; i += 2) {
        xx[N + i] = mem[i + 1];
    }
    for (i = 0; i < N; i += 4) {
        float y0, y1, y2, y3;
        float x0;

        y0 = y1 = y2 = y3 = 0;
        x0 = xx[N - 4 - i];
        for (j = 0; j < M; j += 4) {
            float x1;
            float a0, a1;

            a0 = a[j];
            a1 = a[j + 1];
            x1 = xx[N - 2 + j - i];

            y0 += a0 * x1;
            y1 += a1 * x1;
            y2 += a0 * x0;
            y3 += a1 * x0;

            a0 = a[j + 2];
            a1 = a[j + 3];
            x0 = xx[N + j - i];

            y0 += a0 * x0;
            y1 += a1 * x0;
            y2 += a0 * x1;
            y3 += a1 * x1;
        }
        y[i] = y0;
        y[i + 1] = y1;
        y[i + 2] = y2;
        y[i + 3] = y3;
    }
    for (i = 0; i < M - 1; i += 2) {
        mem[i + 1] = xx[i];
    }
}

/* comb_filter_mem_init: a filter without history. */
void comb_filter_mem_init(CombFilterMem *mem)
{
    mem->last_pitch = 0;
    mem->last_pitch_gain[0] = mem->last_pitch_gain[1] = mem->last_pitch_gain[2] = 0;
    mem->smooth_gain = 1;
}
