/* versus_d3dx_coordinate_transform.cpp -- D3DX8 scalar transforms of points, with the division
   by w (d3dxmath.obj) */

#include "d3dx_math_types.h"
#include <float.h>

/* WithinEpsilon: the same file defines it, so the compiler knows which registers a call keeps. */
int WithinEpsilon(float a, float b)
{
    float difference = a - b;
    return -FLT_EPSILON <= difference && difference <= FLT_EPSILON;
}

/* c_D3DXVec2TransformCoord
   ORIGINAL-ASM: the matrix product is hand-scheduled x87 code. It pairs multiplications with fxch
   for the Pentium, which the recorded compilers never do, so it stays a block of instructions. */
D3DXVECTOR2 *__stdcall c_D3DXVec2TransformCoord(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix)
{
    FLOAT w;

    __asm {
        mov eax, vector
        mov edx, matrix
        mov ecx, out
        fld dword ptr [eax]
        fmul dword ptr [edx]
        fld dword ptr [eax]
        fmul dword ptr [edx + 4]
        fld dword ptr [eax]
        fmul dword ptr [edx + 0xc]
        fxch st(2)
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x10]
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x14]
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x1c]
        fxch st(2)
        faddp st(3), st
        faddp st(3), st
        faddp st(3), st
        fld dword ptr [edx + 0x30]
        faddp st(1), st
        fld dword ptr [edx + 0x34]
        faddp st(2), st
        fld dword ptr [edx + 0x3c]
        faddp st(3), st
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp w
    }

    if (!WithinEpsilon(w, 1.0f)) {
        FLOAT scale = 1.0f / w;
        out->x *= scale;
        out->y *= scale;
    }
    return out;
}

/* c_D3DXVec3TransformCoord
   ORIGINAL-ASM: the matrix product, as in c_D3DXVec2TransformCoord. */
D3DXVECTOR3 *__stdcall c_D3DXVec3TransformCoord(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    FLOAT w;

    __asm {
        mov eax, vector
        mov edx, matrix
        mov ecx, out
        fld dword ptr [eax]
        fmul dword ptr [edx]
        fld dword ptr [eax]
        fmul dword ptr [edx + 8]
        fld dword ptr [eax]
        fmul dword ptr [edx + 4]
        fld dword ptr [eax]
        fmul dword ptr [edx + 0xc]
        fxch st(3)
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x10]
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x18]
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x14]
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x1c]
        fxch st(3)
        faddp st(4), st
        faddp st(4), st
        faddp st(4), st
        faddp st(4), st
        fld dword ptr [eax + 8]
        fmul dword ptr [edx + 0x20]
        fld dword ptr [eax + 8]
        fmul dword ptr [edx + 0x28]
        fld dword ptr [eax + 8]
        fmul dword ptr [edx + 0x24]
        fld dword ptr [eax + 8]
        fmul dword ptr [edx + 0x2c]
        fxch st(3)
        faddp st(4), st
        faddp st(4), st
        faddp st(4), st
        faddp st(4), st
        fld dword ptr [edx + 0x30]
        faddp st(1), st
        fld dword ptr [edx + 0x34]
        faddp st(2), st
        fld dword ptr [edx + 0x38]
        faddp st(3), st
        fld dword ptr [edx + 0x3c]
        faddp st(4), st
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
        fstp w
    }

    if (!WithinEpsilon(w, 1.0f)) {
        FLOAT scale = 1.0f / w;
        out->x *= scale;
        out->y *= scale;
        out->z *= scale;
    }
    return out;
}
