// perlin_noise.h -- the noise tables that a level keeps
#ifndef CAMPAIGN_MATH_PERLIN_NOISE_H
#define CAMPAIGN_MATH_PERLIN_NOISE_H

#include "app_math.h"

// Smooth noise over a plane that repeats every NOISE_SIZE units. The Versus executable has the same tables.
class FPerlinNoise {
public:
    enum { NOISE_SIZE = 256, NOISE_OFFSET = 4096 };

    INT   Permutation[NOISE_SIZE + NOISE_SIZE + 2];     // 0x0
    FLOAT Gradient3[NOISE_SIZE + NOISE_SIZE + 2][3];    // 0x808
    FLOAT Gradient2[NOISE_SIZE + NOISE_SIZE + 2][2];    // 0x2020
    FLOAT Gradient1[NOISE_SIZE + NOISE_SIZE + 2];       // 0x3030

    FPerlinNoise();                                     // 0x12ffe0
    FLOAT Noise2(const FLOAT *Point);                   // 0x14b8e0
};

#endif // CAMPAIGN_MATH_PERLIN_NOISE_H
