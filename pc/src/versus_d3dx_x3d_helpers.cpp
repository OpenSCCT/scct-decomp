// versus_d3dx_x3d_helpers.cpp -- D3DX 3DNow! math helper routines

#include "d3dx_math_cpu_implementations.h"
#include "versus_d3dx_x3d_inline_helpers.h"

// Constants of the D3DX 3DNow! math routines. Their names are not recovered.
extern "C" unsigned __int64 unk_10bec2f0;
extern "C" unsigned __int64 unk_10c3e898;
extern "C" unsigned __int64 unk_10c3e89c;
extern "C" unsigned __int64 unk_10c3e8a8;
extern "C" unsigned __int64 unk_10c3e8ac;
extern "C" unsigned __int64 unk_10c3e8b4;
extern "C" unsigned __int64 unk_10c3e8c8;
extern "C" unsigned __int64 unk_10c3e8cc;
extern "C" unsigned __int64 unk_10c3e8d0;
extern "C" unsigned __int64 unk_10c3e8d4;
extern "C" unsigned __int64 unk_10c3e8d8;
extern "C" unsigned __int64 unk_10c3e8dc;
extern "C" unsigned __int64 unk_10c3e8e0;
extern "C" unsigned __int64 unk_10c3e8e4;
extern "C" unsigned __int64 unk_10c3e8e8;
extern "C" unsigned __int64 unk_10c3e8ec;
extern "C" unsigned __int64 unk_10c3e8f0;
extern "C" unsigned __int64 unk_10c3e8f4;
extern "C" unsigned __int64 unk_10c3e8f8;

// Helpers of the D3DX 3DNow! math routines. Their names and signatures are not recovered.
extern "C" void sub_10b97ac0();
extern "C" void sub_10b97bc0();

// x3d_D3DXMatrixIdentity
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *x3d_D3DXMatrixIdentity(D3DXMATRIX *out)
{
    __asm {
        movd mm1, dword ptr [unk_10bec2f0]
        mov eax, dword ptr [esp + 4]
        pxor mm0, mm0
        movq mm2, mm1
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x18], mm0
        punpckhdq mm2, mm2
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm1
        punpckldq mm2, mm1
        movq qword ptr [eax + 0x30], mm0
        movq qword ptr [eax + 0x10], mm2
        movq qword ptr [eax + 0x38], mm2
        femms
        ret
    }
}

