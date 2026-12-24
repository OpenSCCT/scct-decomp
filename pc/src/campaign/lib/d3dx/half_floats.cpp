// half_floats.cpp -- D3DX 9: numbers of 32 bits to numbers of 16 bits and back (d3dxmath.obj)

#include "math_functions.h"

// c_D3DXFloat32To16Array: rounds to the nearest number with 10 bits of fraction.
// Numbers that are too large become the largest one.
D3DXFLOAT16 *__stdcall c_D3DXFloat32To16Array(D3DXFLOAT16 *out, const FLOAT *in, UINT count)
{
    for (UINT i = 0; i < count; i++) {
        DWORD bits = *(const DWORD *)&in[i];
        DWORD sign = (bits & 0x80000000) >> 16;

        bits &= 0x7fffffff;

        DWORD half;
        if (bits > 0x47ffefff) {
            half = sign | 0x7fff;
        } else {
            DWORD rounded;

            if (bits < 0x38800000) {
                DWORD shift = 113 - (bits >> 23);

                bits = ((bits & 0x7fffff) | 0x800000) >> shift;
                rounded = bits + 0xfff + ((bits >> 13) & 1);
            } else {
                rounded = bits + 0xc8000fff + ((bits >> 13) & 1);
            }
            half = sign | (rounded >> 13);
        }
        out[i].value = (_WORD)half;
    }
    return out;
}

// c_D3DXFloat16To32Array: the same numbers with 23 bits of fraction.
FLOAT *__stdcall c_D3DXFloat16To32Array(FLOAT *out, const D3DXFLOAT16 *in, UINT count)
{
    for (UINT i = 0; i < count; i++) {
        _WORD half = in[i].value;
        int value = half;
        DWORD bits;

        if (!(value & ~0x83ff)) {
            if (half & 0x3ff) {
                DWORD exponent = -14;
                DWORD fraction = value & 0x3ff;

                while (!(fraction & 0x400)) {
                    exponent--;
                    fraction <<= 1;
                }
                fraction &= ~0x400;
                bits = ((value & ~0x7fff) << 16) | ((exponent + 127) << 23) | (fraction << 13);
            } else {
                bits = (value & ~0x7fff) << 16;
            }
        } else {
            bits = ((value & ~0x7fff) << 16) | ((((half >> 10) & 0x1f) - 15 + 127) << 23)
                | ((value & 0x3ff) << 13);
        }
        *(DWORD *)&out[i] = bits;
    }
    return out;
}
