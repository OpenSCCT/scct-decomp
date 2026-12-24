// block_tables.h -- D3DX 9: the tables of the DXT block coder
//
// The names are invented.
#ifndef CAMPAIGN_LIB_D3DX_BLOCK_TABLES_H
#define CAMPAIGN_LIB_D3DX_BLOCK_TABLES_H

#include "math_types.h"

// The weights of the two end values in each step between them, for six and for eight alpha steps and
// for three and for four colour steps.
extern const FLOAT g_StartWeights6[6];
extern const FLOAT g_EndWeights6[6];
extern const FLOAT g_StartWeights8[8];
extern const FLOAT g_EndWeights8[8];
extern const FLOAT g_StartWeights3[3];
extern const FLOAT g_EndWeights3[3];
extern const FLOAT g_StartWeights4[4];
extern const FLOAT g_EndWeights4[4];

// The code that a block stores for each step.
extern const UINT g_ColorCodes3[3];
extern const UINT g_ColorCodes4[4];
extern const UINT g_AlphaCodes6[6];
extern const UINT g_AlphaCodes8[8];

// How bright the eye sees each channel beside green, and the reciprocals.
extern D3DXCOLOR g_Luminance;
extern D3DXCOLOR g_LuminanceInverse;

#endif
