/* versus_speex_tables.h -- codebooks and quantisation tables of the Speex library */
#ifndef VERSUS_SPEEX_TABLES_H
#define VERSUS_SPEEX_TABLES_H

/* split_cb_params: the shape codebook of one sub-mode. */
typedef struct split_cb_params {
    int subvect_size;
    int nb_subvect;
    const signed char *shape_cb;
    int shape_bits;
    int have_sign;
} split_cb_params;

/* Tables, bound to the retail data. */
extern const float exc_gain_quant_scal3[8];
extern const float exc_gain_quant_scal1[2];
extern const float vbr_nb_thresh[9][11];
extern const float exc_gain_quant_scal3_bound[7];
extern const float exc_gain_quant_scal1_bound[1];

/* Codebooks, bound to the retail tables. */
extern const signed char cdbk_nb[];
extern const signed char cdbk_nb_low1[];
extern const signed char cdbk_nb_low2[];
extern const signed char cdbk_nb_high1[];
extern const signed char cdbk_nb_high2[];
extern const signed char high_lsp_cdbk[];
extern const signed char high_lsp_cdbk2[];

#endif
