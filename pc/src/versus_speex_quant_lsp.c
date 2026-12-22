/* versus_speex_quant_lsp.c -- vector quantisation of line spectral pairs (Speex 1.1.6)

   Speex is an open source library: Copyright (C) 2002 Jean-Marc Valin, BSD licence. The names
   are the library's own. */
#include "versus_speex.h"
#include "versus_speex_arch.h"

#define M_PI 3.14159265358979323846

#define NB_CDBK_SIZE 64
#define NB_CDBK_SIZE_LOW1 64
#define NB_CDBK_SIZE_LOW2 64
#define NB_CDBK_SIZE_HIGH1 64
#define NB_CDBK_SIZE_HIGH2 64

/* Codebooks, bound to the retail tables. */
extern const signed char cdbk_nb[];
extern const signed char cdbk_nb_low1[];
extern const signed char cdbk_nb_low2[];
extern const signed char cdbk_nb_high1[];
extern const signed char cdbk_nb_high2[];
extern const signed char high_lsp_cdbk[];
extern const signed char high_lsp_cdbk2[];

#define LSP_LINEAR(i) (.25 * (i) + .25)
#define LSP_LINEAR_HIGH(i) (.3125 * (i) + .75)
#define LSP_SCALE 256.
#define LSP_DIV_256(x) (0.0039062 * (x))
#define LSP_DIV_512(x) (0.0019531 * (x))
#define LSP_DIV_1024(x) (0.00097656 * (x))

/* compute_quant_weights: weight each pair by its distance to the nearest neighbour. */
static void compute_quant_weights(spx_lsp_t *qlsp, spx_word16_t *quant_weight, int order) {
    int i;
    float tmp1, tmp2;

    for (i = 0; i < order; i++) {
        if (i == 0) {
            tmp1 = qlsp[i];
        } else {
            tmp1 = qlsp[i] - qlsp[i - 1];
        }
        if (i == order - 1) {
            tmp2 = M_PI - qlsp[i];
        } else {
            tmp2 = qlsp[i + 1] - qlsp[i];
        }
        if (tmp2 < tmp1) {
            tmp1 = tmp2;
        }
        quant_weight[i] = 10 / (.04 + tmp1);
    }
}

/* lsp_quant: find the closest codebook vector and leave the residual in x. */
static int lsp_quant(spx_word16_t *x, const signed char *cdbk, int nbVec, int nbDim) {
    int i, j;
    spx_word32_t dist;
    spx_word16_t tmp;
    spx_word32_t best_dist = 0;
    int best_id = 0;
    const signed char *ptr = cdbk;

    for (i = 0; i < nbVec; i++) {
        dist = 0;
        for (j = 0; j < nbDim; j++) {
            tmp = SUB16(x[j], SHL16((spx_word16_t)*ptr++, 5));
            dist = MAC16_16(dist, tmp, tmp);
        }
        if (dist < best_dist || i == 0) {
            best_dist = dist;
            best_id = i;
        }
    }

    for (j = 0; j < nbDim; j++) {
        x[j] = SUB16(x[j], SHL16((spx_word16_t)cdbk[best_id * nbDim + j], 5));
    }

    return best_id;
}

/* lsp_weight_quant: the same search with a weight for each dimension. */
static int lsp_weight_quant(spx_word16_t *x, spx_word16_t *weight, const signed char *cdbk,
                            int nbVec, int nbDim) {
    int i, j;
    spx_word32_t dist;
    spx_word16_t tmp;
    spx_word32_t best_dist = 0;
    int best_id = 0;
    const signed char *ptr = cdbk;

    for (i = 0; i < nbVec; i++) {
        dist = 0;
        for (j = 0; j < nbDim; j++) {
            tmp = SUB16(x[j], SHL16((spx_word16_t)*ptr++, 5));
            dist = MAC16_32_Q15(dist, weight[j], MULT16_16(tmp, tmp));
        }
        if (dist < best_dist || i == 0) {
            best_dist = dist;
            best_id = i;
        }
    }

    for (j = 0; j < nbDim; j++) {
        x[j] = SUB16(x[j], SHL16((spx_word16_t)cdbk[best_id * nbDim + j], 5));
    }

    return best_id;
}

/* lsp_quant_nb: quantise narrowband pairs in five stages of six bits. */
void lsp_quant_nb(spx_lsp_t *lsp, spx_lsp_t *qlsp, int order, SpeexBits *bits) {
    int i;
    int id;
    spx_word16_t quant_weight[10];

    for (i = 0; i < order; i++) {
        qlsp[i] = lsp[i];
    }

    compute_quant_weights(qlsp, quant_weight, order);

    for (i = 0; i < order; i++) {
        qlsp[i] = SUB16(qlsp[i], LSP_LINEAR(i));
    }

    for (i = 0; i < order; i++) {
        qlsp[i] = LSP_SCALE * qlsp[i];
    }

    id = lsp_quant(qlsp, cdbk_nb, NB_CDBK_SIZE, order);
    speex_bits_pack(bits, id, 6);

    for (i = 0; i < order; i++) {
        qlsp[i] *= 2;
    }

    id = lsp_weight_quant(qlsp, quant_weight, cdbk_nb_low1, NB_CDBK_SIZE_LOW1, 5);
    speex_bits_pack(bits, id, 6);

    for (i = 0; i < 5; i++) {
        qlsp[i] *= 2;
    }

    id = lsp_weight_quant(qlsp, quant_weight, cdbk_nb_low2, NB_CDBK_SIZE_LOW2, 5);
    speex_bits_pack(bits, id, 6);

    id = lsp_weight_quant(qlsp + 5, quant_weight + 5, cdbk_nb_high1, NB_CDBK_SIZE_HIGH1, 5);
    speex_bits_pack(bits, id, 6);

    for (i = 5; i < 10; i++) {
        qlsp[i] *= 2;
    }

    id = lsp_weight_quant(qlsp + 5, quant_weight + 5, cdbk_nb_high2, NB_CDBK_SIZE_HIGH2, 5);
    speex_bits_pack(bits, id, 6);

    for (i = 0; i < order; i++) {
        qlsp[i] = qlsp[i] * 0.00097656;
    }

    for (i = 0; i < order; i++) {
        qlsp[i] = lsp[i] - qlsp[i];
    }
}

