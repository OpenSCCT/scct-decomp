// versus_d3dx_x3d_matrix_transformation.cpp -- D3DX 3DNow! matrix transformation routines

#include "d3dx_math_cpu_implementations.h"

// Constants of the D3DX 3DNow! math routines. Their names are not recovered.
extern "C" unsigned __int64 unk_10bec2e0;
extern "C" unsigned __int64 unk_10bec2f0;
extern "C" unsigned __int64 unk_10bec300;

// x3d_D3DXMatrixTransformation
// ORIGINAL-ASM: hand-scheduled 3DNow! code. femms sits between pop ebp and ret, which no
// compiler emits, so the body is kept as the instructions of a naked function. Labels
// are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixTransformation(D3DXMATRIX *out,
    const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
    const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter,
    const D3DXQUATERNION *rotation, const D3DXVECTOR3 *translation)
{
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc0
        mov edx, dword ptr [ebp + 0x14]
        mov ecx, dword ptr [ebp + 0x10]
        and esp, 0xfffffff8
        test edx, edx
        mov eax, dword ptr [ebp + 8]
        je L0c65
        test ecx, ecx
        je L0c27
        movq mm1, qword ptr [unk_10bec2e0]
        movq mm2, qword ptr [edx]
        movd mm4, dword ptr [edx + 8]
        pxor mm5, mm5
        movq mm3, mm2
        punpckldq mm2, mm5
        movq mm0, mm5
        punpckhdq mm5, mm3
        movq qword ptr [esp], mm2
        movq qword ptr [esp + 8], mm0
        movq qword ptr [esp + 0x10], mm5
        movq qword ptr [esp + 0x18], mm0
        movq qword ptr [esp + 0x20], mm0
        movq qword ptr [esp + 0x28], mm4
        movq qword ptr [esp + 0x30], mm0
        movq qword ptr [esp + 0x38], mm1
        lea eax, [esp + 0x40]
        movq mm0, qword ptr [ecx]
        movq mm1, qword ptr [ecx + 8]
        movq mm2, mm0
        movq mm3, mm0
        pfadd mm0, mm0
        movq mm4, mm1
        movq mm7, mm1
        pfadd mm1, mm1
        punpckhdq mm2, mm2
        movq mm5, mm0
        punpckhdq mm4, mm4
        pfmul mm3, mm0
        punpckldq mm1, mm0
        punpckldq mm7, mm7
        pfmul mm5, mm4
        movq mm6, mm1
        pfmul mm7, mm1
        pfmul mm1, mm2
        pxor mm0, mm0
        pfmul mm6, mm4
        movq mm2, mm1
        punpckhdq mm1, mm7
        punpckldq mm7, mm7
        punpckldq mm6, mm6
        movq qword ptr [eax + 0x30], mm0
        pfadd mm7, mm3
        pfacc mm3, mm3
        movq mm4, mm1
        punpckhdq mm6, mm5
        pfsubr mm3, qword ptr [unk_10bec300]
        pfsubr mm7, qword ptr [unk_10bec300]
        punpckldq mm3, mm0
        pfadd mm1, mm6
        movq qword ptr [eax + 0x28], mm3
        pfsub mm4, mm6
        movq mm3, mm2
        pfadd mm2, mm5
        pfsub mm3, mm5
        movq mm5, mm4
        punpckldq mm2, mm0
        movq mm6, mm1
        punpckldq mm4, mm7
        punpckldq mm1, mm1
        movq qword ptr [eax + 0x18], mm2
        punpckhdq mm5, mm0
        punpckldq mm0, qword ptr [unk_10bec300]
        movq qword ptr [eax + 8], mm5
        punpckhdq mm6, mm6
        movq qword ptr [eax + 0x10], mm4
        punpckhdq mm7, mm1
        punpckldq mm6, mm3
        movq qword ptr [eax], mm7
        movq qword ptr [eax + 0x20], mm6
        movq qword ptr [eax + 0x38], mm0
        mov edx, dword ptr [ebp + 0xc]
        test edx, edx
        je L080f
        movq mm0, qword ptr [esp + 0x40]
        movq mm1, qword ptr [esp + 0x50]
        movq mm3, qword ptr [esp + 0x68]
        movq mm4, qword ptr [esp + 0x78]
        movq mm2, mm0
        punpckldq mm0, mm1
        punpckhdq mm2, mm1
        movq mm5, mm3
        movq qword ptr [esp + 0x80], mm0
        movq qword ptr [esp + 0x90], mm2
        movq mm6, qword ptr [esp + 0x48]
        punpckldq mm3, mm4
        movq mm7, qword ptr [esp + 0x58]
        movq mm0, qword ptr [esp + 0x60]
        punpckhdq mm5, mm4
        movq mm1, mm6
        movq qword ptr [esp + 0xa8], mm3
        movq qword ptr [esp + 0xb8], mm5
        punpckldq mm6, mm7
        movq mm4, qword ptr [esp + 0x70]
        movq mm2, mm0
        punpckhdq mm1, mm7
        movq qword ptr [esp + 0xa0], mm6
        punpckhdq mm0, mm4
        punpckldq mm2, mm4
        movq qword ptr [esp + 0xb0], mm1
        movq qword ptr [esp + 0x98], mm0
        movq qword ptr [esp + 0x88], mm2
        mov eax, dword ptr [ebp + 8]
        movq mm3, qword ptr [edx]
        movd mm4, dword ptr [edx + 8]
        movd mm1, dword ptr [unk_10bec2f0]
        pxor mm0, mm0
        movq mm2, mm1
        punpckhdq mm2, mm2
        punpckldq mm2, mm1
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x10], mm2
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm1
        pfsub mm2, mm4
        pfsub mm0, mm3
        movq qword ptr [eax + 0x38], mm2
        movq qword ptr [eax + 0x30], mm0
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x80]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x90]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0xa0]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x88]
        movq mm7, qword ptr [esp + 0xb0]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x98]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0xa8]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0xb8]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x80]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x90]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0xa0]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x88]
        movq mm7, qword ptr [esp + 0xb0]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x98]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0xa8]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0xb8]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x80]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x90]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0xa0]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x88]
        movq mm7, qword ptr [esp + 0xb0]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x98]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0xa8]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0xb8]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x80]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x90]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0xa0]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x88]
        movq mm7, qword ptr [esp + 0xb0]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x98]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0xa8]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0xb8]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x40]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [eax + 0x30]
        movd mm2, dword ptr [edx + 8]
        movd mm3, dword ptr [eax + 0x38]
        pfadd mm0, mm1
        pfadd mm2, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm2
        jmp L0c97
    L080f:
        mov eax, dword ptr [ebp + 8]
        movq mm0, qword ptr [esp + 0x40]
        movq mm1, qword ptr [esp + 0x50]
        movq mm3, qword ptr [esp + 0x68]
        movq mm4, qword ptr [esp + 0x78]
        movq mm2, mm0
        punpckldq mm0, mm1
        punpckhdq mm2, mm1
        movq mm5, mm3
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 0x10], mm2
        movq mm6, qword ptr [esp + 0x48]
        punpckldq mm3, mm4
        movq mm7, qword ptr [esp + 0x58]
        movq mm0, qword ptr [esp + 0x60]
        punpckhdq mm5, mm4
        movq mm1, mm6
        movq qword ptr [eax + 0x28], mm3
        movq qword ptr [eax + 0x38], mm5
        punpckldq mm6, mm7
        movq mm4, qword ptr [esp + 0x70]
        movq mm2, mm0
        punpckhdq mm1, mm7
        movq qword ptr [eax + 0x20], mm6
        punpckhdq mm0, mm4
        punpckldq mm2, mm4
        movq qword ptr [eax + 0x30], mm1
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 8], mm2
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x40]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        jmp L0c97
    L0c27:
        movq mm1, qword ptr [unk_10bec2e0]
        movq mm2, qword ptr [edx]
        movd mm4, dword ptr [edx + 8]
        pxor mm5, mm5
        movq mm3, mm2
        punpckldq mm2, mm5
        movq mm0, mm5
        punpckhdq mm5, mm3
        movq qword ptr [eax], mm2
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x10], mm5
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm4
        movq qword ptr [eax + 0x30], mm0
        movq qword ptr [eax + 0x38], mm1
        jmp L0c97
    L0c65:
        movd mm1, dword ptr [unk_10bec2f0]
        pxor mm0, mm0
        movq mm2, mm1
        punpckhdq mm2, mm2
        punpckldq mm2, mm1
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x10], mm2
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm1
        movq qword ptr [eax + 0x30], mm0
        movq qword ptr [eax + 0x38], mm2
    L0c97:
        mov ecx, dword ptr [ebp + 0x1c]
        mov edx, dword ptr [ebp + 0x18]
        test ecx, ecx
        je L116a
        movq mm0, qword ptr [ecx]
        movq mm1, qword ptr [ecx + 8]
        movq mm2, mm0
        movq mm3, mm0
        pfadd mm0, mm0
        movq mm4, mm1
        movq mm7, mm1
        pfadd mm1, mm1
        punpckhdq mm2, mm2
        movq mm5, mm0
        punpckhdq mm4, mm4
        pfmul mm3, mm0
        punpckldq mm1, mm0
        punpckldq mm7, mm7
        pfmul mm5, mm4
        movq mm6, mm1
        pfmul mm7, mm1
        pfmul mm1, mm2
        pxor mm0, mm0
        pfmul mm6, mm4
        movq mm2, mm1
        punpckhdq mm1, mm7
        punpckldq mm7, mm7
        punpckldq mm6, mm6
        movq qword ptr [esp + 0x70], mm0
        pfadd mm7, mm3
        pfacc mm3, mm3
        movq mm4, mm1
        punpckhdq mm6, mm5
        pfsubr mm3, qword ptr [unk_10bec300]
        pfsubr mm7, qword ptr [unk_10bec300]
        punpckldq mm3, mm0
        pfadd mm1, mm6
        movq qword ptr [esp + 0x68], mm3
        pfsub mm4, mm6
        movq mm3, mm2
        pfadd mm2, mm5
        pfsub mm3, mm5
        movq mm5, mm4
        punpckldq mm2, mm0
        movq mm6, mm1
        punpckldq mm4, mm7
        punpckldq mm1, mm1
        movq qword ptr [esp + 0x58], mm2
        punpckhdq mm5, mm0
        punpckldq mm0, qword ptr [unk_10bec300]
        movq qword ptr [esp + 0x48], mm5
        punpckhdq mm6, mm6
        movq qword ptr [esp + 0x50], mm4
        punpckhdq mm7, mm1
        punpckldq mm6, mm3
        movq qword ptr [esp + 0x40], mm7
        movq qword ptr [esp + 0x60], mm6
        movq qword ptr [esp + 0x78], mm0
        test edx, edx
        je L0f94
        movq mm0, qword ptr [eax + 0x30]
        movd mm1, dword ptr [eax + 0x38]
        movq mm2, qword ptr [edx]
        movd mm3, dword ptr [edx + 8]
        pfsub mm0, mm2
        pfsub mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x40]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [eax + 0x30]
        movd mm1, dword ptr [eax + 0x38]
        movq mm2, qword ptr [edx]
        movd mm3, dword ptr [edx + 8]
        pfadd mm0, mm2
        pfadd mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
        jmp L116a
    L0f94:
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x40]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
    L116a:
        mov ecx, dword ptr [ebp + 0x20]
        test ecx, ecx
        je L1190
        movq mm0, qword ptr [eax + 0x30]
        movd mm1, dword ptr [eax + 0x38]
        movq mm2, qword ptr [ecx]
        movd mm3, dword ptr [ecx + 8]
        pfadd mm0, mm2
        pfadd mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
    L1190:
        mov esp, ebp
        pop ebp
        femms
        ret 0x1c
    }
}