// x3d_D3DXMatrixInverse_inline
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixInverse_inline(D3DXMATRIX *out,
    FLOAT *determinant, const D3DXMATRIX *matrix)
{
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x44
        mov edx, dword ptr [ebp + 0x10]
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [edx + 0x10]
        movq mm2, qword ptr [edx + 0x20]
        movq mm4, mm0
        movq mm5, mm0
        movq mm6, mm1
        movq mm7, mm1
        punpckhdq mm4, mm4
        punpckldq mm6, mm2
        punpckldq mm5, mm5
        punpckhdq mm7, mm2
        pfmul mm4, mm6
        pfmul mm5, mm7
        movq mm3, qword ptr [edx + 0x30]
        movq mm7, mm0
        pfsub mm5, mm4
        punpckldq mm0, mm1
        punpckhdq mm7, mm1
        movq mm6, mm3
        movq mm4, mm3
        punpckhdq mm3, mm3
        punpckhdq mm6, mm2
        punpckldq mm4, mm2
        punpckhdq mm1, mm2
        pfmul mm6, mm0
        punpckhdq mm0, mm4
        pfmul mm7, mm4
        punpckldq mm4, mm4
        pfmul mm0, mm3
        pfmul mm1, mm4
        pfsub mm6, mm7
        pfsubr mm1, mm0
        movq mm0, qword ptr [edx + 0x38]
        movq mm2, mm6
        movq mm4, mm1
        movq mm7, qword ptr [edx + 0x28]
        punpckhdq mm2, mm2
        movq mm3, mm1
        punpckhdq mm4, mm4
        pfmul mm2, mm0
        punpckldq mm3, mm3
        pfmul mm4, qword ptr [edx + 0x18]
        pfmul mm3, mm7
        pfadd mm2, mm4
        movq mm4, mm6
        pfsub mm2, mm3
        movq mm3, mm1
        punpckldq mm4, mm4
        movq qword ptr [ebp - 0x3c], mm2
        movq mm2, mm5
        punpckhdq mm3, mm3
        punpckhdq mm2, mm2
        pfmul mm3, qword ptr [edx + 8]
        pfmul mm2, mm0
        pfmul mm4, mm7
        pfsub mm2, mm4
        pfadd mm2, mm3
        movq qword ptr [ebp - 0x2c], mm2
        movq mm2, mm5
        movq mm3, mm6
        punpckldq mm1, mm1
        punpckldq mm2, mm2
        punpckldq mm3, mm3
        pfmul mm1, qword ptr [edx + 8]
        pfmul mm0, mm2
        pfmul mm3, qword ptr [edx + 0x18]
        pfadd mm0, mm1
        pfsub mm0, mm3
        movq qword ptr [ebp - 0x1c], mm0
        punpckhdq mm5, mm5
        punpckhdq mm6, mm6
        pfmul mm2, mm7
        pfmul mm5, qword ptr [edx + 0x18]
        pfmul mm6, qword ptr [edx + 8]
        pfsub mm2, mm5
        pfadd mm2, mm6
        movq qword ptr [ebp - 0xc], mm2
        movq mm0, qword ptr [edx + 8]
        movq mm1, qword ptr [edx + 0x18]
        movq mm2, qword ptr [edx + 0x28]
        movq mm4, mm0
        movq mm5, mm0
        movq mm6, mm1
        movq mm7, mm1
        punpckhdq mm4, mm4
        punpckldq mm6, mm2
        punpckldq mm5, mm5
        punpckhdq mm7, mm2
        pfmul mm4, mm6
        pfmul mm5, mm7
        movq mm3, qword ptr [edx + 0x38]
        movq mm7, mm0
        pfsub mm5, mm4
        punpckldq mm0, mm1
        punpckhdq mm7, mm1
        movq mm6, mm3
        movq mm4, mm3
        punpckhdq mm3, mm3
        punpckhdq mm6, mm2
        punpckldq mm4, mm2
        punpckhdq mm1, mm2
        pfmul mm6, mm0
        punpckhdq mm0, mm4
        pfmul mm7, mm4
        punpckldq mm4, mm4
        pfmul mm0, mm3
        pfmul mm1, mm4
        pfsub mm6, mm7
        pfsubr mm1, mm0
        movq mm0, qword ptr [edx + 0x30]
        movq mm4, mm1
        movq mm3, mm1
        movq mm7, qword ptr [edx + 0x20]
        movq mm2, mm6
        punpckhdq mm4, mm4
        punpckldq mm3, mm3
        punpckhdq mm2, mm2
        pfmul mm4, qword ptr [edx + 0x10]
        pfmul mm2, mm0
        pfmul mm3, mm7
        pfadd mm2, mm4
        pfsub mm2, mm3
        movq qword ptr [ebp - 0x44], mm2
        movq mm3, mm1
        movq mm4, mm6
        movq mm2, mm5
        punpckhdq mm3, mm3
        punpckldq mm4, mm4
        punpckhdq mm2, mm2
        pfmul mm3, qword ptr [edx]
        pfmul mm2, mm0
        pfmul mm4, mm7
        pfsub mm2, mm4
        pfadd mm2, mm3
        movq qword ptr [ebp - 0x34], mm2
        movq mm4, mm0
        movq mm2, mm5
        movq mm3, mm6
        punpckldq mm1, mm1
        punpckldq mm2, mm2
        punpckldq mm3, mm3
        pfmul mm1, qword ptr [edx]
        pfmul mm0, mm2
        pfmul mm3, qword ptr [edx + 0x10]
        pfadd mm0, mm1
        pfsub mm0, mm3
        movq qword ptr [ebp - 0x24], mm0
        punpckhdq mm5, mm5
        punpckhdq mm6, mm6
        pfmul mm2, mm7
        pfmul mm5, qword ptr [edx + 0x10]
        pfmul mm6, qword ptr [edx]
        pfsub mm2, mm5
        pfadd mm2, mm6
        movq qword ptr [ebp - 0x14], mm2
        punpckldq mm7, mm4
        movq mm3, qword ptr [edx]
        punpckhdq mm0, mm2
        pfmul mm7, qword ptr [unk_10bec2f0]
        movq mm1, qword ptr [ebp - 0x44]
        punpckldq mm3, qword ptr [edx + 0x10]
        punpckhdq mm1, qword ptr [ebp - 0x34]
        pfmul mm3, qword ptr [unk_10bec2f0]
        pfmul mm0, mm7
        pfmul mm3, mm1
        pfadd mm0, mm3
        mov eax, dword ptr [ebp + 0xc]
        pfacc mm0, mm0
        test eax, eax
        movq mm4, mm0
        je L0272
        movd dword ptr [eax], mm0
    L0272:
        pfrcp mm1, mm0
        pxor mm3, mm3
        punpckldq mm0, mm0
        pfcmpeq mm3, mm4
        pfrcpit1 mm0, mm1
        pfrcpit2 mm0, mm1
        movd eax, mm3
        pfmul mm0, qword ptr [unk_10bec2f0]
        test eax, eax
        movq mm1, mm0
        punpckldq mm2, mm1
        punpckhdq mm1, mm2
        jne L032a
        mov eax, dword ptr [ebp + 8]
        movq mm2, qword ptr [ebp - 0x44]
        movq mm5, qword ptr [ebp - 0x3c]
        movq mm3, qword ptr [ebp - 0x34]
        movq mm6, qword ptr [ebp - 0x2c]
        pfmul mm2, mm1
        pfmul mm3, mm0
        pfmul mm5, mm1
        pfmul mm6, mm0
        movq mm4, mm2
        movq mm7, mm5
        punpckhdq mm2, mm3
        punpckldq mm4, mm3
        punpckhdq mm5, mm6
        punpckldq mm7, mm6
        movq qword ptr [eax], mm2
        movq qword ptr [eax + 0x10], mm4
        movq qword ptr [eax + 0x20], mm5
        movq qword ptr [eax + 0x30], mm7
        movq mm2, qword ptr [ebp - 0x24]
        movq mm5, qword ptr [ebp - 0x1c]
        movq mm3, qword ptr [ebp - 0x14]
        movq mm6, qword ptr [ebp - 0xc]
        pfmul mm2, mm1
        pfmul mm3, mm0
        pfmul mm5, mm1
        pfmul mm6, mm0
        movq mm4, mm2
        movq mm7, mm5
        punpckhdq mm2, mm3
        punpckldq mm4, mm3
        punpckhdq mm5, mm6
        punpckldq mm7, mm6
        movq qword ptr [eax + 8], mm2
        movq qword ptr [eax + 0x18], mm4
        movq qword ptr [eax + 0x28], mm5
        movq qword ptr [eax + 0x38], mm7
    L032a:
        mov dword ptr [ebp - 4], eax
        mov eax, dword ptr [ebp - 4]
        leave
        ret 0xc
    }
}

