/* versus_speex_lsp.c -- line spectral pairs of the Speex codec library */
#include <math.h>
#include "versus_speex_stack.h"

#define LSP_SCALING 1.0

#define M_PI 3.14159265358979323846
#define M_PI_2 1.5707963268

#define C1 0.9999932946
#define C2 (-0.4999124376)
#define C3 0.0414877472
#define C4 (-0.0012712095)

#define SIGN_CHANGE(a, b) (((a) * (b)) < 0.0)

/* spx_cos: polynomial approximation of the cosine over 0 to pi. */
float spx_cos(float x) {
    if (x < M_PI_2) {
        x *= x;
        return C1 + x * (C2 + x * (C3 + C4 * x));
    } else {
        x = M_PI - x;
        x *= x;
        return -(C1 + x * (C2 + x * (C3 + C4 * x)));
    }
}

/* cheb_poly_eva: evaluates a series of Chebyshev polynomials. */
static float cheb_poly_eva(float *coef, float x, int m, char *stack) {
    int i;
    float *T, sum;
    int m2 = m >> 1;

    T = PUSH(stack, m2 + 1, float);

    T[0] = 1;
    T[1] = x;
    sum = coef[m2] + coef[m2 - 1] * x;
    x *= 2;
    for (i = 2; i <= m2; i++) {
        T[i] = x * T[i - 1] - T[i - 2];
        sum += coef[m2 - i] * T[i];
    }
    return sum;
}

/* lpc_to_lsp: finds the line spectral frequencies of a predictor, returns how many. */
int lpc_to_lsp(float *a, int lpcrdr, float *freq, int nb, float delta, char *stack) {
    float psuml, psumr, psumm, temp_xr, xl, xr, xm = 0;
    float temp_psumr;
    int i, j, m, flag, k;
    float *Q;
    float *P;
    float *px;
    float *qx;
    float *p;
    float *q;
    float *pt;
    int roots = 0;

    flag = 1;
    m = lpcrdr / 2;

    Q = PUSH(stack, m + 1, float);
    P = PUSH(stack, m + 1, float);
    px = P;
    qx = Q;
    p = px;
    q = qx;
    *px++ = 1.0;
    *qx++ = 1.0;
    for (i = 1; i <= m; i++) {
        float first = a[i];
        float last = a[lpcrdr + 1 - i];

        *px++ = (first + last) - *p++;
        *qx++ = (a[i] - a[lpcrdr + 1 - i]) + *q++;
    }
    px = P;
    qx = Q;
    for (i = 0; i < m; i++) {
        *px = 2 * *px;
        *qx = 2 * *qx;
        px++;
        qx++;
    }
    px = P;
    qx = Q;
    xr = 0;
    xl = 1.0;

    for (j = 0; j < lpcrdr; j++) {
        if (j & 1) {
            pt = qx;
        } else {
            pt = px;
        }
        psuml = cheb_poly_eva(pt, xl, lpcrdr, stack);
        flag = 1;
        while (flag && (xr >= -1.0)) {
            float dd;

            dd = delta * (1 - .9 * xl * xl);
            if (fabs(psuml) < .2) {
                dd *= .5;
            }
            xr = xl - dd;
            psumr = cheb_poly_eva(pt, xr, lpcrdr, stack);
            temp_psumr = psumr;
            temp_xr = xr;
            if (SIGN_CHANGE(psumr, psuml)) {
                roots++;
                psumm = psuml;
                for (k = 0; k <= nb; k++) {
                    xm = .5 * (xl + xr);
                    psumm = cheb_poly_eva(pt, xm, lpcrdr, stack);
                    if (!SIGN_CHANGE(psumm, psuml)) {
                        psuml = psumm;
                        xl = xm;
                    } else {
                        psumr = psumm;
                        xr = xm;
                    }
                }
                freq[j] = acos(xm);
                xl = xm;
                flag = 0;
            } else {
                psuml = temp_psumr;
                xl = temp_xr;
            }
        }
    }
    return roots;
}

/* lsp_to_lpc: rebuilds the predictor from its line spectral frequencies. */
void lsp_to_lpc(float *freq, float *ak, int lpcrdr, char *stack) {
    int i, j;
    float xout1, xout2, xin1, xin2;
    float *pw, *n1, *n2, *n3, *n4 = 0;
    float *Wp;
    float *x_freq;
    int m = lpcrdr >> 1;

    Wp = PUSH(stack, 4 * m + 2, float);
    pw = Wp;
    for (i = 0; i <= 4 * m + 1; i++) {
        *pw++ = 0.0;
    }
    pw = Wp;
    xin1 = 1.0;
    xin2 = 1.0;
    x_freq = PUSH(stack, lpcrdr, float);
    for (i = 0; i < lpcrdr; i++) {
        x_freq[i] = spx_cos(freq[i]);
    }

    for (j = 0; j <= lpcrdr; j++) {
        int i2 = 0;

        for (i = 0; i < m; i++, i2 += 2) {
            n1 = pw + (i * 4);
            n2 = n1 + 1;
            n3 = n2 + 1;
            n4 = n3 + 1;
            xout1 = xin1 - 2.f * x_freq[i2] * *n1 + *n2;
            xout2 = xin2 - 2.f * x_freq[i2 + 1] * *n3 + *n4;
            *n2 = *n1;
            *n4 = *n3;
            *n1 = xin1;
            *n3 = xin2;
            xin1 = xout1;
            xin2 = xout2;
        }
        xout1 = xin1 + *(n4 + 1);
        xout2 = xin2 - *(n4 + 2);
        ak[j] = (xout1 + xout2) * 0.5f;
        *(n4 + 1) = xin1;
        *(n4 + 2) = xin2;

        xin1 = 0.0;
        xin2 = 0.0;
    }
}

/* lsp_enforce_margin: keeps the line spectral frequencies apart. */
void lsp_enforce_margin(float *lsp, int len, float margin) {
    int i;

    if (lsp[0] < LSP_SCALING * margin) {
        lsp[0] = margin;
    }
    if (lsp[len - 1] > M_PI - LSP_SCALING * margin) {
        lsp[len - 1] = M_PI - LSP_SCALING * margin;
    }
    for (i = 1; i < len - 1; i++) {
        if (lsp[i] < lsp[i - 1] + LSP_SCALING * margin) {
            lsp[i] = lsp[i - 1] + LSP_SCALING * margin;
        }
        if (lsp[i] > lsp[i + 1] - LSP_SCALING * margin) {
            lsp[i] = .5 * (lsp[i] + lsp[i + 1] - LSP_SCALING * margin);
        }
    }
}

/* lsp_interpolate: line spectral frequencies of one sub-frame between two frames. */
void lsp_interpolate(float *old_lsp, float *new_lsp, float *interp_lsp, int len, int subframe,
                     int nb_subframes) {
    int i;
    float tmp = (1.0f + subframe) / nb_subframes;

    for (i = 0; i < len; i++) {
        interp_lsp[i] = (1 - tmp) * old_lsp[i] + tmp * new_lsp[i];
    }
}