// x3d_D3DXMatrixTransformation_K7
// ORIGINAL-ASM: hand-scheduled 3DNow! code. femms sits between pop ebp and ret, which no
// compiler emits, so the body is kept as the instructions of a naked function. Labels
// are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixTransformation_K7(D3DXMATRIX *out,
    const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
    const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter,
    const D3DXQUATERNION *rotation, const D3DXVECTOR3 *translation)
{
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc0
        mov edx, dword ptr [ebp + 0x14]
        mov ecx, dword ptr [ebp + 0x10]
        and esp, 0xfffffff8
        test edx, edx
        mov eax, dword ptr [ebp + 8]
        je L0c43
        test ecx, ecx
        je L0c05
        movq mm1, qword ptr [unk_10bec2e0]
        movq mm2, qword ptr [edx]
        movd mm4, dword ptr [edx + 8]
        pxor mm5, mm5
        movq mm3, mm2
        punpckldq mm2, mm5
        movq mm0, mm5
        punpckhdq mm5, mm3
        movq qword ptr [esp], mm2
        movq qword ptr [esp + 8], mm0
        movq qword ptr [esp + 0x10], mm5
        movq qword ptr [esp + 0x18], mm0
        movq qword ptr [esp + 0x20], mm0
        movq qword ptr [esp + 0x28], mm4
        movq qword ptr [esp + 0x30], mm0
        movq qword ptr [esp + 0x38], mm1
        lea eax, [esp + 0x40]
        movq mm0, qword ptr [ecx]
        movq mm1, qword ptr [ecx + 8]
        pswapd mm3, mm0
        movq mm6, mm0
        movq mm2, mm0
        pfadd mm0, mm0
        movq mm4, mm1
        punpckhdq mm6, mm1
        pfadd mm1, mm1
        movq mm5, mm0
        pfmul mm0, mm2
        punpckldq mm5, mm1
        pfmul mm2, mm1
        pfmul mm3, mm1
        pfmul mm1, mm4
        pfmul mm6, mm5
        movq mm4, mm0
        pfsubr mm0, qword ptr [unk_10bec300]
        movq mm5, mm1
        punpckldq mm1, mm1
        pfpnacc mm3, mm3
        pfacc mm4, mm4
        pfpnacc mm6, mm6
        pfpnacc mm2, mm2
        pfsub mm0, mm1
        pswapd mm5, mm2
        pfsubr mm4, qword ptr [unk_10bec300]
        pxor mm7, mm7
        movq mm1, mm0
        movq qword ptr [eax + 0x30], mm7
        punpckldq mm5, mm3
        punpckldq mm2, mm7
        punpckhdq mm4, mm7
        punpckhdq mm0, mm6
        movq qword ptr [eax + 0x20], mm5
        punpckhdq mm3, mm7
        movq qword ptr [eax + 8], mm2
        punpckldq mm6, mm1
        movq qword ptr [eax + 0x28], mm4
        punpckldq mm7, qword ptr [unk_10bec300]
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 0x10], mm6
        movq qword ptr [eax + 0x18], mm3
        movq qword ptr [eax + 0x38], mm7
        mov edx, dword ptr [ebp + 0xc]
        test edx, edx
        je L07ed
        movq mm0, qword ptr [esp + 0x40]
        movq mm1, qword ptr [esp + 0x50]
        movq mm3, qword ptr [esp + 0x68]
        movq mm4, qword ptr [esp + 0x78]
        movq mm2, mm0
        punpckldq mm0, mm1
        punpckhdq mm2, mm1
        movq mm5, mm3
        movq qword ptr [esp + 0x80], mm0
        movq qword ptr [esp + 0x90], mm2
        movq mm6, qword ptr [esp + 0x48]
        punpckldq mm3, mm4
        movq mm7, qword ptr [esp + 0x58]
        movq mm0, qword ptr [esp + 0x60]
        punpckhdq mm5, mm4
        movq mm1, mm6
        movq qword ptr [esp + 0xa8], mm3
        movq qword ptr [esp + 0xb8], mm5
        punpckldq mm6, mm7
        movq mm4, qword ptr [esp + 0x70]
        movq mm2, mm0
        punpckhdq mm1, mm7
        movq qword ptr [esp + 0xa0], mm6
        punpckhdq mm0, mm4
        punpckldq mm2, mm4
        movq qword ptr [esp + 0xb0], mm1
        movq qword ptr [esp + 0x98], mm0
        movq qword ptr [esp + 0x88], mm2
        mov eax, dword ptr [ebp + 8]
        movq mm3, qword ptr [edx]
        movd mm4, dword ptr [edx + 8]
        movd mm1, dword ptr [unk_10bec2f0]
        pxor mm0, mm0
        pswapd mm2, mm1
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x10], mm2
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm1
        pfsub mm2, mm4
        pfsub mm0, mm3
        movq qword ptr [eax + 0x38], mm2
        movq qword ptr [eax + 0x30], mm0
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x80]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x90]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0xa0]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x88]
        movq mm7, qword ptr [esp + 0xb0]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x98]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0xa8]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0xb8]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x80]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x90]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0xa0]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x88]
        movq mm7, qword ptr [esp + 0xb0]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x98]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0xa8]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0xb8]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x80]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x90]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0xa0]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x88]
        movq mm7, qword ptr [esp + 0xb0]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x98]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0xa8]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0xb8]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x80]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x90]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0xa0]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x88]
        movq mm7, qword ptr [esp + 0xb0]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x98]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0xa8]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0xb8]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x40]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [eax + 0x30]
        movd mm2, dword ptr [edx + 8]
        movd mm3, dword ptr [eax + 0x38]
        pfadd mm0, mm1
        pfadd mm2, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm2
        jmp L0c70
    L07ed:
        mov eax, dword ptr [ebp + 8]
        movq mm0, qword ptr [esp + 0x40]
        movq mm1, qword ptr [esp + 0x50]
        movq mm3, qword ptr [esp + 0x68]
        movq mm4, qword ptr [esp + 0x78]
        movq mm2, mm0
        punpckldq mm0, mm1
        punpckhdq mm2, mm1
        movq mm5, mm3
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 0x10], mm2
        movq mm6, qword ptr [esp + 0x48]
        punpckldq mm3, mm4
        movq mm7, qword ptr [esp + 0x58]
        movq mm0, qword ptr [esp + 0x60]
        punpckhdq mm5, mm4
        movq mm1, mm6
        movq qword ptr [eax + 0x28], mm3
        movq qword ptr [eax + 0x38], mm5
        punpckldq mm6, mm7
        movq mm4, qword ptr [esp + 0x70]
        movq mm2, mm0
        punpckhdq mm1, mm7
        movq qword ptr [eax + 0x20], mm6
        punpckhdq mm0, mm4
        punpckldq mm2, mm4
        movq qword ptr [eax + 0x30], mm1
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 8], mm2
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x10]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x20]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 8]
        movq mm7, qword ptr [esp + 0x30]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x18]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x28]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x38]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x40]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        jmp L0c70
    L0c05:
        movq mm1, qword ptr [unk_10bec2e0]
        movq mm2, qword ptr [edx]
        movd mm4, dword ptr [edx + 8]
        pxor mm5, mm5
        movq mm3, mm2
        punpckldq mm2, mm5
        movq mm0, mm5
        punpckhdq mm5, mm3
        movq qword ptr [eax], mm2
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x10], mm5
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm4
        movq qword ptr [eax + 0x30], mm0
        movq qword ptr [eax + 0x38], mm1
        jmp L0c70
    L0c43:
        movd mm1, dword ptr [unk_10bec2f0]
        pxor mm0, mm0
        pswapd mm2, mm1
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x10], mm2
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm1
        movq qword ptr [eax + 0x30], mm0
        movq qword ptr [eax + 0x38], mm2
    L0c70:
        mov ecx, dword ptr [ebp + 0x1c]
        mov edx, dword ptr [ebp + 0x18]
        test ecx, ecx
        je L1126
        movq mm0, qword ptr [ecx]
        movq mm1, qword ptr [ecx + 8]
        pswapd mm3, mm0
        movq mm6, mm0
        movq mm2, mm0
        pfadd mm0, mm0
        movq mm4, mm1
        punpckhdq mm6, mm1
        pfadd mm1, mm1
        movq mm5, mm0
        pfmul mm0, mm2
        punpckldq mm5, mm1
        pfmul mm2, mm1
        pfmul mm3, mm1
        pfmul mm1, mm4
        pfmul mm6, mm5
        movq mm4, mm0
        pfsubr mm0, qword ptr [unk_10bec300]
        movq mm5, mm1
        punpckldq mm1, mm1
        pfpnacc mm3, mm3
        pfacc mm4, mm4
        pfpnacc mm6, mm6
        pfpnacc mm2, mm2
        pfsub mm0, mm1
        pswapd mm5, mm2
        pfsubr mm4, qword ptr [unk_10bec300]
        pxor mm7, mm7
        movq mm1, mm0
        movq qword ptr [esp + 0x70], mm7
        punpckldq mm5, mm3
        punpckldq mm2, mm7
        punpckhdq mm4, mm7
        punpckhdq mm0, mm6
        movq qword ptr [esp + 0x60], mm5
        punpckhdq mm3, mm7
        movq qword ptr [esp + 0x48], mm2
        punpckldq mm6, mm1
        movq qword ptr [esp + 0x68], mm4
        punpckldq mm7, qword ptr [unk_10bec300]
        movq qword ptr [esp + 0x40], mm0
        movq qword ptr [esp + 0x50], mm6
        movq qword ptr [esp + 0x58], mm3
        movq qword ptr [esp + 0x78], mm7
        test edx, edx
        je L0f50
        movq mm0, qword ptr [eax + 0x30]
        movd mm1, dword ptr [eax + 0x38]
        movq mm2, qword ptr [edx]
        movd mm3, dword ptr [edx + 8]
        pfsub mm0, mm2
        pfsub mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x40]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
        movq mm0, qword ptr [eax + 0x30]
        movd mm1, dword ptr [eax + 0x38]
        movq mm2, qword ptr [edx]
        movd mm3, dword ptr [edx + 8]
        pfadd mm0, mm2
        pfadd mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
        jmp L1126
    L0f50:
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm4, qword ptr [esp + 0x40]
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x10]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x18]
        movq qword ptr [eax], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 8], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x20]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x28]
        movq qword ptr [eax + 0x10], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x18], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        movq mm0, qword ptr [eax + 0x30]
        pfadd mm3, mm2
        movq mm1, qword ptr [eax + 0x38]
        movq qword ptr [eax + 0x20], mm7
        movq mm4, qword ptr [esp + 0x40]
        movq qword ptr [eax + 0x28], mm3
        punpckhdq mm2, mm0
        movq mm5, qword ptr [esp + 0x50]
        punpckhdq mm3, mm1
        movq mm6, qword ptr [esp + 0x60]
        punpckldq mm0, mm0
        punpckldq mm1, mm1
        pfmul mm4, mm0
        punpckhdq mm2, mm2
        pfmul mm0, qword ptr [esp + 0x48]
        movq mm7, qword ptr [esp + 0x70]
        pfmul mm5, mm2
        punpckhdq mm3, mm3
        pfmul mm2, qword ptr [esp + 0x58]
        pfadd mm5, mm4
        pfmul mm6, mm1
        pfadd mm2, mm0
        pfmul mm1, qword ptr [esp + 0x68]
        pfadd mm6, mm5
        pfmul mm7, mm3
        pfadd mm2, mm1
        pfmul mm3, qword ptr [esp + 0x78]
        pfadd mm7, mm6
        pfadd mm3, mm2
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm3
    L1126:
        mov ecx, dword ptr [ebp + 0x20]
        test ecx, ecx
        je L114c
        movq mm0, qword ptr [eax + 0x30]
        movd mm1, dword ptr [eax + 0x38]
        movq mm2, qword ptr [ecx]
        movd mm3, dword ptr [ecx + 8]
        pfadd mm0, mm2
        pfadd mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
    L114c:
        mov esp, ebp
        pop ebp
        femms
        ret 0x1c
    }
}