// x3d_D3DXVec3TransformCoord_inline
// Transforms a vector with w = 1 and divides it by the new w.
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3TransformCoord_inline(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    __asm {
        femms
        mov eax, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 4]
        movq mm0, qword ptr [eax]
        movq mm1, mm0
        punpckldq mm0, mm0
        punpckhdq mm1, mm1
        movd mm2, dword ptr [eax + 8]
        punpckldq mm2, mm2
        movq mm3, mm0
        pfmul mm0, qword ptr [edx]
        movq mm4, mm1
        pfmul mm1, qword ptr [edx + 0x10]
        movq mm5, mm2
        pfmul mm2, qword ptr [edx + 0x20]
        pfadd mm0, qword ptr [edx + 0x30]
        pfmul mm3, qword ptr [edx + 8]
        pfadd mm1, mm2
        pfmul mm4, qword ptr [edx + 0x18]
        pfmul mm5, qword ptr [edx + 0x28]
        pfadd mm3, qword ptr [edx + 0x38]
        pfadd mm0, mm1
        pfadd mm4, mm5
        pfadd mm3, mm4
        movq mm5, mm3
        punpckhdq mm5, mm5
        pfrcp mm4, mm5
        pfrcpit1 mm5, mm4
        pfrcpit2 mm5, mm4
        pfmul mm0, mm5
        pfmul mm3, mm5
        movq qword ptr [ecx], mm0
        movd dword ptr [ecx + 8], mm3
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x3d_D3DXMatrixMultiply_inline
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixMultiply_inline(D3DXMATRIX *out,
    const D3DXMATRIX *left, const D3DXMATRIX *right)
{
    __asm {
        mov ecx, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0xc]
        mov eax, dword ptr [esp + 4]
        movq mm0, qword ptr [ecx]
        movq mm1, qword ptr [ecx + 8]
        movq mm4, qword ptr [edx]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [edx + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [edx + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [edx + 8]
        movq mm7, qword ptr [edx + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [edx + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [edx + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [edx + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [ecx + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [ecx + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [edx]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [edx + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [edx + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [edx + 8]
        movq mm7, qword ptr [edx + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [edx + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [edx + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [edx + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [ecx + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [ecx + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [edx]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [edx + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [edx + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [edx + 8]
        movq mm7, qword ptr [edx + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [edx + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [edx + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [edx + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [ecx + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [ecx + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [edx]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [edx + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [edx + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [edx + 8]
        movq mm7, qword ptr [edx + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [edx + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [edx + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [edx + 0x38]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// sub_10b97ac0 (name not recovered)
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
extern "C" __declspec(naked) void sub_10b97ac0()
{
    __asm {
        movd mm7, dword ptr [unk_10c3e898]
        movd mm6, dword ptr [unk_10c3e898]
        movd mm5, dword ptr [unk_10c3e89c]
        pand mm7, mm0
        pand mm6, mm1
        psrld mm7, 1
        por mm7, mm6
        pand mm1, mm5
        pand mm0, mm5
        movq mm6, mm1
        movq mm2, mm0
        pcmpgtd mm6, mm0
        pfmax mm0, mm1
        pslld mm6, 0x1f
        pfmin mm1, mm2
        pfrcp mm2, mm0
        movd mm5, dword ptr [unk_10c3e8d8]
        pfrcpit1 mm0, mm2
        movd mm4, dword ptr [unk_10c3e8dc]
        pfrcpit2 mm0, mm2
        movd mm3, dword ptr [unk_10c3e8d0]
        pfmul mm0, mm1
        movq mm1, mm0
        pfmul mm0, mm0
        pfadd mm3, mm0
        pfmul mm4, mm0
        movd mm2, dword ptr [unk_10c3e8cc]
        pfmul mm3, mm0
        pfadd mm4, mm5
        movd mm5, dword ptr [unk_10c3e8d4]
        pfadd mm3, mm2
        pfmul mm4, mm0
        movd mm2, dword ptr [unk_10c3e8c8]
        pfmul mm3, mm0
        pfadd mm4, mm5
        pfadd mm3, mm2
        pfmul mm0, mm4
        movq mm4, mm7
        pfmul mm0, mm1
        pfrcp mm5, mm3
        pslld mm7, 1
        pfrcpit1 mm3, mm5
        pfrcpit2 mm3, mm5
        movq mm5, mm7
        pxor mm7, mm6
        pfmul mm0, mm3
        movd mm3, dword ptr [unk_10c3e8f8]
        pxor mm5, mm3
        psrad mm6, 0x1f
        pfadd mm0, mm1
        pandn mm6, mm5
        movd mm1, dword ptr [unk_10c3e898]
        pfsub mm6, mm3
        por mm0, mm7
        pand mm1, mm4
        pfadd mm0, mm6
        por mm0, mm1
        ret
    }
}

// sub_10b97bc0 (name not recovered)
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
extern "C" __declspec(naked) void sub_10b97bc0()
{
    __asm {
        movd mm6, dword ptr [unk_10c3e898]
        movd mm7, dword ptr [unk_10c3e89c]
        movd mm4, dword ptr [unk_10c3e8ac]
        pand mm6, mm0
        movd mm5, dword ptr [unk_10c3e8a8]
        pand mm0, mm7
        movq mm3, mm0
        pcmpgtd mm3, mm5
        movq mm5, mm0
        pfmul mm0, mm4
        movd mm2, dword ptr [unk_10c3e8e0]
        pfsubr mm0, mm4
        pfrsqrt mm7, mm0
        movq mm1, mm7
        pfmul mm7, mm7
        pcmpgtd mm2, mm5
        pfrsqit1 mm7, mm0
        movd mm4, dword ptr [unk_10c3e8f0]
        pfrcpit2 mm7, mm1
        pfmul mm7, mm0
        movq mm0, mm2
        pand mm5, mm2
        pandn mm0, mm7
        movd mm7, dword ptr [unk_10c3e8e8]
        por mm0, mm5
        movq mm1, mm0
        pfmul mm0, mm0
        movd mm5, dword ptr [unk_10c3e8e4]
        pfmul mm7, mm0
        pfadd mm4, mm0
        pfadd mm7, mm5
        movd mm5, dword ptr [unk_10c3e8ec]
        pfmul mm7, mm0
        pfmul mm0, mm4
        pfadd mm0, mm5
        pfmul mm7, mm1
        pfrcp mm4, mm0
        pfrcpit1 mm0, mm4
        movd mm5, dword ptr [unk_10c3e8f8]
        pfrcpit2 mm0, mm4
        pfmul mm0, mm7
        movq mm4, mm2
        pandn mm2, mm5
        movd mm5, dword ptr [unk_10c3e8f4]
        movq mm7, mm4
        pxor mm2, mm6
        pfadd mm1, mm0
        movd mm0, dword ptr [unk_10c3e8b4]
        pfadd mm2, mm5
        pslld mm7, 0x1f
        pandn mm4, mm1
        pxor mm7, mm6
        pfadd mm1, mm4
        pand mm0, mm3
        por mm1, mm7
        pfadd mm2, mm1
        pandn mm3, mm2
        por mm0, mm3
        ret
    }
}
