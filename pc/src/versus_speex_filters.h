/* versus_speex_filters.h -- filter routines of the Speex codec library */
#ifndef VERSUS_SPEEX_FILTERS_H
#define VERSUS_SPEEX_FILTERS_H

/* History of the pitch comb filter. */
typedef struct CombFilterMem {
    int last_pitch;
    float last_pitch_gain[3];
    float smooth_gain;
} CombFilterMem;

float compute_rms(const float *x, int len);
void filter_mem2(const float *x, const float *num, const float *den, float *y, int N, int ord,
                 float *mem);
void iir_mem2(const float *x, const float *den, float *y, int N, int ord, float *mem);
void fir_mem2(const float *x, const float *num, float *y, int N, int ord, float *mem);
void syn_percep_zero(const float *xx, const float *ak, const float *awk1, const float *awk2,
                     float *y, int N, int ord, char *stack);
void residue_percep_zero(const float *xx, const float *ak, const float *awk1, const float *awk2,
                         float *y, int N, int ord, char *stack);

#endif
