// volume_tables.h -- the tables of straight lines that convert volumes
#ifndef CAMPAIGN_LIB_DARE_VOLUME_TABLES_H
#define CAMPAIGN_LIB_DARE_VOLUME_TABLES_H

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
long InterpolateVolume(long position, long shape, long start, long end);

#endif
