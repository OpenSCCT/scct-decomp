// versus_d3dx_x86_vector_transform.cpp -- D3DX x87 vector transformation routines

#include "d3dx_math_cpu_implementations.h"

// x86_D3DXVec2Transform
// Verbatim, not a match: the original is a C++ function with one block of hand-scheduled x87 code.
// The reload of the result pointer at the end is its return statement, which the compiler places
// after the block although ecx still holds the pointer.
__declspec(naked) D3DXVECTOR4 *__stdcall x86_D3DXVec2Transform(D3DXVECTOR4 *out,
    const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix)
{
    __asm {
        mov eax, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 4]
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
        fstp dword ptr [ecx + 0xc]
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x86_D3DXVec2TransformNormal
// Verbatim, not a match: the original is a C++ function with one block of hand-scheduled x87 code.
// The reload of the result pointer at the end is its return statement, which the compiler places
// after the block although ecx still holds the pointer.
__declspec(naked) D3DXVECTOR2 *__stdcall x86_D3DXVec2TransformNormal(D3DXVECTOR2 *out,
    const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix)
{
    __asm {
        mov eax, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 4]
        fld dword ptr [eax]
        fmul dword ptr [edx]
        fld dword ptr [eax]
        fmul dword ptr [edx + 4]
        fxch st(1)
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x10]
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x14]
        fxch st(1)
        faddp st(2), st
        faddp st(2), st
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x86_D3DXVec3Transform
// Verbatim, not a match: the original is a C++ function with one block of hand-scheduled x87 code.
// The reload of the result pointer at the end is its return statement, which the compiler places
// after the block although ecx still holds the pointer.
__declspec(naked) D3DXVECTOR4 *__stdcall x86_D3DXVec3Transform(D3DXVECTOR4 *out,
    const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    __asm {
        mov eax, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 4]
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
        fstp dword ptr [ecx + 0xc]
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x86_D3DXVec3TransformNormal
// Verbatim, not a match: the original is a C++ function with one block of hand-scheduled x87 code.
// The reload of the result pointer at the end is its return statement, which the compiler places
// after the block although ecx still holds the pointer.
__declspec(naked) D3DXVECTOR3 *__stdcall x86_D3DXVec3TransformNormal(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix)
{
    __asm {
        mov eax, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 4]
        fld dword ptr [eax]
        fmul dword ptr [edx]
        fld dword ptr [eax]
        fmul dword ptr [edx + 4]
        fld dword ptr [eax]
        fmul dword ptr [edx + 8]
        fxch st(2)
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x10]
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x14]
        fld dword ptr [eax + 4]
        fmul dword ptr [edx + 0x18]
        fxch st(2)
        faddp st(3), st
        faddp st(3), st
        faddp st(3), st
        fld dword ptr [eax + 8]
        fmul dword ptr [edx + 0x20]
        fld dword ptr [eax + 8]
        fmul dword ptr [edx + 0x24]
        fld dword ptr [eax + 8]
        fmul dword ptr [edx + 0x28]
        fxch st(2)
        faddp st(3), st
        faddp st(3), st
        faddp st(3), st
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x86_D3DXVec4Transform
// Verbatim, not a match: the original is a C++ function with one block of hand-scheduled x87 code.
// The reload of the result pointer at the end is its return statement, which the compiler places
// after the block although ecx still holds the pointer.
__declspec(naked) D3DXVECTOR4 *__stdcall x86_D3DXVec4Transform(D3DXVECTOR4 *out,
    const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix)
{
    __asm {
        mov eax, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 4]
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
        fld dword ptr [eax + 0xc]
        fmul dword ptr [edx + 0x30]
        fld dword ptr [eax + 0xc]
        fmul dword ptr [edx + 0x38]
        fld dword ptr [eax + 0xc]
        fmul dword ptr [edx + 0x34]
        fld dword ptr [eax + 0xc]
        fmul dword ptr [edx + 0x3c]
        fxch st(3)
        faddp st(4), st
        faddp st(4), st
        faddp st(4), st
        faddp st(4), st
        fstp dword ptr [ecx]
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
        fstp dword ptr [ecx + 0xc]
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}
