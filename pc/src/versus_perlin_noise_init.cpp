// versus_perlin_noise_init.cpp -- fills the tables of the noise generator in ULevel
#include "versus_perlin_noise.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

inline void FPerlinNoise::Normalize2(FLOAT *V)
{
    FLOAT Scale = 1.f / appSqrt(V[0] * V[0] + V[1] * V[1]);
    V[0] *= Scale;
    V[1] *= Scale;
}

inline void FPerlinNoise::Normalize3(FLOAT *V)
{
    FLOAT Scale = 1.f / appSqrt(V[0] * V[0] + V[1] * V[1] + V[2] * V[2]);
    V[0] *= Scale;
    V[1] *= Scale;
    V[2] *= Scale;
}

// FPerlinNoise::Init. The class name is invented; the tables are those of Perlin's noise.
void FPerlinNoise::Init()
{
    INT i, j, k;

    for (i = 0; i < NOISE_SIZE; i++) {
        Permutation[i] = i;
        Gradient1[i] = (FLOAT)(rand() % (NOISE_SIZE + NOISE_SIZE) - NOISE_SIZE) / NOISE_SIZE;
        for (j = 0; j < 2; j++)
            Gradient2[i][j] = (FLOAT)(rand() % (NOISE_SIZE + NOISE_SIZE) - NOISE_SIZE) / NOISE_SIZE;
        Normalize2(Gradient2[i]);
        for (j = 0; j < 3; j++)
            Gradient3[i][j] = (FLOAT)(rand() % (NOISE_SIZE + NOISE_SIZE) - NOISE_SIZE) / NOISE_SIZE;
        Normalize3(Gradient3[i]);
    }

    while (--i) {
        k = Permutation[i];
        Permutation[i] = Permutation[j = rand() % NOISE_SIZE];
        Permutation[j] = k;
    }

    for (i = 0; i < NOISE_SIZE + 2; i++) {
        Permutation[NOISE_SIZE + i] = Permutation[i];
        Gradient1[NOISE_SIZE + i] = Gradient1[i];
        for (j = 0; j < 2; j++)
            Gradient2[NOISE_SIZE + i][j] = Gradient2[i][j];
        for (j = 0; j < 3; j++)
            Gradient3[NOISE_SIZE + i][j] = Gradient3[i][j];
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_f8950(FPerlinNoise *A, FPerlinNoise *B)
{
    A->Init();
    Escape(A);
    B->Init();
}
