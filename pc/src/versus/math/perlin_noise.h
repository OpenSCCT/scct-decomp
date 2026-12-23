// perlin_noise.h -- the noise tables that ULevel keeps at +0x1ac
#ifndef VERSUS_MATH_PERLIN_NOISE_H
#define VERSUS_MATH_PERLIN_NOISE_H

#include "../../unreal_types.h"


extern "C" __declspec(dllimport) int __cdecl rand(void);

enum { NOISE_SIZE = 256 };

class FPerlinNoise {
public:
    INT   unk_0;
    INT   Permutation[NOISE_SIZE + NOISE_SIZE + 2];     // +0x4
    FLOAT Gradient3[NOISE_SIZE + NOISE_SIZE + 2][3];    // +0x80c
    FLOAT Gradient2[NOISE_SIZE + NOISE_SIZE + 2][2];    // +0x2024
    FLOAT Gradient1[NOISE_SIZE + NOISE_SIZE + 2];       // +0x3034

    void Init();
    FLOAT Noise2(const FLOAT *Point);

    static void Normalize2(FLOAT *V);
    static void Normalize3(FLOAT *V);
};

#endif