/* lsp_unquant_nb: rebuild narrowband pairs from the five codebook indices. */
void lsp_unquant_nb(spx_lsp_t *lsp, int order, SpeexBits *bits) {
    int i, id;

    for (i = 0; i < order; i++) {
        lsp[i] = LSP_LINEAR(i);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 10; i++) {
        lsp[i] += LSP_DIV_256(cdbk_nb[id * 10 + i]);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++) {
        lsp[i] += LSP_DIV_512(cdbk_nb_low1[id * 5 + i]);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++) {
        lsp[i] += LSP_DIV_1024(cdbk_nb_low2[id * 5 + i]);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++) {
        lsp[i + 5] += LSP_DIV_512(cdbk_nb_high1[id * 5 + i]);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++) {
        lsp[i + 5] += LSP_DIV_1024(cdbk_nb_high2[id * 5 + i]);
    }
}

/* lsp_quant_lbr: quantise narrowband pairs in three stages, for the low bit rates. */
void lsp_quant_lbr(spx_lsp_t *lsp, spx_lsp_t *qlsp, int order, SpeexBits *bits) {
    int i;
    int id;
    spx_word16_t quant_weight[10];

    for (i = 0; i < order; i++) {
        qlsp[i] = lsp[i];
    }

    compute_quant_weights(qlsp, quant_weight, order);

    for (i = 0; i < order; i++) {
        qlsp[i] = SUB16(qlsp[i], LSP_LINEAR(i));
    }

    for (i = 0; i < order; i++) {
        qlsp[i] = qlsp[i] * LSP_SCALE;
    }

    id = lsp_quant(qlsp, cdbk_nb, NB_CDBK_SIZE, order);
    speex_bits_pack(bits, id, 6);

    for (i = 0; i < order; i++) {
        qlsp[i] *= 2;
    }

    id = lsp_weight_quant(qlsp, quant_weight, cdbk_nb_low1, NB_CDBK_SIZE_LOW1, 5);
    speex_bits_pack(bits, id, 6);

    id = lsp_weight_quant(qlsp + 5, quant_weight + 5, cdbk_nb_high1, NB_CDBK_SIZE_HIGH1, 5);
    speex_bits_pack(bits, id, 6);

    for (i = 0; i < order; i++) {
        qlsp[i] = qlsp[i] * 0.0019531;
    }

    for (i = 0; i < order; i++) {
        qlsp[i] = lsp[i] - qlsp[i];
    }
}

/* lsp_unquant_lbr: rebuild narrowband pairs from the three codebook indices. */
void lsp_unquant_lbr(spx_lsp_t *lsp, int order, SpeexBits *bits) {
    int i, id;

    for (i = 0; i < order; i++) {
        lsp[i] = LSP_LINEAR(i);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 10; i++) {
        lsp[i] += LSP_DIV_256(cdbk_nb[id * 10 + i]);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++) {
        lsp[i] += LSP_DIV_512(cdbk_nb_low1[id * 5 + i]);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < 5; i++) {
        lsp[i + 5] += LSP_DIV_512(cdbk_nb_high1[id * 5 + i]);
    }
}

/* lsp_quant_high: quantise the pairs of the high band in two stages of six bits. */
void lsp_quant_high(spx_lsp_t *lsp, spx_lsp_t *qlsp, int order, SpeexBits *bits) {
    int i;
    int id;
    spx_word16_t quant_weight[10];

    for (i = 0; i < order; i++) {
        qlsp[i] = lsp[i];
    }

    compute_quant_weights(qlsp, quant_weight, order);

    for (i = 0; i < order; i++) {
        qlsp[i] = SUB16(qlsp[i], LSP_LINEAR_HIGH(i));
    }

    for (i = 0; i < order; i++) {
        qlsp[i] = qlsp[i] * LSP_SCALE;
    }

    id = lsp_quant(qlsp, high_lsp_cdbk, 64, order);
    speex_bits_pack(bits, id, 6);

    for (i = 0; i < order; i++) {
        qlsp[i] *= 2;
    }

    id = lsp_weight_quant(qlsp, quant_weight, high_lsp_cdbk2, 64, order);
    speex_bits_pack(bits, id, 6);

    for (i = 0; i < order; i++) {
        qlsp[i] = qlsp[i] * 0.0019531;
    }

    for (i = 0; i < order; i++) {
        qlsp[i] = lsp[i] - qlsp[i];
    }
}

/* lsp_unquant_high: rebuild the pairs of the high band. */
void lsp_unquant_high(spx_lsp_t *lsp, int order, SpeexBits *bits) {
    int i, id;

    for (i = 0; i < order; i++) {
        lsp[i] = LSP_LINEAR_HIGH(i);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < order; i++) {
        lsp[i] += LSP_DIV_256(high_lsp_cdbk[id * order + i]);
    }

    id = speex_bits_unpack_unsigned(bits, 6);
    for (i = 0; i < order; i++) {
        lsp[i] += LSP_DIV_512(high_lsp_cdbk2[id * order + i]);
    }
}
