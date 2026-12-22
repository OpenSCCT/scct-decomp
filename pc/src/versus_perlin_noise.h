// versus_perlin_noise.h -- the noise tables that ULevel keeps at +0x1ac
#ifndef VERSUS_PERLIN_NOISE_H
#define VERSUS_PERLIN_NOISE_H

#include <math.h>

typedef int   INT;
typedef float FLOAT;

extern "C" __declspec(dllimport) int __cdecl rand(void);

inline FLOAT appSqrt(FLOAT Value) { return ((FLOAT)sqrt(Value)); }

enum { NOISE_SIZE = 256 };

class FPerlinNoise {
public:
    INT   unk_0;
    INT   Permutation[NOISE_SIZE + NOISE_SIZE + 2];     // +0x4
    FLOAT Gradient3[NOISE_SIZE + NOISE_SIZE + 2][3];    // +0x80c
    FLOAT Gradient2[NOISE_SIZE + NOISE_SIZE + 2][2];    // +0x2024
    FLOAT Gradient1[NOISE_SIZE + NOISE_SIZE + 2];       // +0x3034

    void Init();

    static void Normalize2(FLOAT *V)
    {
        FLOAT Scale = 1.f / appSqrt(V[0] * V[0] + V[1] * V[1]);
        V[0] *= Scale;
        V[1] *= Scale;
    }
    static void Normalize3(FLOAT *V)
    {
        FLOAT Scale = 1.f / appSqrt(V[0] * V[0] + V[1] * V[1] + V[2] * V[2]);
        V[0] *= Scale;
        V[1] *= Scale;
        V[2] *= Scale;
    }
};

#endif
