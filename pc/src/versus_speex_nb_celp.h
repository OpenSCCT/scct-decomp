/* versus_speex_nb_celp.h -- state of the narrowband encoder and decoder of the Speex 1.1.6 codec

   Speex is an open source library: Copyright (C) 2002-2004 Jean-Marc Valin, BSD licence. The names
   are the library's own; the offsets are fitted to the retail nb_encoder_init and
   nb_decoder_init. */
#ifndef VERSUS_SPEEX_NB_CELP_H
#define VERSUS_SPEEX_NB_CELP_H

#include "versus_speex.h"
#include "versus_speex_arch.h"
#include "versus_speex_filters.h"
#include "versus_speex_stack.h"

#define PUSHS(stack, type) \
    (ALIGN((stack), sizeof(long)), (stack) += (sizeof(type)), \
     (type *)((stack) - (sizeof(type))))

#define VBR_MEMORY_SIZE 5

/* VBRState: what the variable bit rate analysis remembers. */
typedef struct VBRState {
    float energy_alpha;
    float average_energy;
    float last_energy;
    float last_log_energy[VBR_MEMORY_SIZE];
    float accum_sum;
    float last_pitch_coef;
    float soft_pitch;
    float last_quality;
    float noise_level;
    float noise_accum;
    float noise_accum_count;
    int consec_noise;
} VBRState;

/* A handler for in-band requests. */
typedef int (*speex_callback_func)(SpeexBits *bits, void *state, void *data);

typedef struct SpeexCallback {
    int callback_id;
    speex_callback_func func;
    void *data;
    void *reserved1;
    int reserved2;
} SpeexCallback;

#define SPEEX_MAX_CALLBACKS 16

/* EncState: the narrowband encoder; its buffers follow it in the same allocation. */
typedef struct EncState {
    const SpeexMode *mode;
    int first;
    int frameSize;
    int subframeSize;
    int nbSubframes;
    int windowSize;
    int lpcSize;
    int bufSize;
    int min_pitch;
    int max_pitch;
    int unk_28;
    int bounded_pitch;
    int ol_pitch;
    int ol_voiced;
    int *pitch;
    float gamma1;
    float gamma2;
    float lag_factor;
    float lpc_floor;
    char *stack;
    spx_sig_t *inBuf;
    spx_sig_t *frame;
    spx_sig_t *excBuf;
    spx_sig_t *exc;
    spx_sig_t *exc2Buf;
    spx_sig_t *exc2;
    spx_sig_t *swBuf;
    spx_sig_t *sw;
    spx_sig_t *innov;
    spx_word16_t *window;
    spx_sig_t *buf2;
    spx_word16_t *autocorr;
    spx_word16_t *lagWindow;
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
    spx_mem_t *mem_sw;
    spx_mem_t *mem_sw_whole;
    spx_mem_t *mem_exc;
    spx_word32_t *pi_gain;
    VBRState *vbr;
    float vbr_quality;
    float relative_quality;
    int vbr_enabled;
    int vad_enabled;
    int dtx_enabled;
    int dtx_count;
    int abr_enabled;
    float abr_drift;
    float abr_drift2;
    float abr_count;
    int complexity;
    int sampling_rate;
    int encode_submode;
    const SpeexSubmode *const *submodes;
    int submodeID;
    int submodeSelect;
} EncState;

/* DecState: the narrowband decoder; its buffers follow it in the same allocation. */
typedef struct DecState {
    const SpeexMode *mode;
    int first;
    int count_lost;
    int frameSize;
    int subframeSize;
    int nbSubframes;
    int windowSize;
    int lpcSize;
    int bufSize;
    int min_pitch;
    int max_pitch;
    int sampling_rate;
    float last_ol_gain;
    char *stack;
    spx_sig_t *inBuf;
    spx_sig_t *frame;
    spx_sig_t *excBuf;
    spx_sig_t *exc;
    spx_sig_t *innov;
    spx_lsp_t *qlsp;
    spx_lsp_t *old_qlsp;
    spx_lsp_t *interp_qlsp;
    spx_coef_t *interp_qlpc;
    spx_mem_t *mem_sp;
    spx_word32_t *pi_gain;
    int last_pitch;
    spx_word16_t last_pitch_gain;
    spx_word16_t pitch_gain_buf[3];
    int pitch_gain_buf_idx;
    int encode_submode;
    const SpeexSubmode *const *submodes;
    int submodeID;
    int lpc_enh_enabled;
    CombFilterMem *comb_mem;
    SpeexCallback speex_callbacks[SPEEX_MAX_CALLBACKS];
    SpeexCallback user_callback;
    float voc_m1;
    float voc_m2;
    float voc_mean;
    int voc_offset;
    int dtx_enabled;
} DecState;

/* vbr.c */
void vbr_init(VBRState *vbr);
void vbr_destroy(VBRState *vbr);

/* filters.c */
void comb_filter_mem_init(CombFilterMem *mem);

/* speex_callbacks.c */
int speex_default_user_handler(SpeexBits *bits, void *state, void *data);

/* speex.c */
int speex_encoder_ctl(void *state, int request, void *ptr);

/* Requests of the encoder and decoder control functions. */
#define SPEEX_SET_ENH 0
#define SPEEX_GET_ENH 1
#define SPEEX_GET_FRAME_SIZE 3
#define SPEEX_SET_QUALITY 4
#define SPEEX_SET_MODE 6
#define SPEEX_GET_MODE 7
#define SPEEX_SET_LOW_MODE 8
#define SPEEX_GET_LOW_MODE 9
#define SPEEX_SET_VBR 12
#define SPEEX_GET_VBR 13
#define SPEEX_SET_VBR_QUALITY 14
#define SPEEX_GET_VBR_QUALITY 15
#define SPEEX_SET_COMPLEXITY 16
#define SPEEX_GET_COMPLEXITY 17
#define SPEEX_SET_BITRATE 18
#define SPEEX_GET_BITRATE 19
#define SPEEX_SET_HANDLER 20
#define SPEEX_SET_USER_HANDLER 22
#define SPEEX_SET_SAMPLING_RATE 24
#define SPEEX_GET_SAMPLING_RATE 25
#define SPEEX_RESET_STATE 26
#define SPEEX_GET_RELATIVE_QUALITY 29
#define SPEEX_SET_VAD 30
#define SPEEX_GET_VAD 31
#define SPEEX_SET_ABR 32
#define SPEEX_GET_ABR 33
#define SPEEX_SET_DTX 34
#define SPEEX_GET_DTX 35
#define SPEEX_SET_SUBMODE_ENCODING 36
#define SPEEX_GET_SUBMODE_ENCODING 37
#define SPEEX_GET_LOOKAHEAD 39
#define SPEEX_GET_PI_GAIN 100
#define SPEEX_GET_EXC 101
#define SPEEX_GET_INNOV 102
#define SPEEX_GET_DTX_STATUS 103

#endif
