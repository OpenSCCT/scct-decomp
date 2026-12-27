// random_number.h -- the random numbers of the sound generators
#ifndef CAMPAIGN_LIB_DARE_RANDOM_NUMBER_H
#define CAMPAIGN_LIB_DARE_RANDOM_NUMBER_H

// All names of this header are invented.

extern unsigned long GRandomSeed;

// The next number of the sequence.
inline unsigned long NextRandom()
{
    GRandomSeed = GRandomSeed * 1664525 + 1013904223;
    return GRandomSeed;
}

// A number from 0 to 1.
inline float RandomUnit()
{
    return (float)NextRandom() / 4294967296.0f;
}

#endif
