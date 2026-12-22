/* versus_speex_lpc.c -- linear prediction analysis of the Speex codec library */
#include "versus_speex_arith.h"

/* _spx_lpc: Levinson-Durbin recursion, returns the residual energy. */
float _spx_lpc(float *lpc, const float *ac, int p) {
    int i, j;
    float r;
    float error = ac[0];

    if (ac[0] == 0) {
        for (i = 0; i < p; i++) {
            lpc[i] = 0;
        }
        return 0;
    }

    for (i = 0; i < p; i++) {
        r = -ac[i + 1];
        for (j = 0; j < i; j++) {
            r -= MULT16_16(lpc[j], ac[i - j]);
        }
        r /= error + .003 * ac[0];

        lpc[i] = r;
        for (j = 0; j < i >> 1; j++) {
            float tmp = lpc[j];

            lpc[j] += MULT16_16(r, lpc[i - 1 - j]);
            lpc[i - 1 - j] += MULT16_16(r, tmp);
        }
        if (i & 1) {
            lpc[j] += MULT16_16(lpc[j], r);
        }
        error -= MULT16_16(r, MULT16_16(error, r));
    }
    return error;
}

/* _spx_autocorr: autocorrelation of a windowed signal. */
void _spx_autocorr(const float *x, float *ac, int lag, int n) {
    float d;
    int i;

    while (lag--) {
        for (i = lag, d = 0; i < n; i++) {
            d += x[i] * x[i - lag];
        }
        ac[lag] = d;
    }
    ac[0] += 10;
}
