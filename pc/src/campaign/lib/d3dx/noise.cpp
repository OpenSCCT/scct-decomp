// noise.cpp -- D3DX 9: a smooth random number for a point in space (d3dxmath.obj)

#include "noise_tables.h"

// The noise below sums gradients at the corners of a cube of whole numbers. All names are invented.

// SetupLattice: the two whole numbers around a coordinate and the distances to them.
#define SetupLattice(coordinate, b0, b1, r0, r1) \
    t = (coordinate) + 10000.0f; \
    b0 = (int)t & 255; \
    b1 = (b0 + 1) & 255; \
    r0 = t - (int)t; \
    r1 = r0 - 1.0f;

// SCurve: smooths a distance within a cell.
static __forceinline FLOAT SCurve(FLOAT t)
{
    return t * t * (3.0f - 2.0f * t);
}

#define Interpolate(t, a, b) ((a) + (t) * ((b) - (a)))
#define GradientAt(rx, ry, rz) ((rx) * q[0] + (ry) * q[1] + (rz) * q[2])

// GradientNoise: a smooth random number for a point in space, between the gradients of its cube. Invented name.
FLOAT __stdcall GradientNoise(const D3DXVECTOR3 *point)
{
    int bx0, bx1, by0, by1, bz0, bz1, b00, b10, b01, b11;
    FLOAT rx0, rx1, ry0, ry1, rz0, rz1, sy, sz, a, b, c, d, t, u, v;
    const FLOAT *q;
    int i, j;

    SetupLattice(point->x, bx0, bx1, rx0, rx1);
    SetupLattice(point->y, by0, by1, ry0, ry1);
    SetupLattice(point->z, bz0, bz1, rz0, rz1);

    i = g_NoisePermutation[bx0];
    j = g_NoisePermutation[bx1];
    b00 = g_NoisePermutation[i + by0];
    b10 = g_NoisePermutation[j + by0];
    b01 = g_NoisePermutation[i + by1];
    b11 = g_NoisePermutation[j + by1];

    t = SCurve(rx0);
    sy = SCurve(ry0);
    sz = SCurve(rz0);

    q = g_NoiseGradients[b00 + bz0];
    u = GradientAt(rx0, ry0, rz0);
    q = g_NoiseGradients[b10 + bz0];
    v = GradientAt(rx1, ry0, rz0);
    a = Interpolate(t, u, v);

    q = g_NoiseGradients[b01 + bz0];
    u = GradientAt(rx0, ry1, rz0);
    q = g_NoiseGradients[b11 + bz0];
    v = GradientAt(rx1, ry1, rz0);
    b = Interpolate(t, u, v);

    c = Interpolate(sy, a, b);

    q = g_NoiseGradients[b00 + bz1];
    u = GradientAt(rx0, ry0, rz1);
    q = g_NoiseGradients[b10 + bz1];
    v = GradientAt(rx1, ry0, rz1);
    a = Interpolate(t, u, v);

    q = g_NoiseGradients[b01 + bz1];
    u = GradientAt(rx0, ry1, rz1);
    q = g_NoiseGradients[b11 + bz1];
    v = GradientAt(rx1, ry1, rz1);
    b = Interpolate(t, u, v);

    d = Interpolate(sy, a, b);

    d = Interpolate(sz, c, d);
    d *= 1.5f;
    return d;
}
