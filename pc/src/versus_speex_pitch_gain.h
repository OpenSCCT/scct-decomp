/* versus_speex_pitch_gain.h -- the one-tap equivalent of the Speex codec's three pitch taps */
#ifndef VERSUS_SPEEX_PITCH_GAIN_H
#define VERSUS_SPEEX_PITCH_GAIN_H

#define ABS(x) ((x) < 0 ? (-(x)) : (x))

#define gain_3tap_to_1tap(g) \
    (ABS((g)[1]) + ((g)[0] > 0 ? (g)[0] : -.5 * (g)[0]) + ((g)[2] > 0 ? (g)[2] : -.5 * (g)[2]))

#endif
