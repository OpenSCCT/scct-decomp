// perlin_noise_plane.cpp -- FPerlinNoise: smooth noise over a plane
//
// Ken Perlin's published gradient noise. The tables of a level repeat every 256 units.
#include "core_math.h"
#include "perlin_noise.h"

// The two lattice lines around a coordinate and the distances to them.
#define NOISE_SETUP(Axis, B0, B1, R0, R1) \
    T = Wrapped[Axis] + (FLOAT)NOISE_OFFSET; \
    B0 = (INT)T & (NOISE_SIZE - 1); \
    B1 = (B0 + 1) & (NOISE_SIZE - 1); \
    R0 = T - (INT)T; \
    R1 = R0 - 1.f;
#define NOISE_CURVE(T) (T * T * (3.f - 2.f * T))
#define NOISE_LERP(T, A, B) (A + T * (B - A))
#define NOISE_DOT(RX, RY) (RX * Q[0] + RY * Q[1])

// FPerlinNoise::Noise2
//
// The noise at a point of the plane (called for the wind of a soft body; the name is that of the published code).
FLOAT FPerlinNoise::Noise2(const FLOAT *Point)
{
    FLOAT Wrapped[2];
    Wrapped[0] = appFmod(Point[0], NOISE_SIZE);
    Wrapped[1] = appFmod(Point[1], NOISE_SIZE);

    INT BX0, BX1, BY0, BY1;
    FLOAT RX0, RX1, RY0, RY1, T;
    NOISE_SETUP(0, BX0, BX1, RX0, RX1);
    NOISE_SETUP(1, BY0, BY1, RY0, RY1);

    INT I = Permutation[BX0];
    INT J = Permutation[BX1];
    INT B00 = Permutation[I + BY0];
    INT B10 = Permutation[J + BY0];
    INT B01 = Permutation[I + BY1];
    INT B11 = Permutation[J + BY1];

    FLOAT SX = NOISE_CURVE(RX0);
    FLOAT SY = NOISE_CURVE(RY0);

    FLOAT *Q = Gradient2[B00];
    FLOAT U = NOISE_DOT(RX0, RY0);
    Q = Gradient2[B10];
    FLOAT V = NOISE_DOT(RX1, RY0);
    FLOAT A = NOISE_LERP(SX, U, V);

    Q = Gradient2[B01];
    U = NOISE_DOT(RX0, RY1);
    Q = Gradient2[B11];
    V = NOISE_DOT(RX1, RY1);
    FLOAT B = NOISE_LERP(SX, U, V);

    return NOISE_LERP(SY, A, B);
}
