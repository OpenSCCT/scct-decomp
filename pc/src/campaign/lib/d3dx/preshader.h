// preshader.h -- D3DX 9: the program that an effect runs before its shader
//
// The names are invented, apart from D3DXFindShaderComment, a public function of the library.
#ifndef CAMPAIGN_LIB_D3DX_PRESHADER_H
#define CAMPAIGN_LIB_D3DX_PRESHADER_H

#include "math_types.h"
#include "../../core/windows_com.h"

// The first word of an effect function and of a texture shader.
#define FX_VERSION_2_0 0x46580200
#define TX_VERSION_1_0 0x54580100

// Success with nothing to show for it.
#define S_FALSE 1

// The comments that hold the program and its literals: "FXLC" and "CLIT".
#define COMMENT_FXLC 0x434c5846
#define COMMENT_CLIT 0x54494c43

extern "C" HRESULT __stdcall D3DXFindShaderComment(
    const DWORD *function, DWORD fourCC, const void **data, UINT *size);

// GradientNoise: a smooth random number for a place in space.
FLOAT __stdcall GradientNoise(const FLOAT *place);

HRESULT __stdcall FindPreshader(const DWORD *shader, const void **code, const void **literals);
HRESULT __stdcall ExecutePreshader(
    const DWORD *code, const DWORD *literals, const double *constants, const double *inputs,
    const FLOAT *floatOutputs, const double *outputs, UINT constantMask, UINT inputMask,
    UINT floatOutputMask, UINT outputMask);
HRESULT __stdcall RunPreshader(
    const DWORD *shader, const double *constants, const double *inputs, const FLOAT *floatOutputs,
    const double *outputs, UINT constantMask, UINT inputMask, UINT floatOutputMask,
    UINT outputMask);

#endif
