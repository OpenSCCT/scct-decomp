// volume_tables.h -- the tables of straight lines that convert volumes
#ifndef CAMPAIGN_LIB_DARE_VOLUME_TABLES_H
#define CAMPAIGN_LIB_DARE_VOLUME_TABLES_H

#include "voice_param.h"

// A straight line. All names of this file are invented.
struct VolumeLine {
    long slope;
    long offset;
};

extern long GDecibelLimits[];
extern VolumeLine GDecibelLines[];
extern long GFactorLimits[];
extern VolumeLine GFactorLines[];

long ConvertDecibelToLinear(long volume);
long ConvertLinearToDecibel(long volume);
long InterpolateVolume(long position, long shape, long start, long end);
void SetOcclusionState(OcclusionState *state, VoiceParam *param);

#endif
