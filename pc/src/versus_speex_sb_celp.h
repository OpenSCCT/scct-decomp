/* versus_speex_sb_celp.h -- the state of the Speex 1.1.6 sub-band codec and the routines it calls */
#ifndef VERSUS_SPEEX_SB_CELP_H
#define VERSUS_SPEEX_SB_CELP_H

#include "versus_speex.h"

/* Requests of the encoder and decoder control functions. */
#define SPEEX_GET_FRAME_SIZE 3
#define SPEEX_SET_QUALITY 4
#define SPEEX_GET_LOW_MODE 9
#define SPEEX_SET_HIGH_MODE 10
#define SPEEX_GET_BITRATE 19
#define SPEEX_GET_SAMPLING_RATE 25
#define SPEEX_GET_RELATIVE_QUALITY 29
#define SPEEX_GET_PI_GAIN 100
#define SPEEX_GET_EXC 101
#define SPEEX_GET_INNOV 102
#define SPEEX_GET_DTX_STATUS 103

#define LPC_SCALING 1.f
#define SIG_SCALING 1.f
#define GAMMA_SCALING 1.f

#define QMF_ORDER 64
#define LSP_MARGIN .05f
#define LSP_DELTA1 .2f
#define LSP_DELTA2 .05f

/* The two halves of the quadrature mirror filter. */
extern const float h0[QMF_ORDER];
extern const float h1[QMF_ORDER];

/* SBEncState: the encoder of the upper band. Everything it points at lies behind it. */
typedef struct SBEncState {
    const SpeexMode *mode;
    void *st_low;
    int full_frame_size;
    int frame_size;
    int subframeSize;
    int nbSubframes;
    int windowSize;
    int lpcSize;
    int bufSize;
    int first;
    float lag_factor;
    float lpc_floor;
    spx_word16_t gamma1;
    spx_word16_t gamma2;
    char *stack;
    spx_sig_t *x0d;
    spx_sig_t *x1d;
    spx_sig_t *high;
    spx_sig_t *y0;
    spx_sig_t *y1;
    spx_word16_t *h0_mem;
    spx_word32_t *h1_mem;
    spx_word32_t *g0_mem;
    spx_word32_t *g1_mem;
    spx_sig_t *excBuf;
    spx_sig_t *exc;
    spx_sig_t *buf;
    spx_sig_t *res;
    spx_sig_t *sw;
    spx_sig_t *target;
    float *window;
    float *lagWindow;
    spx_word16_t *autocorr;
    spx_coef_t *lpc;
    spx_lsp_t *lsp;
    spx_lsp_t *qlsp;
    spx_lsp_t *old_lsp;
    spx_lsp_t *old_qlsp;
    spx_lsp_t *interp_lsp;
    spx_lsp_t *interp_qlsp;
    spx_coef_t *interp_lpc;
    spx_coef_t *interp_qlpc;
    spx_coef_t *bw_lpc1;
    spx_coef_t *bw_lpc2;
    spx_mem_t *mem_sp;
    spx_mem_t *mem_sp2;
    spx_mem_t *mem_sw;
    spx_word32_t *pi_gain;
    float vbr_quality;
    int vbr_enabled;
    int abr_enabled;
    float abr_drift;
    float abr_drift2;
    float abr_count;
    int vad_enabled;
    float relative_quality;
    int encode_submode;
    const SpeexSubmode *const *submodes;
    int submodeID;
    int submodeSelect;
    int complexity;
    int sampling_rate;
} SBEncState;

/* SBDecState: the decoder of the upper band. */
typedef struct SBDecState {
    const SpeexMode *mode;
    void *st_low;
    int full_frame_size;
    int frame_size;
    int subframeSize;
    int nbSubframes;
    int lpcSize;
    int first;
    int sampling_rate;
    int lpc_enh_enabled;
    char *stack;
    spx_sig_t *x0d;
    spx_sig_t *x1d;
    spx_sig_t *high;
    spx_sig_t *y0;
    spx_sig_t *y1;
    spx_word32_t *g0_mem;
    spx_word32_t *g1_mem;
    spx_sig_t *exc;
    spx_lsp_t *qlsp;
    spx_lsp_t *old_qlsp;
    spx_lsp_t *interp_qlsp;
    spx_coef_t *interp_qlpc;
    spx_mem_t *mem_sp;
    spx_word32_t *pi_gain;
    int encode_submode;
    const SpeexSubmode *const *submodes;
    int submodeID;
} SBDecState;

/* speex.c */
void *speex_encoder_init(const SpeexMode *mode);
void *speex_decoder_init(const SpeexMode *mode);
void speex_encoder_destroy(void *state);
void speex_decoder_destroy(void *state);
int speex_encode_native(void *state, spx_word16_t *in, SpeexBits *bits);
int speex_decode_native(void *state, SpeexBits *bits, spx_word16_t *out);
int speex_encoder_ctl(void *state, int request, void *ptr);
int speex_decoder_ctl(void *state, int request, void *ptr);

/* misc.c */
void speex_move(void *dest, void *src, int n);

/* bits.c */
int speex_bits_remaining(SpeexBits *bits);

/* filters.c */
void bw_lpc(spx_word16_t gamma, const spx_coef_t *lpc_in, spx_coef_t *lpc_out, int order);
void signal_mul(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len);
void signal_div(const spx_sig_t *x, spx_sig_t *y, spx_word32_t scale, int len);
float compute_rms(const spx_sig_t *x, int len);
void filter_mem2(const spx_sig_t *x, const spx_coef_t *num, const spx_coef_t *den, spx_sig_t *y,
                 int N, int ord, spx_mem_t *mem);
void iir_mem2(const spx_sig_t *x, const spx_coef_t *den, spx_sig_t *y, int N, int ord,
              spx_mem_t *mem);
void fir_mem2(const spx_sig_t *x, const spx_coef_t *num, spx_sig_t *y, int N, int ord,
              spx_mem_t *mem);
void syn_percep_zero(const spx_sig_t *xx, const spx_coef_t *ak, const spx_coef_t *awk1,
                     const spx_coef_t *awk2, spx_sig_t *y, int N, int ord, char *stack);
void qmf_decomp(const spx_word16_t *xx, const spx_word16_t *aa, spx_sig_t *y1, spx_sig_t *y2,
                int N, int M, spx_word16_t *mem, char *stack);
void fir_mem_up(const spx_sig_t *x, const spx_word16_t *a, spx_sig_t *y, int N, int M,
                spx_word32_t *mem, char *stack);

/* lpc.c and lsp.c */
void _spx_autocorr(const spx_word16_t *x, spx_word16_t *ac, int lag, int n);
spx_word32_t _spx_lpc(spx_coef_t *lpc, const spx_word16_t *ac, int p);
int lpc_to_lsp(spx_coef_t *a, int lpcrdr, spx_lsp_t *freq, int nb, spx_word16_t delta,
               char *stack);
void lsp_to_lpc(spx_lsp_t *freq, spx_coef_t *ak, int lpcrdr, char *stack);
void lsp_interpolate(spx_lsp_t *old_lsp, spx_lsp_t *new_lsp, spx_lsp_t *interp_lsp, int len,
                     int subframe, int nb_subframes);
void lsp_enforce_margin(spx_lsp_t *lsp, int len, spx_word16_t margin);

#endif
