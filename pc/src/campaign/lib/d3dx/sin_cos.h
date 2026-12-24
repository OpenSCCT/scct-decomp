/* sin_cos.h -- sine and cosine of one angle, in assembly (d3dxmath.obj)

   The library's inline helper around the x87 instruction that yields both at once. The compiler
   emits fsin and fcos, never fsincos. The name is invented. */
#ifndef CAMPAIGN_LIB_D3DX_SIN_COS_H
#define CAMPAIGN_LIB_D3DX_SIN_COS_H

#include "math_types.h"

/* SinCos */
static __forceinline void SinCos(FLOAT angle, FLOAT *sine, FLOAT *cosine)
{
    __asm {
        mov eax, sine
        mov edx, cosine
        fld angle
        fsincos
        fstp dword ptr [edx]
        fstp dword ptr [eax]
    }
}

#endif
