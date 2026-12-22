/* versus_speex_cb_search.c -- innovation codebook decoding of the Speex codec library */
#include "versus_speex_bits.h"
#include "versus_speex_filters.h"
#include "versus_speex_stack.h"

/* Shape codebook of one sub-mode. */
typedef struct split_cb_params {
    int subvect_size;
    int nb_subvect;
    signed char *shape_cb;
    int shape_bits;
    int have_sign;
} split_cb_params;

void speex_rand_vec(float std, float *data, int len);

/* split_cb_shape_sign_unquant: adds the coded codebook vectors to the excitation. */
void split_cb_shape_sign_unquant(float *exc, void *par, int nsf, SpeexBits *bits, char *stack) {
    int i, j;
    int *ind, *signs;
    signed char *shape_cb;
    int subvect_size, nb_subvect;
    split_cb_params *params;
    int have_sign;

    params = (split_cb_params *)par;
    subvect_size = params->subvect_size;
    nb_subvect = params->nb_subvect;
    shape_cb = params->shape_cb;
    have_sign = params->have_sign;

    ind = PUSH(stack, nb_subvect, int);
    signs = PUSH(stack, nb_subvect, int);

    for (i = 0; i < nb_subvect; i++) {
        if (have_sign) {
            signs[i] = speex_bits_unpack_unsigned(bits, 1);
        } else {
            signs[i] = 0;
        }
        ind[i] = speex_bits_unpack_unsigned(bits, params->shape_bits);
    }
    for (i = 0; i < nb_subvect; i++) {
        float s = 1.0;

        if (signs[i]) {
            s = -1.0;
        }
        for (j = 0; j < subvect_size; j++) {
            exc[subvect_size * i + j] += s * 0.03125 * shape_cb[ind[i] * subvect_size + j];
        }
    }
}

/* noise_codebook_quant: takes the weighted residue itself as the innovation. */
void noise_codebook_quant(float *target, float *ak, float *awk1, float *awk2, const void *par,
                          int p, int nsf, float *exc, float *r, SpeexBits *bits, char *stack,
                          int complexity) {
    int i;
    float *tmp = PUSH(stack, nsf, float);

    residue_percep_zero(target, ak, awk1, awk2, tmp, nsf, p, stack);
    for (i = 0; i < nsf; i++) {
        exc[i] += tmp[i];
    }
    for (i = 0; i < nsf; i++) {
        target[i] = 0;
    }
}

/* noise_codebook_unquant: decodes the innovation as white noise. */
void noise_codebook_unquant(float *exc, void *par, int nsf, SpeexBits *bits, char *stack) {
    speex_rand_vec(1, exc, nsf);
}
