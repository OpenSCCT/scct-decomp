// versus_d3dx_x86_matrix_multiply.cpp -- D3DX x87 matrix product routines

#include "d3dx_math_cpu_implementations.h"

// x86_D3DXMatrixMultiply
// The products are hand-scheduled x87 code in __asm blocks; the aliasing checks around them are C++.
D3DXMATRIX *__stdcall x86_D3DXMatrixMultiply(D3DXMATRIX *output, const D3DXMATRIX *left,
    const D3DXMATRIX *right)
{
    D3DXMATRIX temp;

    if (right == output) {
        if (left != output) {
            __asm {
                mov ebx, output
                mov ecx, left
                mov edx, right
                mov edi, -4
            column_in_place:
                mov esi, -16
                fld dword ptr [edx + edi*4 + 0x10]
                fld dword ptr [edx + edi*4 + 0x20]
                fld dword ptr [edx + edi*4 + 0x30]
                fld dword ptr [edx + edi*4 + 0x40]
            element_in_place:
                fld st(3)
                fmul dword ptr [ecx + esi*4 + 0x40]
                fld st(3)
                fmul dword ptr [ecx + esi*4 + 0x44]
                fld st(3)
                fmul dword ptr [ecx + esi*4 + 0x48]
                fld st(3)
                fmul dword ptr [ecx + esi*4 + 0x4c]
                fxch st(3)
                faddp st(1), st
                fxch st(2)
                faddp st(1), st
                faddp st(1), st
                fstp dword ptr [ebx + esi*4 + 0x40]
                add esi, 4
                jne element_in_place
                ffree st(3)
                ffree st(2)
                ffree st(1)
                ffree st(0)
                lea ebx, [ebx + 4]
                inc edi
                jne column_in_place
            }
            return output;
        }
        temp = *right;
        right = &temp;
    }
    __asm {
        mov ebx, output
        mov ecx, left
        mov edx, right
        mov edi, -4
    row:
        mov esi, -4
        fld dword ptr [ecx]
        fld dword ptr [ecx + 4]
        fld dword ptr [ecx + 8]
        fld dword ptr [ecx + 0xc]
    element:
        fld st(3)
        fmul dword ptr [edx + esi*4 + 0x10]
        fld st(3)
        fmul dword ptr [edx + esi*4 + 0x20]
        fld st(3)
        fmul dword ptr [edx + esi*4 + 0x30]
        fld st(3)
        fmul dword ptr [edx + esi*4 + 0x40]
        fxch st(3)
        faddp st(1), st
        fxch st(2)
        faddp st(1), st
        faddp st(1), st
        fstp dword ptr [ebx + esi*4 + 0x10]
        inc esi
        jne element
        ffree st(3)
        ffree st(2)
        ffree st(1)
        ffree st(0)
        lea ecx, [ecx + 0x10]
        lea ebx, [ebx + 0x10]
        inc edi
        jne row
    }
    return output;
}

// x86_D3DXMatrixMultiplyTranspose
// The product is hand-scheduled x87 code in an __asm block, which stores through output; the
// aliasing check and the copy around it are C++.
D3DXMATRIX *__stdcall x86_D3DXMatrixMultiplyTranspose(D3DXMATRIX *output, const D3DXMATRIX *left,
    const D3DXMATRIX *right)
{
    D3DXMATRIX temp;
    D3DXMATRIX *result = (output == left || output == right) ? &temp : output;

    __asm {
        mov eax, output
        mov ecx, left
        mov edx, right
        mov edi, -4
    row:
        mov esi, -4
        lea ebx, [eax + edi*4 + 0x10]
        fld dword ptr [ecx]
        fld dword ptr [ecx + 4]
        fld dword ptr [ecx + 8]
        fld dword ptr [ecx + 0xc]
    element:
        fld st(3)
        fmul dword ptr [edx + esi*4 + 0x10]
        fld st(3)
        fmul dword ptr [edx + esi*4 + 0x20]
        fld st(3)
        fmul dword ptr [edx + esi*4 + 0x30]
        fld st(3)
        fmul dword ptr [edx + esi*4 + 0x40]
        fxch st(3)
        faddp st(1), st
        fxch st(2)
        faddp st(1), st
        faddp st(1), st
        fstp dword ptr [ebx]
        lea ebx, [ebx + 0x10]
        inc esi
        jne element
        ffree st(3)
        ffree st(2)
        ffree st(1)
        ffree st(0)
        lea ecx, [ecx + 0x10]
        inc edi
        jne row
    }
    if (result != output) {
        *output = *result;
    }
    return output;
}
