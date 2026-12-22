/* versus_speex_vbr.h -- the variable bit rate control of the Speex 1.1.6 codec */
#ifndef VERSUS_SPEEX_VBR_H
#define VERSUS_SPEEX_VBR_H

#define VBR_MEMORY_SIZE 5

/* VBRState: what the control remembers about the frames before. */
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

void vbr_init(VBRState *vbr);
float vbr_analysis(VBRState *vbr, float *sig, int len, int pitch, float pitch_coef);

#endif
