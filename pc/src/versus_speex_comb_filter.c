/* versus_speex_comb_filter.c -- pitch comb filter of the Speex codec library */
#include "versus_speex_arch.h"
#include "versus_speex_filters.h"
#include "versus_speex_pitch_gain.h"

/* comb_filter: strengthens the pitch harmonics of the excitation, keeping its energy. */
void comb_filter(float *exc, float *new_exc, float *ak, int p, int nsf, int pitch,
                 float *pitch_gain, float comb_gain, CombFilterMem *mem) {
    int i;
    float exc_energy = 0, new_exc_energy = 0;
    float gain;
    float step;
    float fact;
    float g = 0;

    exc_energy = compute_rms(exc, nsf);

    /* Filter less when the pitch gain is very high, or low enough to be unvoiced. */
    g = .5 * (gain_3tap_to_1tap(pitch_gain) + gain_3tap_to_1tap(mem->last_pitch_gain));
    if (g > 1.3) {
        comb_gain *= 1.3 / g;
    }
    if (g < .5) {
        comb_gain *= 2.0 * g;
    }

    /* Fade from the harmonics of the previous subframe's pitch to those of this one. */
    step = DIV32_16(1.0, nsf);
    fact = 0;
    for (i = 0; i < nsf; i++) {
        float exc1, exc2;

        fact = fact + step;
        exc1 = (MULT16_32_Q15(pitch_gain[0], exc[i - pitch + 1]) +
                MULT16_32_Q15(pitch_gain[1], exc[i - pitch]) +
                MULT16_32_Q15(pitch_gain[2], exc[i - pitch - 1]));
        exc2 = (MULT16_32_Q15(mem->last_pitch_gain[0], exc[i - mem->last_pitch + 1]) +
                MULT16_32_Q15(mem->last_pitch_gain[1], exc[i - mem->last_pitch]) +
                MULT16_32_Q15(mem->last_pitch_gain[2], exc[i - mem->last_pitch - 1]));
        new_exc[i] = exc[i] + MULT16_32_Q15(comb_gain,
                                            MULT16_32_Q15(fact, exc1) +
                                                MULT16_32_Q15(SUB16(1.0, fact), exc2));
    }

    mem->last_pitch_gain[0] = pitch_gain[0];
    mem->last_pitch_gain[1] = pitch_gain[1];
    mem->last_pitch_gain[2] = pitch_gain[2];
    mem->last_pitch = pitch;

    /* Bring the filtered signal back towards the original energy. */
    new_exc_energy = compute_rms(new_exc, nsf);
    gain = exc_energy / (.1 + new_exc_energy);
    if (gain < .5) {
        gain = .5;
    }
    if (gain > .9999) {
        gain = .9999;
    }
    for (i = 0; i < nsf; i++) {
        mem->smooth_gain = (.96 * mem->smooth_gain) + (.04 * gain);
        new_exc[i] = MULT16_32_Q15(mem->smooth_gain, new_exc[i]);
    }
}
