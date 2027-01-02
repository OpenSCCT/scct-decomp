// noise_tables.h -- D3DX 9: the tables of the gradient noise (d3dxmath.obj)
//
// The names are invented. Both tables repeat their first entries at the end.
#ifndef CAMPAIGN_LIB_D3DX_NOISE_TABLES_H
#define CAMPAIGN_LIB_D3DX_NOISE_TABLES_H

#include "math_types.h"

extern const int g_NoisePermutation[256 + 256 + 2];
extern const FLOAT g_NoiseGradients[256 + 256 + 2][3];

#endif
