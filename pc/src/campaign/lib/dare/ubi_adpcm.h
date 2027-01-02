// ubi_adpcm.h -- the arithmetic of the publisher's own ADPCM format, an adaptive predictor for one channel
#ifndef CAMPAIGN_LIB_DARE_UBI_ADPCM_H
#define CAMPAIGN_LIB_DARE_UBI_ADPCM_H

// All names of this header are invented.

#define MINIMUM_STEP 0x10f
#define MAXIMUM_STEP 0xa00

// What the predictor remembers of a channel.
struct AdpcmState {
    unsigned long magic;
    long step;                  // on a logarithmic scale
    long sums[2];               // the last sums of the difference and the prediction by zeros
    short poles[2];
    long unk_14;
    short zeros[4];
    short samples[4];
    short differences[5];
};

// The tables start with the entry for the code 0. Index them with the size of the code.
extern const long GLevels4[];
extern const long GStepChanges4[];
extern const long GLevels6[];
extern const long GStepChanges6[];
extern const long GTransitions6[];
extern const long GPositivePowers[];
extern const long GNegativePowers[];

typedef long (*DecodeCode)(long code, AdpcmState *state);
typedef int (*UnpackCodes)(const unsigned char *source, long *codes, unsigned long bits, unsigned long count);

long LimitPole(long pole);
void UpdatePredictor(AdpcmState *state, long sum);
void StoreSample(AdpcmState *state, long difference, long sample, long code, long transition, long sum);
void ResetAdpcmState(AdpcmState *state);
void DequantizeCode(long code, const long *levels, const AdpcmState *state, long *difference, long size);
long PredictFromPoles(const AdpcmState *state);
long PredictFromZeros(const AdpcmState *state);
long GetLastSample(const AdpcmState *state);
long GetLastDifference(const AdpcmState *state);
void StoreSample6(AdpcmState *state, long difference, long sample, long code, long transition, long sum);
long DecodeCode6(long code, AdpcmState *state);
int UnpackAnyCodes(const unsigned char *source, long *codes, unsigned long bits, unsigned long count);

#endif
