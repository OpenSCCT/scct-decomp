// gamma_tables.h -- D3DX 9: the tables and small functions behind the pixel conversions
//
// The names are invented.
#ifndef CAMPAIGN_LIB_D3DX_GAMMA_TABLES_H
#define CAMPAIGN_LIB_D3DX_GAMMA_TABLES_H

#include "math_types.h"

// The sRGB curve over the square root of a value, and its inverse over the square.
extern const FLOAT g_EncodeGammaTable[256];
extern const FLOAT g_DecodeGammaTable[256];

// What is added before a channel is cut to an integer: four rows of eight.
extern const FLOAT g_DitherTable[32];
extern const FLOAT g_NoDitherTable[32];

// InverseSquareRoot: a fast one, from a table.
FLOAT __stdcall InverseSquareRoot(FLOAT value);

// Clamp: the value, but not outside the two limits. It is a macro, because retail reads the value again
// for each comparison and for the result.
#define Clamp(value, low, high) \
    ((low) > (value) ? (low) : (value) < (high) ? (value) : (high))

#endif
