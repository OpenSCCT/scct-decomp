// versus_d3dx_x86_vec3_normalize.cpp -- D3DX x87 vector normalization routine

#include "d3dx_math_cpu_implementations.h"

// Reciprocal square root table of the D3DX math routines, two floats per entry. Its name is
// not recovered.
extern "C" float unk_10c3c900[];

// x86_D3DXVec3Normalize
// The body is hand-scheduled x87 and integer code in one __asm block; scale also holds the
// integer bit patterns the table lookup builds.
D3DXVECTOR3 *__stdcall x86_D3DXVec3Normalize(D3DXVECTOR3 *output, const D3DXVECTOR3 *vector)
{
    float lengthSquared;
    float scale;

    __asm {
        mov ecx, output
        mov edx, vector
        fld dword ptr [edx]
        fmul dword ptr [edx]
        fld dword ptr [edx + 4]
        fmul dword ptr [edx + 4]
        fld dword ptr [edx + 8]
        fmul dword ptr [edx + 8]
        fxch st(2)
        faddp st(1), st
        faddp st(1), st
        fst lengthSquared
        mov eax, lengthSquared
        test eax, eax
        jne not_zero
        ffree st(0)
        mov dword ptr [ecx], eax
        mov dword ptr [ecx + 4], eax
        mov dword ptr [ecx + 8], eax
        jmp done
    not_zero:
        fld1
        fsubp st(1), st
        fstp scale
        mov eax, scale
        and eax, 0x7fffffff
        cmp eax, 0x3727c5ac
        jg not_unit
        cmp ecx, edx
        je done
        mov eax, dword ptr [edx]
        mov dword ptr [ecx], eax
        mov eax, dword ptr [edx + 4]
        mov dword ptr [ecx + 4], eax
        mov eax, dword ptr [edx + 8]
        mov dword ptr [ecx + 8], eax
        jmp done
    not_unit:
        mov eax, lengthSquared
        mov edi, eax
        shr edi, 0xc
        and eax, 0xffffff
        and edi, 0xff8
        or eax, 0x3f000000
        mov scale, eax
        fld scale
        fmul dword ptr [edi + unk_10c3c900]
        mov eax, 0xbeffffff
        sub eax, lengthSquared
        fadd dword ptr [edi + unk_10c3c900 + 4]
        shr eax, 1
        and eax, 0xff800000
        mov scale, eax
        fmul scale
        fld dword ptr [edx]
        fmul st, st(1)
        fld dword ptr [edx + 4]
        fmul st, st(2)
        fld dword ptr [edx + 8]
        fmul st, st(3)
        fxch st(2)
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
        fstp st(0)
        jmp done
    done:
    }
    return output;
}
