/* versus_speex.h -- the parts of the Speex 1.1.6 speech codec (floating-point build) that the
   Versus executable links in. Speex is the Xiph.Org Foundation's open library, distributed under
   its BSD-style licence; the version is the text its own speex_lib_ctl returns. Names are the
   library's public ones. Member offsets come from the retail code. */
#ifndef VERSUS_SPEEX_H
#define VERSUS_SPEEX_H

typedef float spx_word16_t;
typedef float spx_word32_t;
typedef float spx_sig_t;
typedef float spx_lsp_t;
typedef float spx_coef_t;
typedef float spx_mem_t;

#define NB_SUBMODES 16
#define SB_SUBMODES 8
#define NB_SUBMODE_BITS 4
#define SB_SUBMODE_BITS 3

/* SpeexBits: a packed bit stream and the place it is read or written at. */
typedef struct SpeexBits {
    char *bytes;
    int nbBits;
    int bytePtr;
    int bitPtr;
    int owner;
    int overflow;
    int buf_size;
} SpeexBits;

struct SpeexMode;

typedef int (*mode_query_func)(const void *mode, int request, void *ptr);
typedef void *(*encoder_init_func)(const struct SpeexMode *mode);
typedef void (*encoder_destroy_func)(void *st);
typedef int (*encode_func)(void *state, void *in, SpeexBits *bits);
typedef int (*encoder_ctl_func)(void *state, int request, void *ptr);
typedef void *(*decoder_init_func)(const struct SpeexMode *mode);
typedef void (*decoder_destroy_func)(void *st);
typedef int (*decode_func)(void *state, SpeexBits *bits, void *out);
typedef int (*decoder_ctl_func)(void *state, int request, void *ptr);

/* SpeexMode: a codec mode, its parameters and its entry points. */
typedef struct SpeexMode {
    const void *mode;
    mode_query_func query;
    char *modeName;
    int modeID;
    int bitstream_version;
    encoder_init_func enc_init;
    encoder_destroy_func enc_destroy;
    encode_func enc;
    decoder_init_func dec_init;
    decoder_destroy_func dec_destroy;
    decode_func dec;
    encoder_ctl_func enc_ctl;
    decoder_ctl_func dec_ctl;
} SpeexMode;

typedef void (*lsp_quant_func)(spx_lsp_t *lsp, spx_lsp_t *qlsp, int order, SpeexBits *bits);
typedef void (*lsp_unquant_func)(spx_lsp_t *lsp, int order, SpeexBits *bits);
typedef int (*ltp_quant_func)(spx_sig_t target[], spx_sig_t *sw, spx_coef_t ak[],
                              spx_coef_t awk1[], spx_coef_t awk2[], spx_sig_t exc[],
                              const void *par, int start, int end, spx_word16_t pitch_coef,
                              int p, int nsf, SpeexBits *bits, char *stack, spx_sig_t *exc2,
                              spx_word16_t *r, int complexity, int cdbk_offset);
typedef void (*ltp_unquant_func)(spx_sig_t exc[], int start, int end, spx_word16_t pitch_coef,
                                 const void *par, int nsf, int *pitch_val,
                                 spx_word16_t *gain_val, SpeexBits *bits, char *stack,
                                 int lost, int subframe_offset, spx_word16_t last_pitch_gain,
                                 int cdbk_offset);
typedef void (*innovation_quant_func)(spx_sig_t target[], spx_coef_t ak[], spx_coef_t awk1[],
                                      spx_coef_t awk2[], const void *par, int p, int nsf,
                                      spx_sig_t *exc, spx_word16_t *r, SpeexBits *bits,
                                      char *stack, int complexity);
typedef void (*innovation_unquant_func)(spx_sig_t *exc, const void *par, int nsf,
                                        SpeexBits *bits, char *stack);

/* SpeexSubmode: how one bit rate codes the filters, the pitch and the innovation. */
typedef struct SpeexSubmode {
    int lbr_pitch;
    int forced_pitch_gain;
    int have_subframe_gain;
    int double_codebook;
    lsp_quant_func lsp_quant;
    lsp_unquant_func lsp_unquant;
    ltp_quant_func ltp_quant;
    ltp_unquant_func ltp_unquant;
    const void *ltp_params;
    innovation_quant_func innovation_quant;
    innovation_unquant_func innovation_unquant;
    const void *innovation_params;
    spx_word16_t lpc_enh_k1;
    spx_word16_t lpc_enh_k2;
    spx_word16_t lpc_enh_k3;
    spx_word16_t comb_gain;
    int bits_per_frame;
} SpeexSubmode;

/* SpeexNBMode: the parameters of the narrowband codec. */
typedef struct SpeexNBMode {
    int frameSize;
    int subframeSize;
    int lpcSize;
    int bufSize;
    int pitchStart;
    int pitchEnd;
    spx_word16_t gamma1;
    spx_word16_t gamma2;
    float lag_factor;
    float lpc_floor;
    const SpeexSubmode *submodes[NB_SUBMODES];
    int defaultSubmode;
    int quality_map[11];
} SpeexNBMode;

/* SpeexSBMode: the parameters of a sub-band codec, built over a narrower mode. */
typedef struct SpeexSBMode {
    const SpeexMode *nb_mode;
    int frameSize;
    int subframeSize;
    int lpcSize;
    int bufSize;
    spx_word16_t gamma1;
    spx_word16_t gamma2;
    float lag_factor;
    float lpc_floor;
    float folding_gain;
    const SpeexSubmode *submodes[SB_SUBMODES];
    int defaultSubmode;
    int low_quality_map[11];
    int quality_map[11];
    const float (*vbr_thresh)[11];
    int nb_modes;
} SpeexSBMode;

/* misc.c */
void *speex_alloc(int size);
void *speex_realloc(void *ptr, int size);
void speex_free(void *ptr);
void speex_warning(const char *str);
void speex_warning_int(const char *str, int val);

/* bits.c */
void speex_bits_init(SpeexBits *bits);
void speex_bits_init_buffer(SpeexBits *bits, void *buff, int buf_size);
void speex_bits_destroy(SpeexBits *bits);
void speex_bits_reset(SpeexBits *bits);
void speex_bits_read_from(SpeexBits *bits, char *bytes, int len);
void speex_bits_read_whole_bytes(SpeexBits *bits, char *bytes, int len);
int speex_bits_write(SpeexBits *bits, char *bytes, int max_len);
int speex_bits_write_whole_bytes(SpeexBits *bits, char *bytes, int max_len);
void speex_bits_pack(SpeexBits *bits, int data, int nbBits);
int speex_bits_unpack_signed(SpeexBits *bits, int nbBits);
unsigned int speex_bits_unpack_unsigned(SpeexBits *bits, int nbBits);
unsigned int speex_bits_peek_unsigned(SpeexBits *bits, int nbBits);
int speex_bits_peek(SpeexBits *bits);
void speex_bits_advance(SpeexBits *bits, int n);
void speex_bits_insert_terminator(SpeexBits *bits);

#endif
