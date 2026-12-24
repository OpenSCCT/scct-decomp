// volume_tables.cpp -- converts volumes between decibels and factors through tables of straight lines

#include "sound_library.h"

extern "C" {
#include "sndvolume.h"
}

#define SEGMENT_COUNT 128

// A straight line. All names of this file are invented.
struct VolumeLine {
    long slope;
    long offset;
};

extern long GDecibelLimits[];
extern VolumeLine GDecibelLines[];
extern long GFactorLimits[];
extern VolumeLine GFactorLines[];

// FindDecibelLine: finds the line for a volume in decibels
static long FindDecibelLine(long volume)
{
    long low = 0;
    long high = SEGMENT_COUNT - 1;

    do {
        long middle = low + (high - low) / 2;
        if (GDecibelLimits[middle] < volume) {
            high = middle;
        } else {
            low = middle;
        }
    } while (high - low > 1);
    return low;
}

// ConvertDecibelToFactor: the factor as a fixed point number
static long ConvertDecibelToFactor(long volume)
{
    long line = FindDecibelLine(volume);

    return SND_fn_rMulRealRealSnd(GDecibelLines[line].slope, volume) + GDecibelLines[line].offset;
}

// SND_fn_lConvertDb2LinearVolume: the factor with the given number of bits
long SND_fn_lConvertDb2LinearVolume(long volume, long bits)
{
    return ConvertDecibelToFactor(volume) >> (25 - bits);
}

// ConvertDecibelToLinear: the factor with 17 bits
long ConvertDecibelToLinear(long volume)
{
    return ConvertDecibelToFactor(volume) >> 8;
}

// FindFactorLine: finds the line for a factor
static long FindFactorLine(long factor)
{
    long low = 0;
    long high = SEGMENT_COUNT;

    do {
        long middle = low + (high - low) / 2;
        if (GFactorLimits[middle] <= factor) {
            high = middle;
        } else {
            low = middle;
        }
    } while (high - low > 1);
    return low;
}

// ConvertFactorToDecibel: the volume in decibels
static long ConvertFactorToDecibel(long factor)
{
    long line = FindFactorLine(factor);
    long volume = SND_fn_rMulRealRealSnd(GFactorLines[line].slope, factor) + GFactorLines[line].offset;

    if (volume < SND_VOLUME_MIN_DB) {
        volume = SND_VOLUME_MIN_DB;
    }
    return volume;
}

// ConvertLinearToDecibel: the volume in decibels
long ConvertLinearToDecibel(long factor)
{
    return ConvertFactorToDecibel(factor);
}
