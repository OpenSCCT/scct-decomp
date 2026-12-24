/* ima_adpcm.h -- IMA ADPCM coder and decoder of the sound library, for one and two channels. */
#ifndef IMA_ADPCM_H
#define IMA_ADPCM_H

/* Predictor of one channel between two calls. The names are invented. */
typedef struct ImaAdpcmState {
    short previous_value;   /* last decoded sample */
    signed char step_index; /* index into the step size table */
} ImaAdpcmState;

void ima_adpcm_encode_mono(const short *samples, signed char *codes, int count, ImaAdpcmState *state);
void ima_adpcm_encode_stereo(const short *samples, signed char *codes, int count, ImaAdpcmState *states);
void ima_adpcm_encode(const short *samples, signed char *codes, int frames, int stereo,
                      ImaAdpcmState *states);
void ima_adpcm_decode_mono(const signed char *codes, short *samples, int count, ImaAdpcmState *state);
void ima_adpcm_decode_stereo(const signed char *codes, short *samples, int count, ImaAdpcmState *states);
void ima_adpcm_decode(const signed char *codes, short *samples, int frames, int stereo,
                      ImaAdpcmState *states);

#endif
