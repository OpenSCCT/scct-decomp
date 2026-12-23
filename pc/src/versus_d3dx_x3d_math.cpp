// versus_d3dx_x3d_math.cpp -- D3DX 3DNow! math routines

#include "d3dx_math_cpu_implementations.h"

// Constants of the D3DX 3DNow! math routines. Their names are not recovered.
extern "C" unsigned __int64 unk_10bec2e0;
extern "C" unsigned __int64 unk_10bec2f0;
extern "C" unsigned __int64 unk_10bec300;
extern "C" unsigned __int64 unk_10bec308;
extern "C" unsigned __int64 unk_10bec310;
extern "C" unsigned __int64 unk_10bec318;
extern "C" unsigned __int64 unk_10bec320;
extern "C" unsigned __int64 unk_10bec338;
extern "C" unsigned __int64 unk_10bec340;
extern "C" unsigned __int64 unk_10bec348;
extern "C" unsigned __int64 unk_10bec350;
extern "C" unsigned __int64 unk_10bec368;
extern "C" unsigned __int64 unk_10bec370;
extern "C" unsigned __int64 unk_10bec378;
extern "C" unsigned __int64 unk_10bec380;
extern "C" unsigned __int64 unk_10bec388;
extern "C" unsigned __int64 unk_10bec390;
extern "C" unsigned __int64 unk_10bec398;
extern "C" unsigned __int64 unk_10bec3a0;
extern "C" unsigned __int64 unk_10bec3c0;
extern "C" unsigned __int64 unk_10bec3c8;
extern "C" unsigned __int64 unk_10bec3d0;
extern "C" unsigned __int64 unk_10bec3d8;
extern "C" unsigned __int64 unk_10bec3e0;
extern "C" unsigned __int64 unk_10bec3e8;

// Jump tables of x3d_D3DXVec3Project, x3d_D3DXVec3Unproject and x3d_D3DXVec3Unproject_K7: eight
// code addresses each, stored after the routine that uses them. They are not rebuilt here.
extern "C" void *unk_10b95cd4[8];
extern "C" void *unk_10b95efa[8];
extern "C" void *unk_10b9604d[8];

// Helpers of the D3DX 3DNow! math routines. Their names and signatures are not recovered.
extern "C" void sub_10b920c5();
extern "C" void sub_10b9525f();
extern "C" void sub_10b95915();
extern "C" void sub_10b959a0();
extern "C" void sub_10b97ac0();
extern "C" void sub_10b97bc0();
extern "C" void sub_10b981a0();
extern "C" void sub_10b982c0();

// x3d_D3DXQuaternionMultiply
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionMultiply(D3DXQUATERNION *out,
    const D3DXQUATERNION *left, const D3DXQUATERNION *right)
{
    __asm {
        mov edx, dword ptr [esp + 0xc]
        mov eax, dword ptr [esp + 8]
        movq mm2, qword ptr [edx]
        movq mm3, qword ptr [edx + 8]
        movq mm4, mm2
        movq mm5, mm3
        movq mm0, qword ptr [eax]
        punpckhdq mm4, mm2
        punpckhdq mm5, mm3
        movq mm1, qword ptr [eax + 8]
        punpckldq mm4, mm2
        punpckldq mm5, mm3
        mov eax, dword ptr [esp + 4]
        movq mm6, mm4
        movq mm7, mm5
        pfmul mm2, mm1
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        pxor mm2, qword ptr [unk_10bec318]
        pfmul mm5, mm0
        pfmul mm4, mm1
        pfadd mm2, mm3
        movq mm3, qword ptr [edx]
        pfsub mm4, mm5
        movq mm5, qword ptr [edx + 8]
        pfmul mm7, mm1
        pxor mm6, qword ptr [unk_10bec318]
        pfacc mm4, mm2
        pfmul mm6, mm0
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        movq qword ptr [eax], mm4
        pfmul mm5, mm1
        pfadd mm6, mm7
        pfsub mm5, mm3
        pfacc mm6, mm5
        movq qword ptr [eax + 8], mm6
        femms
        ret 0xc
    }
}

// x3d_D3DXQuaternionNormalize
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionNormalize(D3DXQUATERNION *out,
    const D3DXQUATERNION *rotation)
{
    __asm {
        mov edx, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        movq mm2, qword ptr [edx + 8]
        movq mm1, mm0
        pfmul mm0, mm0
        movq mm3, mm2
        pfmul mm2, mm2
        pfadd mm0, mm2
        mov eax, dword ptr [esp + 4]
        pfacc mm0, mm0
        movq mm5, mm0
        pfrsqrt mm4, mm0
        pfcmpgt mm5, qword ptr [unk_10bec370]
        movq mm2, mm4
        pfmul mm2, mm4
        pfrsqit1 mm0, mm2
        pand mm1, mm5
        pand mm3, mm5
        pfrcpit2 mm0, mm4
        pfmul mm1, mm0
        pfmul mm3, mm0
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm3
        femms
        ret 8
    }
}

// x3d_D3DXQuaternionToAxisAngle
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) void __stdcall x3d_D3DXQuaternionToAxisAngle(const D3DXQUATERNION *rotation,
    D3DXVECTOR3 *axis, FLOAT *angle)
{
    __asm {
        sub esp, 8
        mov ecx, dword ptr [esp + 0xc]
        movq mm7, qword ptr [unk_10bec370]
        movq mm0, qword ptr [ecx]
        movq mm1, qword ptr [ecx + 8]
        movq mm2, mm0
        pfmul mm0, mm0
        movq mm3, mm1
        mov edx, dword ptr [esp + 0x10]
        pfmul mm1, mm1
        pfadd mm0, mm1
        mov dword ptr [esp], ebx
        pfacc mm0, mm0
        pfcmpge mm7, mm0
        mov dword ptr [esp + 4], esi
        pfrsqrt mm1, mm0
        movd eax, mm7
        test eax, eax
        movq mm4, mm1
        mov ecx, dword ptr [esp + 0x14]
        jne L008b
        test edx, edx
        pfmul mm1, mm1
        je L006b
        pfrsqit1 mm1, mm0
        pfrcpit2 mm1, mm4
        pfmul mm2, mm1
        pfmul mm3, mm1
        movq qword ptr [edx], mm2
        movd dword ptr [edx + 8], mm3
    L006b:
        test ecx, ecx
        je L00a7
        punpckhdq mm3, mm3
        movq mm0, mm3
        call sub_10b97bc0
        mov ecx, dword ptr [esp + 0x14]
        pfmul mm0, qword ptr [unk_10bec308]
        movd dword ptr [ecx], mm0
        jmp L00a7
    L008b:
        test edx, edx
        pxor mm1, mm1
        je L00a0
        movq mm0, qword ptr [unk_10bec2f0]
        movq qword ptr [edx + 4], mm1
        movd dword ptr [edx], mm0
    L00a0:
        test ecx, ecx
        je L00a7
        movd dword ptr [ecx], mm1
    L00a7:
        mov ebx, dword ptr [esp]
        mov esi, dword ptr [esp + 4]
        add esp, 8
        femms
        ret 0xc
    }
}

// x3d_D3DXQuaternionRotationMatrix
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionRotationMatrix(D3DXQUATERNION *out,
    const D3DXMATRIX *matrix)
{
    __asm {
        mov edx, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        pxor mm6, mm6
        movd mm4, dword ptr [edx + 0x14]
        movq mm1, mm0
        movq mm2, mm0
        movq mm3, mm0
        pfadd mm0, mm4
        movd mm5, dword ptr [edx + 0x28]
        pfsub mm1, mm4
        pfsubr mm2, mm4
        pfsubr mm3, mm5
        pfadd mm0, mm5
        pfsub mm1, mm5
        pfsub mm2, mm5
        movq mm5, qword ptr [edx + 0x20]
        pfsub mm3, mm4
        punpckldq mm0, mm2
        movq mm7, mm2
        punpckldq mm6, mm1
        punpckldq mm7, mm1
        punpckldq mm3, mm3
        pfcmpge mm6, mm0
        pfcmpge mm7, mm3
        packssdw mm6, mm7
        packsswb mm6, mm6
        movd ecx, mm6
        test ecx, 1
        movq mm6, mm5
        mov eax, ecx
        jne L00d1
        pfadd mm0, qword ptr [unk_10bec2f0]
        movd mm3, dword ptr [edx + 0x18]
        movd mm7, dword ptr [edx + 8]
        pfrsqrt mm4, mm0
        punpckldq mm3, mm5
        punpckldq mm7, mm7
        movq mm2, mm4
        punpckldq mm0, mm0
        pfmul mm4, mm4
        punpckhdq mm5, mm7
        movd mm6, dword ptr [edx + 0x10]
        pfrsqit1 mm4, mm0
        punpckhdq mm1, mm1
        pfsub mm3, mm5
        pfrcpit2 mm4, mm2
        pfsub mm1, mm6
        pfmul mm4, qword ptr [unk_10bec368]
        mov eax, dword ptr [esp + 4]
        pfmul mm0, mm4
        pfmul mm1, mm4
        pfmul mm3, mm4
        punpckldq mm1, mm0
        movq qword ptr [eax], mm3
        movq qword ptr [eax + 8], mm1
        femms
        ret 8
    L00d1:
        and eax, 0xff00ff00
        cmp eax, 0xff00ff00
        mov eax, dword ptr [esp + 4]
        jne L014a
        pfadd mm1, qword ptr [unk_10bec2f0]
        punpckhdq mm2, mm2
        pfrsqrt mm4, mm1
        movd mm3, dword ptr [edx + 0x10]
        movq mm0, mm4
        pfmul mm4, mm4
        punpckldq mm1, mm1
        punpckldq mm5, qword ptr [edx + 0x18]
        pfsub mm3, mm2
        pfrsqit1 mm4, mm1
        movd mm7, dword ptr [edx + 8]
        punpckhdq mm6, mm6
        pfrcpit2 mm4, mm0
        punpckldq mm7, mm6
        pfmul mm4, qword ptr [unk_10bec368]
        pxor mm7, qword ptr [unk_10bec320]
        pfmul mm1, mm4
        pfadd mm5, mm7
        pfmul mm3, mm4
        mov eax, dword ptr [esp + 4]
        pfmul mm5, mm4
        punpckldq mm1, mm3
        movq qword ptr [eax + 8], mm5
        movq qword ptr [eax], mm1
        femms
        ret 8
    L014a:
        test ecx, 0x10000
        mov eax, dword ptr [esp + 4]
        je L01be
        pfadd mm2, qword ptr [unk_10bec2f0]
        punpckhdq mm1, mm1
        movq mm6, mm5
        pfrsqrt mm4, mm2
        movd mm3, dword ptr [edx + 0x18]
        punpckhdq mm6, mm6
        movq mm0, mm4
        pfmul mm4, mm4
        punpckldq mm2, mm2
        punpckldq mm6, qword ptr [edx + 8]
        punpckldq mm3, mm5
        pfrsqit1 mm4, mm2
        movd mm7, dword ptr [edx + 0x10]
        pfrcpit2 mm4, mm0
        pxor mm6, qword ptr [unk_10bec320]
        pfadd mm1, mm7
        pfmul mm4, qword ptr [unk_10bec368]
        pfadd mm3, mm6
        pfmul mm1, mm4
        pfmul mm2, mm4
        pfmul mm3, mm4
        punpckldq mm1, mm2
        movq qword ptr [eax + 8], mm3
        movq qword ptr [eax], mm1
        femms
        ret 8
    L01be:
        pfadd mm3, qword ptr [unk_10bec2f0]
        punpckhdq mm1, mm1
        pfrsqrt mm2, mm3
        movd mm4, dword ptr [edx + 8]
        punpckhdq mm6, mm6
        movq mm0, mm2
        pfmul mm2, mm2
        punpckldq mm3, mm3
        punpckldq mm5, qword ptr [edx + 0x18]
        punpckldq mm4, mm6
        pfrsqit1 mm2, mm3
        movd mm7, dword ptr [edx + 0x10]
        pfrcpit2 mm2, mm0
        pfsub mm1, mm7
        pfadd mm5, mm4
        pfmul mm2, qword ptr [unk_10bec368]
        pfmul mm3, mm2
        pfmul mm1, mm2
        pfmul mm5, mm2
        punpckldq mm3, mm1
        movq qword ptr [eax], mm5
        movq qword ptr [eax + 8], mm3
        femms
        ret 8
    }
}

// x3d_D3DXQuaternionRotationMatrix_K7
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionRotationMatrix_K7(
    D3DXQUATERNION *out, const D3DXMATRIX *matrix)
{
    __asm {
        mov edx, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        pxor mm6, mm6
        movd mm4, dword ptr [edx + 0x14]
        movq mm1, mm0
        movq mm2, mm0
        movq mm3, mm0
        pfadd mm0, mm4
        movd mm5, dword ptr [edx + 0x28]
        pfsub mm1, mm4
        pfsubr mm2, mm4
        pfsubr mm3, mm5
        pfadd mm0, mm5
        pfsub mm1, mm5
        pfsub mm2, mm5
        movq mm5, qword ptr [edx + 0x20]
        pfsub mm3, mm4
        punpckldq mm0, mm2
        movq mm7, mm2
        punpckldq mm6, mm1
        punpckldq mm7, mm1
        punpckldq mm3, mm3
        pfcmpge mm6, mm0
        pfcmpge mm7, mm3
        packssdw mm6, mm7
        pmovmskb ecx, mm6
        test ecx, 1
        movq mm6, mm5
        mov eax, ecx
        jne L00ce
        pfadd mm0, qword ptr [unk_10bec2f0]
        movd mm3, dword ptr [edx + 0x18]
        movd mm7, dword ptr [edx + 8]
        pfrsqrt mm4, mm0
        punpckldq mm3, mm5
        punpckldq mm7, mm7
        movq mm2, mm4
        punpckldq mm0, mm0
        pfmul mm4, mm4
        punpckhdq mm5, mm7
        movd mm6, dword ptr [edx + 0x10]
        pfrsqit1 mm4, mm0
        punpckhdq mm1, mm1
        pfsub mm3, mm5
        pfrcpit2 mm4, mm2
        pfsub mm1, mm6
        pfmul mm4, qword ptr [unk_10bec368]
        mov eax, dword ptr [esp + 4]
        pfmul mm0, mm4
        pfmul mm1, mm4
        pfmul mm3, mm4
        punpckldq mm1, mm0
        movq qword ptr [eax], mm3
        movq qword ptr [eax + 8], mm1
        femms
        ret 8
    L00ce:
        and eax, 0xcc
        cmp eax, 0xcc
        jne L0143
        pfadd mm1, qword ptr [unk_10bec2f0]
        punpckhdq mm2, mm2
        pfrsqrt mm4, mm1
        movd mm3, dword ptr [edx + 0x10]
        movq mm0, mm4
        pfmul mm4, mm4
        punpckldq mm1, mm1
        punpckldq mm5, qword ptr [edx + 0x18]
        pfsub mm3, mm2
        pfrsqit1 mm4, mm1
        movd mm7, dword ptr [edx + 8]
        punpckhdq mm6, mm6
        pfrcpit2 mm4, mm0
        punpckldq mm7, mm6
        pfmul mm4, qword ptr [unk_10bec368]
        pxor mm7, qword ptr [unk_10bec320]
        pfmul mm1, mm4
        pfadd mm5, mm7
        pfmul mm3, mm4
        mov eax, dword ptr [esp + 4]
        pfmul mm5, mm4
        punpckldq mm1, mm3
        movq qword ptr [eax + 8], mm5
        movq qword ptr [eax], mm1
        femms
        ret 8
    L0143:
        test ecx, 0x10
        mov eax, dword ptr [esp + 4]
        je L01b7
        pfadd mm2, qword ptr [unk_10bec2f0]
        punpckhdq mm1, mm1
        movq mm6, mm5
        pfrsqrt mm4, mm2
        movd mm3, dword ptr [edx + 0x18]
        punpckhdq mm6, mm6
        movq mm0, mm4
        pfmul mm4, mm4
        punpckldq mm2, mm2
        punpckldq mm6, qword ptr [edx + 8]
        punpckldq mm3, mm5
        pfrsqit1 mm4, mm2
        movd mm7, dword ptr [edx + 0x10]
        pfrcpit2 mm4, mm0
        pxor mm6, qword ptr [unk_10bec320]
        pfadd mm1, mm7
        pfmul mm4, qword ptr [unk_10bec368]
        pfadd mm3, mm6
        pfmul mm1, mm4
        pfmul mm2, mm4
        pfmul mm3, mm4
        punpckldq mm1, mm2
        movq qword ptr [eax + 8], mm3
        movq qword ptr [eax], mm1
        femms
        ret 8
    L01b7:
        pfadd mm3, qword ptr [unk_10bec2f0]
        punpckhdq mm1, mm1
        pfrsqrt mm2, mm3
        movd mm4, dword ptr [edx + 8]
        punpckhdq mm6, mm6
        movq mm0, mm2
        pfmul mm2, mm2
        punpckldq mm3, mm3
        punpckldq mm5, qword ptr [edx + 0x18]
        punpckldq mm4, mm6
        pfrsqit1 mm2, mm3
        movd mm7, dword ptr [edx + 0x10]
        pfrcpit2 mm2, mm0
        pfsub mm1, mm7
        pfadd mm5, mm4
        pfmul mm2, qword ptr [unk_10bec368]
        pfmul mm3, mm2
        pfmul mm1, mm2
        pfmul mm5, mm2
        punpckldq mm3, mm1
        movq qword ptr [eax], mm5
        movq qword ptr [eax + 8], mm3
        femms
        ret 8
    }
}

// x3d_D3DXQuaternionRotationYawPitchRoll
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll)
{
    __asm {
        femms
        movq mm0, qword ptr [unk_10bec390]
        push ebx
        push esi
        sub esp, 0x18
        movq mm1, mm0
        pfmul mm0, qword ptr [esp + 0x30]
        pfmul mm1, qword ptr [esp + 0x28]
        movq qword ptr [esp + 0x10], mm1
        call sub_10b981a0
        movq qword ptr [esp], mm0
        movq mm0, qword ptr [esp + 0x10]
        punpckhdq mm0, mm0
        call sub_10b981a0
        movq qword ptr [esp + 8], mm0
        movq mm0, qword ptr [esp + 0x10]
        call sub_10b981a0
        movq mm1, qword ptr [esp]
        movq mm2, qword ptr [esp + 8]
        mov eax, dword ptr [esp + 0x24]
        movq mm7, qword ptr [unk_10bec380]
        movq mm3, mm0
        movq mm4, mm0
        movq mm5, mm0
        punpckldq mm0, mm0
        punpckldq mm3, mm3
        punpckhdq mm4, mm4
        punpckhdq mm5, mm5
        pxor mm0, mm7
        psrlq mm7, 0x20
        movq mm6, mm2
        punpckldq mm2, mm2
        punpckhdq mm6, mm6
        pxor mm5, mm7
        pfmul mm0, mm6
        pfmul mm3, mm2
        pfmul mm4, mm2
        pfmul mm5, mm6
        movq mm7, mm1
        punpckhdq mm7, mm7
        punpckldq mm7, mm1
        pfmul mm0, mm1
        pfmul mm3, mm7
        pfmul mm4, mm7
        pfmul mm5, mm1
        pfadd mm0, mm4
        pfadd mm3, mm5
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm3
        femms
        add esp, 0x18
        pop esi
        pop ebx
        ret 0x10
    }
}

// x3d_D3DXQuaternionRotationAxis
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionRotationAxis(D3DXQUATERNION *out,
    const D3DXVECTOR3 *axis, FLOAT angle)
{
    __asm {
        sub esp, 0x18
        mov dword ptr [esp + 0x10], ebx
        mov dword ptr [esp + 0xc], esi
        mov dword ptr [esp + 0x14], ebp
        mov ebp, esp
        and esp, 0xfffffff8
        mov edx, esp
        femms
        push dword ptr [ebp + 0x20]
        push edx
        call x3d_D3DXVec3Normalize
        movd mm0, dword ptr [ebp + 0x24]
        pfmul mm0, qword ptr [unk_10bec390]
        call sub_10b981a0
        mov eax, dword ptr [ebp + 0x1c]
        movq mm1, qword ptr [esp]
        movd mm2, dword ptr [esp + 8]
        movq mm3, mm0
        punpckhdq mm3, mm3
        pfmul mm1, mm3
        pfmul mm2, mm3
        punpckldq mm2, mm0
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm2
        femms
        mov esp, ebp
        mov ebx, dword ptr [esp + 0x10]
        mov esi, dword ptr [esp + 0xc]
        mov ebp, dword ptr [esp + 0x14]
        add esp, 0x18
        ret 0xc
    }
}

// x3d_D3DXQuaternionSlerp
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionSlerp(D3DXQUATERNION *out,
    const D3DXQUATERNION *a, const D3DXQUATERNION *b, FLOAT t)
{
    __asm {
        femms
        sub esp, 0x18
        mov ecx, dword ptr [esp + 0x20]
        mov edx, dword ptr [esp + 0x24]
        mov dword ptr [esp + 0x14], ebx
        mov dword ptr [esp + 0x10], esi
        movd mm0, dword ptr [unk_10bec388]
        movq mm1, qword ptr [ecx]
        pfmul mm1, qword ptr [edx]
        movq mm2, qword ptr [ecx + 8]
        pfmul mm2, qword ptr [edx + 8]
        pfadd mm1, mm2
        pxor mm7, mm7
        movd mm4, dword ptr [esp + 0x28]
        pfsub mm0, mm4
        pfacc mm1, mm1
        pfcmpge mm7, mm1
        movq mm6, qword ptr [unk_10bec3e8]
        pand mm7, qword ptr [unk_10bec3d0]
        pxor mm1, mm7
        pfcmpge mm6, mm1
        movd eax, mm6
        movq mm3, mm1
        pfmul mm3, mm3
        pfsubr mm3, qword ptr [unk_10bec388]
        test eax, eax
        je L00eb
        pfrsqrt mm4, mm3
        movq mm2, mm4
        movd dword ptr [esp + 0xc], mm7
        pfmul mm2, mm4
        pfrsqit1 mm3, mm2
        pfrcpit2 mm3, mm4
        pfrcp mm2, mm3
        movq mm4, mm3
        pfrcpit1 mm4, mm2
        pfrcpit2 mm4, mm2
        movd dword ptr [esp], mm0
        movd dword ptr [esp + 4], mm3
        movq mm0, mm1
        movq mm1, mm4
        call sub_10b97ac0
        movd mm1, dword ptr [esp + 0x28]
        movd dword ptr [esp + 8], mm0
        pfmul mm0, mm1
        call sub_10b982c0
        movd dword ptr [esp + 0x28], mm0
        movd mm1, dword ptr [esp]
        movd mm0, dword ptr [esp + 8]
        pfmul mm0, mm1
        call sub_10b982c0
        movd mm4, dword ptr [esp + 0x28]
        movd mm1, dword ptr [esp + 4]
        movd mm7, dword ptr [esp + 0xc]
        pfmul mm0, mm1
        pfmul mm4, mm1
    L00eb:
        mov ecx, dword ptr [esp + 0x20]
        mov edx, dword ptr [esp + 0x24]
        mov eax, dword ptr [esp + 0x1c]
        pxor mm4, mm7
        punpckldq mm0, mm0
        punpckldq mm4, mm4
        movq mm5, mm0
        movq mm6, mm4
        pfmul mm0, qword ptr [ecx]
        pfmul mm4, qword ptr [edx]
        pfmul mm5, qword ptr [ecx + 8]
        pfmul mm6, qword ptr [edx + 8]
        pfadd mm0, mm4
        pfadd mm5, mm6
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm5
        femms
        mov ebx, dword ptr [esp + 0x14]
        mov esi, dword ptr [esp + 0x10]
        add esp, 0x18
        ret 0x10
    }
}

// x3d_D3DXQuaternionBaryCentric
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionBaryCentric(D3DXQUATERNION *out,
    const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c, FLOAT f, FLOAT g)
{
    __asm {
        sub esp, 0x24
        mov dword ptr [esp + 0x20], ebp
        mov ebp, esp
        and esp, 0xfffffff8
        mov edx, esp
        femms
        movd mm0, dword ptr [ebp + 0x38]
        movd mm1, dword ptr [ebp + 0x3c]
        pfadd mm0, mm1
        movd dword ptr [ebp + 0x38], mm0
        sub esp, 4
        movd dword ptr [esp], mm0
        push dword ptr [ebp + 0x30]
        push dword ptr [ebp + 0x2c]
        push edx
        call x3d_D3DXQuaternionSlerp
        lea edx, [esp + 0x10]
        push dword ptr [ebp + 0x38]
        push dword ptr [ebp + 0x34]
        push dword ptr [ebp + 0x2c]
        push edx
        call x3d_D3DXQuaternionSlerp
        movd mm0, dword ptr [ebp + 0x38]
        movd mm1, dword ptr [ebp + 0x3c]
        lea edx, [esp + 0x10]
        lea ecx, [esp]
        pfrcp mm2, mm0
        pfrcpit1 mm0, mm2
        pfrcpit2 mm0, mm2
        pfmul mm0, mm1
        sub esp, 0xc
        mov dword ptr [esp + 4], edx
        mov dword ptr [esp], ecx
        movd dword ptr [esp + 8], mm0
        push dword ptr [ebp + 0x28]
        call x3d_D3DXQuaternionSlerp
        mov eax, dword ptr [ebp + 0x28]
        femms
        mov esp, ebp
        mov ebp, dword ptr [esp + 0x20]
        add esp, 0x24
        ret 0x18
    }
}

// x3d_D3DXQuaternionSquad
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionSquad(D3DXQUATERNION *out,
    const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    const D3DXQUATERNION *d, FLOAT t)
{
    __asm {
        sub esp, 0x30
        mov eax, dword ptr [esp + 0x48]
        mov edx, dword ptr [esp + 0x44]
        mov ecx, dword ptr [esp + 0x38]
        mov dword ptr [esp + 0xc], eax
        lea eax, [esp + 0x10]
        mov dword ptr [esp + 8], edx
        mov dword ptr [esp + 4], ecx
        mov dword ptr [esp], eax
        call x3d_D3DXQuaternionSlerp
        sub esp, 0x10
        mov eax, dword ptr [esp + 0x48]
        mov edx, dword ptr [esp + 0x40]
        mov ecx, dword ptr [esp + 0x3c]
        mov dword ptr [esp + 0xc], eax
        lea eax, [esp + 0x20]
        mov dword ptr [esp + 8], edx
        mov dword ptr [esp + 4], ecx
        mov dword ptr [esp], eax
        call x3d_D3DXQuaternionSlerp
        sub esp, 0x10
        movd mm0, dword ptr [esp + 0x48]
        mov eax, dword ptr [esp + 0x34]
        movq mm1, mm0
        lea edx, [esp + 0x20]
        pfmul mm0, mm0
        lea ecx, [esp + 0x10]
        pfsub mm1, mm0
        mov dword ptr [esp], eax
        mov dword ptr [esp + 8], edx
        mov dword ptr [esp + 4], ecx
        pfmul mm1, qword ptr [unk_10bec308]
        movd dword ptr [esp + 0xc], mm1
        call x3d_D3DXQuaternionSlerp
        add esp, 0x20
        femms
        ret 0x18
    }
}

// x3d_D3DXQuaternionInverse
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionInverse(D3DXQUATERNION *out,
    const D3DXQUATERNION *rotation)
{
    __asm {
        mov edx, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        movq mm1, mm0
        movq mm2, qword ptr [edx + 8]
        movq mm3, mm2
        pfmul mm0, mm0
        pfmul mm2, mm2
        pfadd mm0, mm2
        pfacc mm0, mm0
        mov eax, dword ptr [esp + 4]
        movq mm5, mm0
        pfrcp mm4, mm0
        pfcmpgt mm5, qword ptr [unk_10bec370]
        pxor mm1, qword ptr [unk_10bec3d0]
        pxor mm3, qword ptr [unk_10bec318]
        pfrcpit1 mm0, mm4
        pand mm1, mm5
        pand mm3, mm5
        pfrcpit2 mm0, mm4
        pfmul mm1, mm0
        pfmul mm3, mm0
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm3
        femms
        ret 8
    }
}

// x3d_D3DXQuaternionLn
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionLn(D3DXQUATERNION *out,
    const D3DXQUATERNION *rotation)
{
    __asm {
        sub esp, 0xc
        femms
        mov eax, dword ptr [esp + 0x10]
        mov edx, dword ptr [esp + 0x14]
        movq mm1, qword ptr [edx]
        movq mm2, qword ptr [edx + 8]
        movq mm3, mm2
        punpckhdq mm3, mm3
        movq mm0, mm3
        pfcmpge mm3, qword ptr [unk_10bec388]
        movd ecx, mm3
        test ecx, ecx
        jne L0091
        call sub_10b97bc0
        movd dword ptr [esp], mm0
        mov dword ptr [esp + 4], esi
        mov dword ptr [esp + 8], ebx
        call sub_10b982c0
        movq mm3, mm0
        mov edx, dword ptr [esp + 0x14]
        mov esi, dword ptr [esp + 4]
        pand mm3, qword ptr [unk_10bec340]
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 8]
        pfcmpge mm3, qword ptr [unk_10bec348]
        movd ecx, mm3
        movq mm1, qword ptr [edx]
        movq mm2, qword ptr [edx + 8]
        test ecx, ecx
        je L0091
        movd mm3, dword ptr [esp]
        pfrcp mm4, mm0
        punpckldq mm3, mm3
        pfrcpit1 mm0, mm4
        pfrcpit2 mm0, mm4
        pfmul mm3, mm0
        pfmul mm1, mm3
        pfmul mm2, mm3
    L0091:
        pand mm2, qword ptr [unk_10bec350]
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm2
        femms
        add esp, 0xc
        ret 8
    }
}

// x3d_D3DXQuaternionExp
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXQUATERNION *__stdcall x3d_D3DXQuaternionExp(D3DXQUATERNION *out,
    const D3DXQUATERNION *rotation)
{
    __asm {
        mov edx, dword ptr [esp + 8]
        sub esp, 0xc
        movq mm0, qword ptr [edx]
        movd mm1, dword ptr [edx + 8]
        pfmul mm0, mm0
        pfmul mm1, mm1
        pfadd mm0, mm1
        pfacc mm0, mm0
        pfrsqrt mm1, mm0
        movq mm2, mm1
        pfmul mm1, mm1
        mov dword ptr [esp + 4], esi
        pfrsqit1 mm1, mm0
        mov dword ptr [esp + 8], ebx
        pfrcpit2 mm1, mm2
        movd dword ptr [esp], mm1
        pfmul mm0, mm1
        call sub_10b981a0
        movq mm1, mm0
        pand mm0, qword ptr [unk_10bec338]
        mov edx, dword ptr [esp + 0x14]
        pfcmpge mm0, qword ptr [unk_10bec348]
        mov eax, dword ptr [esp + 0x10]
        punpckhdq mm0, mm0
        movd ecx, mm0
        movq mm2, qword ptr [edx]
        movq mm0, mm1
        punpckhdq mm1, mm1
        test ecx, 1
        pfmul mm1, qword ptr [esp]
        movd mm3, dword ptr [edx + 8]
        je L008b
        punpckldq mm1, mm1
        pfmul mm3, mm1
        pfmul mm2, mm1
    L008b:
        punpckldq mm3, mm0
        movq qword ptr [eax], mm2
        movq qword ptr [eax + 8], mm3
        mov esi, dword ptr [esp + 4]
        mov ebx, dword ptr [esp + 8]
        add esp, 0xc
        femms
        ret 8
    }
}

// x3d_D3DXMatrixMultiply
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixMultiply(D3DXMATRIX *out,
    const D3DXMATRIX *left, const D3DXMATRIX *right)
{
    __asm {
        femms
        sub esp, 0x44
        mov edx, dword ptr [esp + 0x50]
        mov dword ptr [esp + 0x40], ebp
        mov ebp, esp
        and esp, 0xfffffff8
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [edx + 0x10]
        movq mm3, qword ptr [edx + 0x28]
        movq mm4, qword ptr [edx + 0x38]
        movq mm2, mm0
        punpckldq mm0, mm1
        punpckhdq mm2, mm1
        movq mm5, mm3
        movq qword ptr [esp], mm0
        movq qword ptr [esp + 0x10], mm2
        movq mm6, qword ptr [edx + 8]
        punpckldq mm3, mm4
        movq mm7, qword ptr [edx + 0x18]
        movq mm0, qword ptr [edx + 0x20]
        punpckhdq mm5, mm4
        movq mm1, mm6
        movq qword ptr [esp + 0x28], mm3
        movq qword ptr [esp + 0x38], mm5
        mov ecx, dword ptr [ebp + 0x4c]
        punpckldq mm6, mm7
        movq mm4, qword ptr [edx + 0x30]
        movq mm2, mm0
        punpckhdq mm1, mm7
        movq qword ptr [esp + 0x20], mm6
        punpckhdq mm0, mm4
        punpckldq mm2, mm4
        movq qword ptr [esp + 0x30], mm1
        movq qword ptr [esp + 0x18], mm0
        movq qword ptr [esp + 8], mm2
        mov eax, dword ptr [ebp + 0x48]
        movq mm0, qword ptr [ecx]
        movq mm1, qword ptr [ecx + 8]
        movq mm2, mm0
        movq mm3, mm1
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [esp]
        pfmul mm1, qword ptr [esp + 8]
        movq mm6, mm2
        movq mm7, mm3
        pfmul mm2, qword ptr [esp + 0x10]
        pfmul mm3, qword ptr [esp + 0x18]
        pfmul mm4, qword ptr [esp + 0x20]
        pfmul mm5, qword ptr [esp + 0x28]
        pfmul mm6, qword ptr [esp + 0x30]
        pfmul mm7, qword ptr [esp + 0x38]
        pfacc mm0, mm2
        pfacc mm1, mm3
        pfacc mm4, mm6
        pfacc mm5, mm7
        pfadd mm0, mm1
        pfadd mm4, mm5
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm4
        movq mm0, qword ptr [ecx + 0x10]
        movq mm1, qword ptr [ecx + 0x18]
        movq mm2, mm0
        movq mm3, mm1
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [esp]
        pfmul mm1, qword ptr [esp + 8]
        movq mm6, mm2
        movq mm7, mm3
        pfmul mm2, qword ptr [esp + 0x10]
        pfmul mm3, qword ptr [esp + 0x18]
        pfmul mm4, qword ptr [esp + 0x20]
        pfmul mm5, qword ptr [esp + 0x28]
        pfmul mm6, qword ptr [esp + 0x30]
        pfmul mm7, qword ptr [esp + 0x38]
        pfacc mm0, mm2
        pfacc mm1, mm3
        pfacc mm4, mm6
        pfacc mm5, mm7
        pfadd mm0, mm1
        pfadd mm4, mm5
        movq qword ptr [eax + 0x10], mm0
        movq qword ptr [eax + 0x18], mm4
        movq mm0, qword ptr [ecx + 0x20]
        movq mm1, qword ptr [ecx + 0x28]
        movq mm2, mm0
        movq mm3, mm1
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [esp]
        pfmul mm1, qword ptr [esp + 8]
        movq mm6, mm2
        movq mm7, mm3
        pfmul mm2, qword ptr [esp + 0x10]
        pfmul mm3, qword ptr [esp + 0x18]
        pfmul mm4, qword ptr [esp + 0x20]
        pfmul mm5, qword ptr [esp + 0x28]
        pfmul mm6, qword ptr [esp + 0x30]
        pfmul mm7, qword ptr [esp + 0x38]
        pfacc mm0, mm2
        pfacc mm1, mm3
        pfacc mm4, mm6
        pfacc mm5, mm7
        pfadd mm0, mm1
        pfadd mm4, mm5
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm4
        movq mm0, qword ptr [ecx + 0x30]
        movq mm1, qword ptr [ecx + 0x38]
        movq mm2, mm0
        movq mm3, mm1
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [esp]
        pfmul mm1, qword ptr [esp + 8]
        movq mm6, mm2
        movq mm7, mm3
        pfmul mm2, qword ptr [esp + 0x10]
        pfmul mm3, qword ptr [esp + 0x18]
        pfmul mm4, qword ptr [esp + 0x20]
        pfmul mm5, qword ptr [esp + 0x28]
        pfmul mm6, qword ptr [esp + 0x30]
        pfmul mm7, qword ptr [esp + 0x38]
        pfacc mm0, mm2
        pfacc mm1, mm3
        pfacc mm4, mm6
        pfacc mm5, mm7
        pfadd mm0, mm1
        pfadd mm4, mm5
        movq qword ptr [eax + 0x30], mm0
        movq qword ptr [eax + 0x38], mm4
        mov esp, ebp
        mov ebp, dword ptr [esp + 0x40]
        add esp, 0x44
        femms
        ret 0xc
    }
}

// x3d_D3DXMatrixfDeterminant
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) FLOAT __stdcall x3d_D3DXMatrixfDeterminant(const D3DXMATRIX *matrix)
{
    __asm {
        mov eax, dword ptr [esp + 4]
        movq mm2, qword ptr [eax + 0x20]
        movq mm1, qword ptr [eax + 0x28]
        movq mm0, qword ptr [eax + 0x24]
        punpckhdq mm1, mm1
        punpckldq mm2, mm2
        movq mm5, qword ptr [eax + 0x30]
        movq mm4, qword ptr [eax + 0x38]
        movq mm3, qword ptr [eax + 0x34]
        punpckhdq mm4, mm4
        punpckldq mm5, mm5
        pfmul mm4, mm0
        pfmul mm1, mm3
        pfsub mm4, mm1
        pfmul mm2, qword ptr [eax + 0x38]
        pfmul mm5, qword ptr [eax + 0x28]
        pfsub mm2, mm5
        pfmul mm3, qword ptr [eax + 0x20]
        pfmul mm0, qword ptr [eax + 0x30]
        pfsub mm3, mm0
        movq mm0, mm2
        punpckhdq mm0, mm0
        punpckldq mm0, mm4
        movq mm1, mm3
        punpckhdq mm1, mm4
        movq mm5, mm3
        punpckldq mm5, mm2
        movq mm6, qword ptr [eax + 0x18]
        movq mm7, mm6
        punpckhdq mm6, mm6
        pfmul mm4, qword ptr [eax + 0x10]
        pfmul mm3, mm6
        pfadd mm4, mm3
        movq mm3, qword ptr [eax + 0x14]
        pfmul mm0, mm3
        pfsub mm4, mm0
        movq mm0, qword ptr [eax + 0x10]
        punpckldq mm0, mm0
        movq mm6, qword ptr [eax + 8]
        punpckldq mm6, qword ptr [eax]
        pfmul mm4, mm6
        movq mm6, qword ptr [eax + 8]
        punpckhdq mm6, qword ptr [eax]
        pfmul mm5, mm7
        pfmul mm2, mm3
        pfmul mm1, mm0
        pfadd mm1, mm5
        pfsub mm1, mm2
        pfmul mm1, mm6
        pfsub mm4, mm1
        pfacc mm4, mm4
        movd dword ptr [esp + 4], mm4
        femms
        fld dword ptr [esp + 4]
        ret 4
    }
}

// x3d_D3DXMatrixTranslation
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixTranslation(D3DXMATRIX *out, FLOAT x, FLOAT y,
    FLOAT z)
{
    __asm {
        mov eax, dword ptr [esp + 4]
        femms
        movd mm4, dword ptr [esp + 0x10]
        movq mm1, qword ptr [unk_10bec3c0]
        pxor mm0, mm0
        movq mm2, qword ptr [unk_10bec3c8]
        movd mm3, dword ptr [esp + 8]
        movd mm5, dword ptr [esp + 0xc]
        punpckldq mm4, mm2
        punpckldq mm3, mm5
        movq qword ptr [eax], mm2
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x10], mm1
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm2
        movq qword ptr [eax + 0x30], mm3
        movq qword ptr [eax + 0x38], mm4
        femms
        ret 0x10
    }
}

// x3d_D3DXMatrixShadow
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixShadow(D3DXMATRIX *out,
    const D3DXVECTOR4 *light, const D3DXPLANE *plane)
{
    __asm {
        femms
        sub esp, 0x14
        mov dword ptr [esp + 0x10], ebp
        mov ebp, esp
        and esp, 0xfffffff8
        mov ecx, esp
        push dword ptr [ebp + 0x20]
        push ecx
        call x3d_D3DXPlaneNormalize
        mov eax, dword ptr [ebp + 0x18]
        mov ecx, dword ptr [ebp + 0x1c]
        movq mm0, qword ptr [esp]
        movq mm1, qword ptr [ecx]
        movq mm6, mm1
        pfmul mm1, mm0
        movq mm2, qword ptr [esp + 8]
        movq mm3, qword ptr [ecx + 8]
        movq mm7, mm3
        pfmul mm3, mm2
        pfadd mm1, mm3
        pxor mm0, qword ptr [unk_10bec3d0]
        pxor mm2, qword ptr [unk_10bec3d0]
        pfacc mm1, mm1
        movq mm4, mm0
        movq mm5, mm0
        punpckldq mm3, mm1
        psllq mm1, 0x20
        psrlq mm3, 0x20
        punpckldq mm4, mm4
        punpckldq mm5, mm5
        pfmul mm4, mm6
        pfmul mm5, mm7
        pfadd mm4, mm3
        movq qword ptr [eax], mm4
        movq qword ptr [eax + 8], mm5
        movq mm4, mm0
        movq mm5, mm0
        punpckhdq mm4, mm4
        punpckhdq mm5, mm5
        pfmul mm4, mm6
        pfmul mm5, mm7
        pfadd mm4, mm1
        movq qword ptr [eax + 0x10], mm4
        movq qword ptr [eax + 0x18], mm5
        movq mm4, mm2
        movq mm5, mm2
        punpckldq mm4, mm4
        punpckldq mm5, mm5
        pfmul mm4, mm6
        pfmul mm5, mm7
        pfadd mm5, mm3
        movq qword ptr [eax + 0x20], mm4
        movq qword ptr [eax + 0x28], mm5
        movq mm4, mm2
        movq mm5, mm2
        punpckhdq mm4, mm4
        punpckhdq mm5, mm5
        pfmul mm4, mm6
        pfmul mm5, mm7
        pfadd mm5, mm1
        movq qword ptr [eax + 0x30], mm4
        movq qword ptr [eax + 0x38], mm5
        mov esp, ebp
        mov ebp, dword ptr [esp + 0x10]
        add esp, 0x14
        femms
        ret 0xc
    }
}

// x3d_D3DXMatrixReflect
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixReflect(D3DXMATRIX *out,
    const D3DXPLANE *plane)
{
    __asm {
        femms
        sub esp, 0x14
        mov dword ptr [esp + 0x10], ebp
        mov ebp, esp
        and esp, 0xfffffff8
        mov ecx, esp
        push dword ptr [ebp + 0x1c]
        push ecx
        call x3d_D3DXPlaneNormalize
        mov eax, dword ptr [ebp + 0x18]
        movq mm0, qword ptr [esp]
        movq mm1, qword ptr [esp + 8]
        movq mm2, mm0
        movq mm3, mm1
        pfmul mm0, qword ptr [unk_10bec3d8]
        pfmul mm1, qword ptr [unk_10bec3e0]
        movq mm4, mm2
        movq mm6, mm2
        punpckldq mm4, mm4
        punpckhdq mm6, mm6
        movq mm5, mm4
        movq mm7, mm6
        psrlq mm5, 0x20
        psrlq mm7, 0x20
        pfmul mm4, mm0
        pfmul mm5, mm1
        pfmul mm6, mm0
        pfmul mm7, mm1
        pfadd mm4, qword ptr [unk_10bec3c8]
        pfadd mm6, qword ptr [unk_10bec3c0]
        movq qword ptr [eax], mm4
        movq qword ptr [eax + 8], mm5
        movq qword ptr [eax + 0x10], mm6
        movq qword ptr [eax + 0x18], mm7
        movq mm4, mm3
        movq mm6, mm3
        punpckldq mm4, mm4
        punpckhdq mm6, mm6
        movq mm5, mm4
        movq mm7, mm6
        psrlq mm5, 0x20
        psrlq mm7, 0x20
        pfmul mm4, mm0
        pfmul mm5, mm1
        pfmul mm6, mm0
        pfmul mm7, mm1
        pfadd mm5, qword ptr [unk_10bec3c8]
        pfadd mm7, qword ptr [unk_10bec3c0]
        movq qword ptr [eax + 0x20], mm4
        movq qword ptr [eax + 0x28], mm5
        movq qword ptr [eax + 0x30], mm6
        movq qword ptr [eax + 0x38], mm7
        mov esp, ebp
        mov ebp, dword ptr [esp + 0x10]
        add esp, 0x14
        femms
        ret 8
    }
}

// x3d_D3DXMatrixRotationX
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationX(D3DXMATRIX *out, FLOAT angle)
{
    __asm {
        push ebx
        push esi
        femms
        movd mm0, dword ptr [esp + 0x10]
        call sub_10b981a0
        mov eax, dword ptr [esp + 0xc]
        movq mm4, mm0
        pxor mm1, mm1
        movq mm2, qword ptr [unk_10bec3c8]
        movq mm3, qword ptr [unk_10bec3c0]
        psrlq mm4, 0x20
        movq qword ptr [eax], mm2
        movq qword ptr [eax + 8], mm1
        movd dword ptr [eax + 0x10], mm1
        movd dword ptr [eax + 0x14], mm0
        movq qword ptr [eax + 0x18], mm4
        pxor mm4, qword ptr [unk_10bec378]
        movq qword ptr [eax + 0x30], mm1
        movq qword ptr [eax + 0x38], mm3
        movd dword ptr [eax + 0x20], mm1
        movd dword ptr [eax + 0x24], mm4
        movd dword ptr [eax + 0x28], mm0
        movd dword ptr [eax + 0x2c], mm1
        femms
        pop esi
        pop ebx
        ret 8
    }
}

// x3d_D3DXMatrixRotationY
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationY(D3DXMATRIX *out, FLOAT angle)
{
    __asm {
        push ebx
        push esi
        femms
        movd mm0, dword ptr [esp + 0x10]
        call sub_10b981a0
        mov eax, dword ptr [esp + 0xc]
        movq mm4, mm0
        pand mm0, qword ptr [unk_10bec350]
        pxor mm1, mm1
        movq mm2, qword ptr [unk_10bec3c8]
        movq mm3, qword ptr [unk_10bec3c0]
        psrlq mm4, 0x20
        movq qword ptr [eax + 0x10], mm3
        movq qword ptr [eax + 0x18], mm1
        movq qword ptr [eax + 0x30], mm1
        movq qword ptr [eax + 0x38], mm3
        movq qword ptr [eax + 0x20], mm4
        pxor mm4, qword ptr [unk_10bec378]
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 0x28], mm0
        movq qword ptr [eax + 8], mm4
        femms
        pop esi
        pop ebx
        ret 8
    }
}

// x3d_D3DXMatrixRotationZ
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationZ(D3DXMATRIX *out, FLOAT angle)
{
    __asm {
        push ebx
        push esi
        femms
        movd mm0, dword ptr [esp + 0x10]
        call sub_10b981a0
        mov eax, dword ptr [esp + 0xc]
        movq mm4, mm0
        punpckhdq mm4, mm4
        pxor mm1, mm1
        movq mm2, qword ptr [unk_10bec3c8]
        movq mm3, qword ptr [unk_10bec3c0]
        punpckldq mm4, mm0
        pxor mm4, qword ptr [unk_10bec378]
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm1
        movq qword ptr [eax + 0x18], mm1
        movq qword ptr [eax + 0x20], mm1
        movq qword ptr [eax + 0x28], mm2
        movq qword ptr [eax + 0x30], mm1
        movq qword ptr [eax + 0x38], mm3
        movq qword ptr [eax + 0x10], mm4
        femms
        pop esi
        pop ebx
        ret 8
    }
}

// x3d_D3DXMatrixScaling
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixScaling(D3DXMATRIX *out, FLOAT x, FLOAT y,
    FLOAT z)
{
    __asm {
        femms
        mov eax, dword ptr [esp + 4]
        movd mm3, dword ptr [esp + 0xc]
        movq mm1, qword ptr [unk_10bec3c0]
        movd mm2, dword ptr [esp + 8]
        pxor mm0, mm0
        psllq mm3, 0x20
        movd mm4, dword ptr [esp + 0x10]
        movq qword ptr [eax], mm2
        movq qword ptr [eax + 8], mm0
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x30], mm0
        movq qword ptr [eax + 0x10], mm3
        movq qword ptr [eax + 0x28], mm4
        movq qword ptr [eax + 0x38], mm1
        femms
        ret 0x10
    }
}

// x3d_D3DXMatrixTranspose
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixTranspose(D3DXMATRIX *out,
    const D3DXMATRIX *matrix)
{
    __asm {
        mov edx, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [edx + 0x10]
        movq mm3, qword ptr [edx + 0x28]
        movq mm4, qword ptr [edx + 0x38]
        movq mm2, mm0
        mov eax, dword ptr [esp + 4]
        punpckldq mm0, mm1
        punpckhdq mm2, mm1
        movq mm5, mm3
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 0x10], mm2
        movq mm6, qword ptr [edx + 8]
        punpckldq mm3, mm4
        movq mm7, qword ptr [edx + 0x18]
        movq mm0, qword ptr [edx + 0x20]
        punpckhdq mm5, mm4
        movq mm1, mm6
        movq qword ptr [eax + 0x28], mm3
        movq qword ptr [eax + 0x38], mm5
        punpckldq mm6, mm7
        movq mm4, qword ptr [edx + 0x30]
        movq mm2, mm0
        punpckhdq mm1, mm7
        movq qword ptr [eax + 0x20], mm6
        punpckhdq mm0, mm4
        punpckldq mm2, mm4
        movq qword ptr [eax + 0x30], mm1
        movq qword ptr [eax + 0x18], mm0
        movq qword ptr [eax + 8], mm2
        femms
        ret 8
    }
}

// x3d_D3DXMatrixRotationQuaternion
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationQuaternion(D3DXMATRIX *out,
    const D3DXQUATERNION *rotation)
{
    __asm {
        mov eax, dword ptr [esp + 4]
        mov ecx, dword ptr [esp + 8]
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
        femms
        ret 8
    }
}

// x3d_D3DXMatrixRotationQuaternion_K7
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationQuaternion_K7(D3DXMATRIX *out,
    const D3DXQUATERNION *rotation)
{
    __asm {
        mov eax, dword ptr [esp + 4]
        mov ecx, dword ptr [esp + 8]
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
        femms
        ret 8
    }
}

// x3d_D3DXMatrixRotationYawPitchRoll
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationYawPitchRoll(D3DXMATRIX *out,
    FLOAT yaw, FLOAT pitch, FLOAT roll)
{
    __asm {
        sub esp, 0x14
        mov dword ptr [esp + 0x10], ebp
        lea ebp, [esp + 0x10]
        movq mm0, qword ptr [unk_10bec390]
        sub esp, 0x20
        mov dword ptr [esp + 4], ebx
        mov dword ptr [esp], esi
        movq mm1, mm0
        pfmul mm0, qword ptr [ebp + 0x14]
        pfmul mm1, qword ptr [ebp + 0xc]
        movq qword ptr [esp + 0x18], mm1
        call sub_10b981a0
        movq qword ptr [esp + 8], mm0
        movq mm0, qword ptr [esp + 0x18]
        punpckhdq mm0, mm0
        call sub_10b981a0
        movq qword ptr [esp + 0x10], mm0
        movq mm0, qword ptr [esp + 0x18]
        call sub_10b981a0
        movq mm1, qword ptr [esp + 8]
        movq mm2, qword ptr [esp + 0x10]
        movq mm7, qword ptr [unk_10bec320]
        movq mm3, mm0
        movq mm4, mm0
        movq mm5, mm0
        punpckldq mm0, mm0
        punpckldq mm3, mm3
        punpckhdq mm4, mm4
        punpckhdq mm5, mm5
        pxor mm0, mm7
        psrlq mm7, 0x20
        movq mm6, mm2
        punpckldq mm2, mm2
        punpckhdq mm6, mm6
        pxor mm5, mm7
        pfmul mm0, mm6
        pfmul mm3, mm2
        pfmul mm4, mm2
        pfmul mm5, mm6
        movq mm7, mm1
        punpckhdq mm7, mm7
        punpckldq mm7, mm1
        pfmul mm0, mm1
        pfmul mm3, mm7
        pfmul mm4, mm7
        pfmul mm5, mm1
        pfadd mm0, mm4
        pfadd mm3, mm5
        movq qword ptr [ebp - 0x10], mm0
        movq qword ptr [ebp - 8], mm3
        mov esi, dword ptr [esp]
        mov ebx, dword ptr [esp + 4]
        add esp, 0x20
        mov eax, dword ptr [ebp + 8]
        movq mm0, qword ptr [esp]
        movq mm1, qword ptr [esp + 8]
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
        lea esp, [ebp + 4]
        mov ebp, dword ptr [ebp]
        femms
        ret 0x10
    }
}

// x3d_D3DXMatrixAffineTransformation
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixAffineTransformation(D3DXMATRIX *out,
    FLOAT scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION *rotation,
    const D3DXVECTOR3 *translation)
{
    __asm {
        mov eax, dword ptr [esp + 4]
        movd mm6, dword ptr [esp + 8]
        pxor mm7, mm7
        mov edx, dword ptr [esp + 0x10]
        movq mm5, qword ptr [unk_10bec2e0]
        mov ecx, dword ptr [esp + 0xc]
        movq qword ptr [eax], mm6
        movq qword ptr [eax + 8], mm7
        movd dword ptr [eax + 0x10], mm7
        sub esp, 0x40
        movd dword ptr [eax + 0x14], mm6
        movq qword ptr [eax + 0x18], mm7
        test edx, edx
        movq qword ptr [eax + 0x20], mm7
        movq qword ptr [eax + 0x28], mm6
        movq qword ptr [eax + 0x30], mm7
        movq qword ptr [eax + 0x38], mm5
        je L0505
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [edx + 8]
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
        movq qword ptr [esp + 0x30], mm0
        pfadd mm7, mm3
        pfacc mm3, mm3
        movq mm4, mm1
        punpckhdq mm6, mm5
        pfsubr mm3, qword ptr [unk_10bec300]
        pfsubr mm7, qword ptr [unk_10bec300]
        punpckldq mm3, mm0
        pfadd mm1, mm6
        movq qword ptr [esp + 0x28], mm3
        pfsub mm4, mm6
        movq mm3, mm2
        pfadd mm2, mm5
        pfsub mm3, mm5
        movq mm5, mm4
        punpckldq mm2, mm0
        movq mm6, mm1
        punpckldq mm4, mm7
        punpckldq mm1, mm1
        movq qword ptr [esp + 0x18], mm2
        punpckhdq mm5, mm0
        punpckldq mm0, qword ptr [unk_10bec300]
        movq qword ptr [esp + 8], mm5
        punpckhdq mm6, mm6
        movq qword ptr [esp + 0x10], mm4
        punpckhdq mm7, mm1
        punpckldq mm6, mm3
        movq qword ptr [esp], mm7
        movq qword ptr [esp + 0x20], mm6
        movq qword ptr [esp + 0x38], mm0
        test ecx, ecx
        je L0333
        movq mm0, qword ptr [eax + 0x30]
        movd mm1, dword ptr [eax + 0x38]
        movq mm2, qword ptr [ecx]
        movd mm3, dword ptr [ecx + 8]
        pfsub mm0, mm2
        pfsub mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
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
        movq mm0, qword ptr [eax + 0x30]
        movd mm1, dword ptr [eax + 0x38]
        movq mm2, qword ptr [ecx]
        movd mm3, dword ptr [ecx + 8]
        pfadd mm0, mm2
        pfadd mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
        jmp L0505
    L0333:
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
    L0505:
        mov edx, dword ptr [esp + 0x54]
        test edx, edx
        je L052c
        movq mm0, qword ptr [edx]
        movd mm1, dword ptr [edx + 8]
        movq mm2, qword ptr [eax + 0x30]
        movd mm3, dword ptr [eax + 0x38]
        pfadd mm0, mm2
        pfadd mm1, mm3
        movq qword ptr [eax + 0x30], mm0
        movd dword ptr [eax + 0x38], mm1
    L052c:
        add esp, 0x40
        femms
        ret 0x14
    }
}

// x3d_D3DXMatrixRotationAxis
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationAxis(D3DXMATRIX *out,
    const D3DXVECTOR3 *axis, FLOAT angle)
{
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x18
        mov edx, dword ptr [ebp + 0xc]
        and esp, 0xfffffff8
        lea eax, [esp]
        movq mm0, qword ptr [edx]
        movd mm1, dword ptr [edx + 8]
        mov dword ptr [esp + 0x10], esi
        mov dword ptr [esp + 0x14], ebx
        movq qword ptr [esp], mm0
        movd dword ptr [esp + 8], mm1
        push eax
        push eax
        call x3d_D3DXVec3Normalize
        movd mm0, dword ptr [ebp + 0x10]
        call sub_10b981a0
        movq mm7, mm0
        movq mm1, mm0
        pfsubr mm0, qword ptr [unk_10bec300]
        punpckhdq mm7, mm7
        movq mm2, qword ptr [esp]
        movd mm3, dword ptr [esp + 8]
        movq mm4, mm2
        movq mm5, mm3
        movd dword ptr [esp + 0xc], mm7
        movq mm7, mm3
        punpckldq mm3, mm3
        movq mm6, mm2
        mov esi, dword ptr [esp + 0x10]
        punpckhdq mm2, mm3
        pfmul mm3, mm4
        punpckldq mm0, mm0
        pfmul mm2, mm4
        punpckldq mm1, mm1
        pfmul mm2, mm0
        mov eax, dword ptr [ebp + 8]
        pfmul mm3, mm0
        pfmul mm4, mm4
        pfmul mm5, mm5
        pfmul mm4, mm0
        mov ebx, dword ptr [esp + 0x14]
        pfmul mm5, mm0
        pfadd mm4, mm1
        pfadd mm5, mm1
        movd mm1, dword ptr [esp + 0xc]
        pxor mm0, mm0
        punpckldq mm1, mm1
        pfmul mm6, mm1
        punpckldq mm5, mm0
        pfmul mm7, mm1
        movq qword ptr [eax + 0x30], mm0
        punpckldq mm7, mm6
        movq mm1, mm2
        punpckhdq mm6, mm6
        movq qword ptr [eax + 0x28], mm5
        pfsub mm2, mm7
        pfadd mm1, mm7
        movq mm7, mm3
        pfsub mm3, mm6
        movq mm5, mm4
        punpckldq mm4, mm1
        punpckldq mm3, mm0
        punpckhdq mm1, mm0
        movq qword ptr [eax], mm4
        punpckldq mm7, mm7
        movq qword ptr [eax + 8], mm3
        punpckhdq mm0, qword ptr [unk_10bec300]
        pfadd mm7, mm6
        movq qword ptr [eax + 0x18], mm1
        punpckhdq mm5, mm5
        movq qword ptr [eax + 0x38], mm0
        punpckhdq mm7, mm2
        punpckldq mm2, mm5
        movq qword ptr [eax + 0x20], mm7
        movq qword ptr [eax + 0x10], mm2
        mov esp, ebp
        pop ebp
        femms
        ret 0xc
    }
}

// x3d_D3DXMatrixInverse_K7
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixInverse_K7(D3DXMATRIX *out,
    FLOAT *determinant, const D3DXMATRIX *matrix)
{
    __asm {
        mov edx, dword ptr [esp + 0xc]
        sub esp, 0x40
        movq mm1, qword ptr [edx + 0x10]
        movq mm2, qword ptr [edx + 0x20]
        pswapd mm5, mm1
        movq mm3, qword ptr [edx + 0x30]
        pswapd mm4, mm2
        movq mm0, qword ptr [edx]
        pswapd mm6, mm3
        pswapd mm7, mm2
        pfmul mm5, mm0
        pfmul mm4, mm0
        pfmul mm6, mm0
        pswapd mm0, mm3
        pfmul mm7, mm1
        pfnacc mm5, mm4
        pfmul mm1, mm0
        pfmul mm2, mm0
        pfnacc mm6, mm7
        pfnacc mm1, mm2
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
        movq qword ptr [esp + 8], mm2
        movq mm2, mm5
        punpckhdq mm3, mm3
        punpckhdq mm2, mm2
        pfmul mm3, qword ptr [edx + 8]
        pfmul mm2, mm0
        pfmul mm4, mm7
        pfsub mm2, mm4
        pfadd mm2, mm3
        movq qword ptr [esp + 0x18], mm2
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
        movq qword ptr [esp + 0x28], mm0
        punpckhdq mm5, mm5
        punpckhdq mm6, mm6
        pfmul mm2, mm7
        pfmul mm5, qword ptr [edx + 0x18]
        movq mm0, qword ptr [edx + 8]
        pfmul mm6, qword ptr [edx + 8]
        pfsub mm2, mm5
        pfadd mm2, mm6
        movq qword ptr [esp + 0x38], mm2
        movq mm1, qword ptr [edx + 0x18]
        movq mm2, qword ptr [edx + 0x28]
        movq mm3, qword ptr [edx + 0x38]
        pswapd mm5, mm1
        pswapd mm4, mm2
        pfmul mm5, mm0
        pswapd mm6, mm3
        pfmul mm4, mm0
        pswapd mm7, mm2
        pfmul mm6, mm0
        pswapd mm0, mm3
        pfnacc mm5, mm4
        pfmul mm7, mm1
        pfmul mm1, mm0
        pfmul mm2, mm0
        pfnacc mm6, mm7
        pfnacc mm1, mm2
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
        movq qword ptr [esp], mm2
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
        movq qword ptr [esp + 0x10], mm2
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
        movq qword ptr [esp + 0x20], mm0
        punpckhdq mm5, mm5
        punpckhdq mm6, mm6
        pfmul mm2, mm7
        pfmul mm5, qword ptr [edx + 0x10]
        pfmul mm6, qword ptr [edx]
        pfsub mm2, mm5
        pfadd mm2, mm6
        movq qword ptr [esp + 0x30], mm2
        punpckhdq mm0, mm2
        punpckldq mm7, mm4
        movq mm3, qword ptr [edx]
        movq mm1, qword ptr [esp]
        punpckldq mm3, qword ptr [edx + 0x10]
        punpckhdq mm1, qword ptr [esp + 0x10]
        pfmul mm0, mm7
        pfmul mm3, mm1
        pfnacc mm0, mm3
        mov eax, dword ptr [esp + 0x48]
        pfacc mm0, mm0
        test eax, eax
        movq mm4, mm0
        je L021f
        movd dword ptr [eax], mm0
    L021f:
        pfrcp mm1, mm0
        pxor mm3, mm3
        punpckldq mm0, mm0
        pfcmpeq mm3, mm4
        pfrcpit1 mm0, mm1
        pfrcpit2 mm0, mm1
        movd eax, mm3
        pfmul mm0, qword ptr [unk_10bec2f0]
        test eax, eax
        pswapd mm1, mm0
        jne L02da
        mov eax, dword ptr [esp + 0x44]
        movq mm2, qword ptr [esp]
        movq mm5, qword ptr [esp + 8]
        movq mm3, qword ptr [esp + 0x10]
        movq mm6, qword ptr [esp + 0x18]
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
        movq mm2, qword ptr [esp + 0x20]
        movq mm5, qword ptr [esp + 0x28]
        movq mm3, qword ptr [esp + 0x30]
        movq mm6, qword ptr [esp + 0x38]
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
    L02da:
        femms
        add esp, 0x40
        ret 0xc
    }
}

// x3d_D3DXMatrixMultiplyTranspose
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixMultiplyTranspose(D3DXMATRIX *out,
    const D3DXMATRIX *left, const D3DXMATRIX *right)
{
    __asm {
        femms
        sub esp, 0x44
        mov edx, dword ptr [esp + 0x50]
        mov dword ptr [esp + 0x40], ebp
        mov ebp, esp
        and esp, 0xfffffff8
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [edx + 0x10]
        movq mm3, qword ptr [edx + 0x28]
        movq mm4, qword ptr [edx + 0x38]
        movq mm2, mm0
        punpckldq mm0, mm1
        punpckhdq mm2, mm1
        movq mm5, mm3
        movq qword ptr [esp], mm0
        movq qword ptr [esp + 0x10], mm2
        movq mm6, qword ptr [edx + 8]
        punpckldq mm3, mm4
        movq mm7, qword ptr [edx + 0x18]
        movq mm0, qword ptr [edx + 0x20]
        punpckhdq mm5, mm4
        movq mm1, mm6
        movq qword ptr [esp + 0x28], mm3
        movq qword ptr [esp + 0x38], mm5
        mov ecx, dword ptr [ebp + 0x4c]
        punpckldq mm6, mm7
        movq mm4, qword ptr [edx + 0x30]
        movq mm2, mm0
        punpckhdq mm1, mm7
        movq qword ptr [esp + 0x20], mm6
        punpckhdq mm0, mm4
        punpckldq mm2, mm4
        movq qword ptr [esp + 0x30], mm1
        movq qword ptr [esp + 0x18], mm0
        movq qword ptr [esp + 8], mm2
        mov eax, dword ptr [ebp + 0x48]
        movq mm0, qword ptr [esp]
        movq mm1, qword ptr [esp + 8]
        movq mm2, mm0
        movq mm3, mm1
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [ecx]
        pfmul mm1, qword ptr [ecx + 8]
        movq mm6, mm2
        movq mm7, mm3
        pfmul mm2, qword ptr [ecx + 0x10]
        pfmul mm3, qword ptr [ecx + 0x18]
        pfmul mm4, qword ptr [ecx + 0x20]
        pfmul mm5, qword ptr [ecx + 0x28]
        pfmul mm6, qword ptr [ecx + 0x30]
        pfmul mm7, qword ptr [ecx + 0x38]
        pfacc mm0, mm2
        pfacc mm1, mm3
        pfacc mm4, mm6
        pfacc mm5, mm7
        pfadd mm0, mm1
        pfadd mm4, mm5
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm4
        movq mm0, qword ptr [esp + 0x10]
        movq mm1, qword ptr [esp + 0x18]
        movq mm2, mm0
        movq mm3, mm1
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [ecx]
        pfmul mm1, qword ptr [ecx + 8]
        movq mm6, mm2
        movq mm7, mm3
        pfmul mm2, qword ptr [ecx + 0x10]
        pfmul mm3, qword ptr [ecx + 0x18]
        pfmul mm4, qword ptr [ecx + 0x20]
        pfmul mm5, qword ptr [ecx + 0x28]
        pfmul mm6, qword ptr [ecx + 0x30]
        pfmul mm7, qword ptr [ecx + 0x38]
        pfacc mm0, mm2
        pfacc mm1, mm3
        pfacc mm4, mm6
        pfacc mm5, mm7
        pfadd mm0, mm1
        pfadd mm4, mm5
        movq qword ptr [eax + 0x10], mm0
        movq qword ptr [eax + 0x18], mm4
        movq mm0, qword ptr [esp + 0x20]
        movq mm1, qword ptr [esp + 0x28]
        movq mm2, mm0
        movq mm3, mm1
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [ecx]
        pfmul mm1, qword ptr [ecx + 8]
        movq mm6, mm2
        movq mm7, mm3
        pfmul mm2, qword ptr [ecx + 0x10]
        pfmul mm3, qword ptr [ecx + 0x18]
        pfmul mm4, qword ptr [ecx + 0x20]
        pfmul mm5, qword ptr [ecx + 0x28]
        pfmul mm6, qword ptr [ecx + 0x30]
        pfmul mm7, qword ptr [ecx + 0x38]
        pfacc mm0, mm2
        pfacc mm1, mm3
        pfacc mm4, mm6
        pfacc mm5, mm7
        pfadd mm0, mm1
        pfadd mm4, mm5
        movq qword ptr [eax + 0x20], mm0
        movq qword ptr [eax + 0x28], mm4
        movq mm0, qword ptr [esp + 0x30]
        movq mm1, qword ptr [esp + 0x38]
        movq mm2, mm0
        movq mm3, mm1
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [ecx]
        pfmul mm1, qword ptr [ecx + 8]
        movq mm6, mm2
        movq mm7, mm3
        pfmul mm2, qword ptr [ecx + 0x10]
        pfmul mm3, qword ptr [ecx + 0x18]
        pfmul mm4, qword ptr [ecx + 0x20]
        pfmul mm5, qword ptr [ecx + 0x28]
        pfmul mm6, qword ptr [ecx + 0x30]
        pfmul mm7, qword ptr [ecx + 0x38]
        pfacc mm0, mm2
        pfacc mm1, mm3
        pfacc mm4, mm6
        pfacc mm5, mm7
        pfadd mm0, mm1
        pfadd mm4, mm5
        movq qword ptr [eax + 0x30], mm0
        movq qword ptr [eax + 0x38], mm4
        mov esp, ebp
        mov ebp, dword ptr [esp + 0x40]
        add esp, 0x44
        femms
        ret 0xc
    }
}

// x3d_D3DXMatrixInverse
// Verbatim, not a match: the original is a C++ call and return between two femms statements.
__declspec(naked) D3DXMATRIX *__stdcall x3d_D3DXMatrixInverse(D3DXMATRIX *out, FLOAT *determinant,
    const D3DXMATRIX *matrix)
{
    __asm {
        femms
        push dword ptr [esp + 0xc]
        push dword ptr [esp + 0xc]
        push dword ptr [esp + 0xc]
        call sub_10b9525f
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x3d_D3DXVec3Transform
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR4 *__stdcall x3d_D3DXVec3Transform(D3DXVECTOR4 *out,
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
        movq qword ptr [ecx], mm0
        movq qword ptr [ecx + 8], mm3
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x3d_D3DXVec3TransformNormal
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3TransformNormal(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix)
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
        pfmul mm3, qword ptr [edx + 8]
        pfadd mm1, mm2
        pfmul mm4, qword ptr [edx + 0x18]
        pfmul mm5, qword ptr [edx + 0x28]
        pfadd mm0, mm1
        pfadd mm4, mm5
        pfadd mm3, mm4
        movq qword ptr [ecx], mm0
        movd dword ptr [ecx + 8], mm3
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x3d_D3DXVec3Normalize
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3Normalize(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *vector)
{
    __asm {
        femms
        mov ecx, dword ptr [esp + 8]
        movq mm0, qword ptr [ecx]
        movq mm1, mm0
        movd mm2, dword ptr [ecx + 8]
        movq mm3, mm2
        pfmul mm0, mm0
        pfmul mm2, mm2
        pfadd mm0, mm2
        pfacc mm0, mm0
        movq mm5, mm0
        pfrsqrt mm4, mm0
        pfcmpgt mm5, qword ptr [unk_10bec370]
        movq mm2, mm4
        pfmul mm2, mm4
        pfrsqit1 mm0, mm2
        mov eax, dword ptr [esp + 4]
        pand mm1, mm5
        pand mm3, mm5
        pfrcpit2 mm0, mm4
        pfmul mm1, mm0
        pfmul mm3, mm0
        movq qword ptr [eax], mm1
        movd dword ptr [eax + 8], mm3
        femms
        ret 8
    }
}

// x3d_D3DXVec3BaryCentric
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3BaryCentric(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c, FLOAT f, FLOAT g)
{
    __asm {
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 0x10]
        mov eax, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        movq mm4, qword ptr [eax]
        movd mm6, dword ptr [esp + 0x14]
        movd mm1, dword ptr [edx + 8]
        movq mm2, qword ptr [ecx]
        movd mm3, dword ptr [ecx + 8]
        movd mm5, dword ptr [eax + 8]
        pfsub mm0, mm4
        movd mm7, dword ptr [esp + 0x18]
        pfsub mm1, mm5
        mov eax, dword ptr [esp + 4]
        pfsub mm2, mm4
        punpckldq mm6, mm6
        pfsub mm3, mm5
        pfmul mm0, mm6
        punpckldq mm7, mm7
        pfmul mm1, mm6
        pfadd mm0, mm4
        pfmul mm2, mm7
        pfadd mm1, mm5
        pfmul mm3, mm7
        pfadd mm0, mm2
        pfadd mm1, mm3
        movq qword ptr [eax], mm0
        movd dword ptr [eax + 8], mm1
        femms
        ret 0x18
    }
}

// x3d_D3DXVec3Hermite
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3Hermite(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *p1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *p2, const D3DXVECTOR3 *t2,
    FLOAT t)
{
    __asm {
        femms
        movd mm0, dword ptr [esp + 0x18]
        movq mm1, mm0
        pfmul mm1, mm1
        movq mm2, mm1
        pfmul mm2, mm0
        movq mm3, qword ptr [unk_10bec398]
        movq mm4, mm1
        movq mm7, mm2
        pfsub mm7, mm1
        pfmul mm4, mm3
        movq mm6, mm2
        pfmul mm1, qword ptr [unk_10bec3a0]
        pfmul mm2, mm3
        pfsub mm6, mm4
        movq mm5, mm1
        pfsub mm1, mm2
        pfadd mm6, mm0
        pfsub mm2, mm5
        pfadd mm2, qword ptr [unk_10bec388]
        mov eax, dword ptr [esp + 0x14]
        mov ecx, dword ptr [esp + 0x10]
        mov edx, dword ptr [esp + 0xc]
        punpckldq mm7, mm7
        punpckldq mm1, mm1
        punpckldq mm6, mm6
        punpckldq mm2, mm2
        movq mm5, mm7
        pfmul mm7, qword ptr [eax]
        movq mm0, mm1
        pfmul mm1, qword ptr [ecx]
        movd mm4, dword ptr [eax + 8]
        pfmul mm5, mm4
        movd mm3, dword ptr [ecx + 8]
        pfmul mm0, mm3
        mov ecx, dword ptr [esp + 8]
        mov eax, dword ptr [esp + 4]
        movq mm4, mm6
        pfmul mm6, qword ptr [edx]
        movq mm3, mm2
        pfadd mm1, mm7
        pfadd mm0, mm5
        pfmul mm2, qword ptr [ecx]
        movd mm7, dword ptr [edx + 8]
        pfmul mm4, mm7
        movd mm5, dword ptr [ecx + 8]
        pfmul mm3, mm5
        pfadd mm2, mm6
        pfadd mm3, mm4
        pfadd mm1, mm2
        pfadd mm0, mm3
        movq qword ptr [eax], mm1
        movd dword ptr [eax + 8], mm0
        femms
        ret 0x18
    }
}

// x3d_D3DXVec3CatmullRom
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3CatmullRom(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *p0, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *p2, const D3DXVECTOR3 *p3,
    FLOAT t)
{
    __asm {
        movd mm0, dword ptr [esp + 0x18]
        mov edx, dword ptr [esp + 8]
        movq mm1, mm0
        punpckldq mm0, mm0
        pfmul mm0, mm0
        punpckldq mm1, qword ptr [unk_10bec300]
        pfmul mm0, mm1
        movq mm3, mm1
        pfmul mm1, mm1
        pxor mm7, mm7
        pfsub mm0, mm1
        punpckldq mm1, mm1
        movq mm4, mm0
        punpckldq mm3, mm3
        pfmul mm0, qword ptr [unk_10bec310]
        movq mm5, mm0
        punpckldq mm0, mm4
        pxor mm3, qword ptr [unk_10bec320]
        punpckhdq mm5, mm7
        pfadd mm1, mm3
        pfsub mm1, mm0
        mov ecx, dword ptr [esp + 0xc]
        pfsub mm0, mm5
        movq mm2, mm1
        punpckhdq mm1, mm1
        movq mm3, mm0
        punpckldq mm0, mm0
        mov eax, dword ptr [esp + 0x10]
        punpckldq mm2, mm2
        movd mm7, dword ptr [edx + 8]
        movq mm4, mm1
        pfmul mm1, qword ptr [edx]
        punpckhdq mm3, mm3
        movq mm5, mm0
        pfmul mm0, qword ptr [ecx]
        movq mm6, mm2
        pfmul mm2, qword ptr [eax]
        pfmul mm4, mm7
        mov edx, dword ptr [esp + 0x14]
        movd mm7, dword ptr [ecx + 8]
        pfmul mm5, mm7
        pfadd mm0, mm1
        movd mm7, dword ptr [eax + 8]
        pfmul mm6, mm7
        mov eax, dword ptr [esp + 4]
        pfadd mm4, mm5
        movq mm7, mm3
        movd mm5, dword ptr [edx + 8]
        pfadd mm0, mm2
        pfmul mm3, qword ptr [edx]
        movq mm1, qword ptr [unk_10bec368]
        pfadd mm0, mm3
        pfmul mm7, mm5
        pfadd mm4, mm6
        pfmul mm0, mm1
        pfadd mm4, mm7
        movq qword ptr [eax], mm0
        pfmul mm4, mm1
        movd dword ptr [eax + 8], mm4
        femms
        ret 0x18
    }
}

// x3d_D3DXVec3Project
// Verbatim, not a match: the original is compiled C++ (a switch over the matrices that are given,
// with its jump table) around one 3DNow! block, the part between the last two femms. Labels are
// named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3Project(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *vector, const D3DVIEWPORT8 *viewport, const D3DXMATRIX *projection,
    const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x40
        mov ecx, dword ptr [ebp + 0x1c]
        xor eax, eax
        test ecx, ecx
        setne al
        push ebx
        mov ebx, dword ptr [ebp + 0x14]
        xor edx, edx
        push esi
        push edi
        mov edi, dword ptr [ebp + 0x18]
        shl eax, 1
        test edi, edi
        setne dl
        lea esi, [ebp - 0x40]
        or eax, edx
        xor edx, edx
        shl eax, 1
        test ebx, ebx
        setne dl
        or eax, edx
        cmp eax, 7
        ja L00f0
        jmp dword ptr [eax*4 + unk_10b95cd4]
        fldz
        fstp dword ptr [ebp - 8]
        fldz
        fstp dword ptr [ebp - 0xc]
        fldz
        fstp dword ptr [ebp - 0x10]
        fldz
        fstp dword ptr [ebp - 0x14]
        fldz
        fstp dword ptr [ebp - 0x1c]
        fldz
        fstp dword ptr [ebp - 0x20]
        fldz
        fstp dword ptr [ebp - 0x24]
        fldz
        fstp dword ptr [ebp - 0x28]
        fldz
        fstp dword ptr [ebp - 0x30]
        fldz
        fstp dword ptr [ebp - 0x34]
        fldz
        fstp dword ptr [ebp - 0x38]
        fldz
        fstp dword ptr [ebp - 0x3c]
        fld1
        fstp dword ptr [ebp - 4]
        fld1
        fstp dword ptr [ebp - 0x18]
        fld1
        fstp dword ptr [ebp - 0x2c]
        fld1
        fstp dword ptr [ebp - 0x40]
        jmp L00f0
        mov esi, ebx
        jmp L00f0
        mov esi, edi
        jmp L00f0
        femms
        push ebx
        push edi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        femms
        jmp L00f0
        mov esi, ecx
        jmp L00f0
        femms
        push ebx
        push ecx
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        femms
        jmp L00f0
        femms
        push edi
        push ecx
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        femms
        jmp L00f0
        femms
        push edi
        push ecx
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        push ebx
        lea eax, [ebp - 0x40]
        push eax
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        femms
    L00f0:
        push esi
        push dword ptr [ebp + 0xc]
        push dword ptr [ebp + 8]
        call sub_10b95915
        cmp dword ptr [ebp + 0x10], 0
        pop edi
        pop esi
        pop ebx
        je L0161
        femms
        mov eax, dword ptr [ebp + 8]
        mov ecx, dword ptr [ebp + 0x10]
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        movq mm2, qword ptr [ecx]
        pxor mm0, qword ptr [unk_10bec380]
        movq mm3, qword ptr [ecx + 8]
        movq mm4, qword ptr [ecx + 0x10]
        pi2fd mm2, mm2
        pi2fd mm3, mm3
        pfadd mm0, qword ptr [unk_10bec388]
        pfmul mm3, qword ptr [unk_10bec390]
        movq mm5, mm4
        punpckhdq mm5, mm5
        pfsub mm5, mm4
        pfmul mm0, mm3
        pfmul mm1, mm5
        pfadd mm1, mm4
        pfadd mm0, mm2
        movq qword ptr [eax], mm0
        movd dword ptr [eax + 8], mm1
        femms
    L0161:
        mov eax, dword ptr [ebp + 8]
        leave
        ret 0x18
    }
}

// x3d_D3DXVec3Unproject
// Verbatim, not a match: the original is compiled C++ (a switch over the matrices that are given,
// with its jump table) around one 3DNow! block, the part between the last two femms. Labels are
// named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3Unproject(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *vector, const D3DVIEWPORT8 *viewport, const D3DXMATRIX *projection,
    const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x40
        mov ecx, dword ptr [ebp + 0x1c]
        xor eax, eax
        push ebx
        mov ebx, dword ptr [ebp + 0x14]
        push esi
        xor esi, esi
        cmp ecx, esi
        setne al
        xor edx, edx
        push edi
        mov edi, dword ptr [ebp + 0x18]
        shl eax, 1
        cmp edi, esi
        setne dl
        or eax, edx
        xor edx, edx
        shl eax, 1
        cmp ebx, esi
        setne dl
        or eax, edx
        cmp eax, 7
        ja L0157
        jmp dword ptr [eax*4 + unk_10b95efa]
        fldz
        fstp dword ptr [ebp - 8]
        fldz
        fstp dword ptr [ebp - 0xc]
        fldz
        fstp dword ptr [ebp - 0x10]
        fldz
        fstp dword ptr [ebp - 0x14]
        fldz
        fstp dword ptr [ebp - 0x1c]
        fldz
        fstp dword ptr [ebp - 0x20]
        fldz
        fstp dword ptr [ebp - 0x24]
        fldz
        fstp dword ptr [ebp - 0x28]
        fldz
        fstp dword ptr [ebp - 0x30]
        fldz
        fstp dword ptr [ebp - 0x34]
        fldz
        fstp dword ptr [ebp - 0x38]
        fldz
        fstp dword ptr [ebp - 0x3c]
        fld1
        fstp dword ptr [ebp - 4]
        fld1
        fstp dword ptr [ebp - 0x18]
        fld1
        fstp dword ptr [ebp - 0x2c]
        fld1
        fstp dword ptr [ebp - 0x40]
        jmp L0157
        femms
        push ebx
        push esi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b9525f
        femms
        jmp L0157
        femms
        push edi
        push esi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b9525f
        femms
        jmp L0157
        femms
        push ebx
        push edi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        lea eax, [ebp - 0x40]
        push eax
        push esi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b9525f
        femms
        jmp L0157
        femms
        push ecx
        push esi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b9525f
        femms
        jmp L0157
        femms
        push ebx
        push ecx
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        lea eax, [ebp - 0x40]
        push eax
        push esi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b9525f
        femms
        jmp L0157
        femms
        push edi
        push ecx
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        lea eax, [ebp - 0x40]
        push eax
        push esi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b9525f
        femms
        jmp L0157
        femms
        push edi
        push ecx
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        push ebx
        lea eax, [ebp - 0x40]
        push eax
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        lea eax, [ebp - 0x40]
        push eax
        push esi
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b9525f
        femms
    L0157:
        cmp dword ptr [ebp + 0x10], esi
        pop edi
        pop esi
        pop ebx
        je L01f0
        femms
        mov eax, dword ptr [ebp + 0x10]
        mov ecx, dword ptr [ebp + 0xc]
        mov edx, dword ptr [ebp + 8]
        movq mm1, qword ptr [eax]
        movq mm2, qword ptr [eax + 8]
        movq mm0, qword ptr [ecx]
        pi2fd mm1, mm1
        movq mm4, qword ptr [eax + 0x10]
        pi2fd mm2, mm2
        movq mm3, mm2
        punpckhdq mm3, mm3
        pfrcp mm5, mm2
        pfrcp mm3, mm3
        pfsub mm0, mm1
        punpckldq mm5, mm3
        pfrcpit1 mm2, mm5
        movd mm3, dword ptr [ecx + 8]
        pfrcpit2 mm2, mm5
        pfmul mm2, qword ptr [unk_10bec398]
        movq mm5, mm4
        pfmul mm0, mm2
        punpckhdq mm5, mm5
        pfsub mm0, qword ptr [unk_10bec388]
        pfsub mm5, mm4
        pfrcp mm6, mm5
        pxor mm0, qword ptr [unk_10bec380]
        pfrcpit1 mm5, mm6
        pfrcpit2 mm5, mm6
        pfsub mm3, mm4
        pfmul mm3, mm5
        movq qword ptr [edx], mm0
        movd dword ptr [edx + 8], mm3
        femms
        lea eax, [ebp - 0x40]
        push eax
        push dword ptr [ebp + 8]
        jmp L01f7
    L01f0:
        lea eax, [ebp - 0x40]
        push eax
        push dword ptr [ebp + 0xc]
    L01f7:
        push dword ptr [ebp + 8]
        call sub_10b95915
        mov eax, dword ptr [ebp + 8]
        leave
        ret 0x18
    }
}

// x3d_D3DXVec3Unproject_K7
// Verbatim, not a match: the original is compiled C++ (a switch over the matrices that are given,
// with its jump table) around one 3DNow! block, the part between the last two femms. Labels are
// named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXVec3Unproject_K7(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *vector, const D3DVIEWPORT8 *viewport, const D3DXMATRIX *projection,
    const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0x40
        mov ecx, dword ptr [ebp + 0x1c]
        xor eax, eax
        push ebx
        mov ebx, dword ptr [ebp + 0x14]
        push esi
        xor esi, esi
        cmp ecx, esi
        setne al
        xor edx, edx
        push edi
        mov edi, dword ptr [ebp + 0x18]
        shl eax, 1
        cmp edi, esi
        setne dl
        or eax, edx
        xor edx, edx
        shl eax, 1
        cmp ebx, esi
        setne dl
        or eax, edx
        cmp eax, 7
        ja L0084
        jmp dword ptr [eax*4 + unk_10b9604d]
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b920c5
        pop ecx
        jmp L0084
        push ebx
        jmp L007a
        push edi
        jmp L007a
        push ebx
        push edi
        jmp L006d
        push ecx
        jmp L007a
        push ebx
        jmp L005a
        push edi
    L005a:
        push ecx
        jmp L006d
        push edi
        push ecx
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        push ebx
        lea eax, [ebp - 0x40]
        push eax
    L006d:
        lea eax, [ebp - 0x40]
        push eax
        call sub_10b959a0
        lea eax, [ebp - 0x40]
        push eax
    L007a:
        lea eax, [ebp - 0x40]
        push esi
        push eax
        call x3d_D3DXMatrixInverse_K7
    L0084:
        cmp dword ptr [ebp + 0x10], esi
        pop edi
        pop esi
        pop ebx
        je L011d
        femms
        mov eax, dword ptr [ebp + 0x10]
        mov ecx, dword ptr [ebp + 0xc]
        mov edx, dword ptr [ebp + 8]
        movq mm1, qword ptr [eax]
        movq mm2, qword ptr [eax + 8]
        movq mm0, qword ptr [ecx]
        pi2fd mm1, mm1
        movq mm4, qword ptr [eax + 0x10]
        pi2fd mm2, mm2
        movq mm3, mm2
        punpckhdq mm3, mm3
        pfrcp mm5, mm2
        pfrcp mm3, mm3
        pfsub mm0, mm1
        punpckldq mm5, mm3
        pfrcpit1 mm2, mm5
        movd mm3, dword ptr [ecx + 8]
        pfrcpit2 mm2, mm5
        pfmul mm2, qword ptr [unk_10bec398]
        movq mm5, mm4
        pfmul mm0, mm2
        punpckhdq mm5, mm5
        pfsub mm0, qword ptr [unk_10bec388]
        pfsub mm5, mm4
        pfrcp mm6, mm5
        pxor mm0, qword ptr [unk_10bec380]
        pfrcpit1 mm5, mm6
        pfrcpit2 mm5, mm6
        pfsub mm3, mm4
        pfmul mm3, mm5
        movq qword ptr [edx], mm0
        movd dword ptr [edx + 8], mm3
        femms
        lea eax, [ebp - 0x40]
        push eax
        push dword ptr [ebp + 8]
        jmp L0124
    L011d:
        lea eax, [ebp - 0x40]
        push eax
        push dword ptr [ebp + 0xc]
    L0124:
        push dword ptr [ebp + 8]
        call sub_10b95915
        mov eax, dword ptr [ebp + 8]
        leave
        ret 0x18
    }
}

// x3d_D3DXVec2Transform
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR4 *__stdcall x3d_D3DXVec2Transform(D3DXVECTOR4 *out,
    const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix)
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
        movq mm3, mm0
        pfmul mm0, qword ptr [edx]
        movq mm4, mm1
        pfmul mm1, qword ptr [edx + 0x10]
        pfadd mm0, qword ptr [edx + 0x30]
        pfmul mm3, qword ptr [edx + 8]
        pfmul mm4, qword ptr [edx + 0x18]
        pfadd mm0, mm1
        pfadd mm3, qword ptr [edx + 0x38]
        pfadd mm3, mm4
        movq qword ptr [ecx], mm0
        movq qword ptr [ecx + 8], mm3
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x3d_D3DXVec2TransformNormal
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR2 *__stdcall x3d_D3DXVec2TransformNormal(D3DXVECTOR2 *out,
    const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix)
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
        movq mm3, mm0
        pfmul mm0, qword ptr [edx]
        movq mm4, mm1
        pfmul mm1, qword ptr [edx + 0x10]
        pfadd mm0, mm1
        movq qword ptr [ecx], mm0
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x3d_D3DXVec2TransformCoord
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR2 *__stdcall x3d_D3DXVec2TransformCoord(D3DXVECTOR2 *out,
    const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix)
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
        movq mm3, mm0
        pfmul mm0, qword ptr [edx]
        movq mm4, mm1
        pfmul mm1, qword ptr [edx + 0x10]
        pfadd mm0, qword ptr [edx + 0x30]
        pfmul mm3, qword ptr [edx + 8]
        pfmul mm4, qword ptr [edx + 0x18]
        pfadd mm0, mm1
        pfadd mm3, qword ptr [edx + 0x38]
        pfadd mm3, mm4
        punpckhdq mm3, mm3
        pfrcp mm4, mm3
        pfrcpit1 mm3, mm4
        pfrcpit2 mm3, mm4
        pfmul mm0, mm3
        movq qword ptr [ecx], mm0
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x3d_D3DXVec2Hermite
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR2 *__stdcall x3d_D3DXVec2Hermite(D3DXVECTOR2 *out,
    const D3DXVECTOR2 *p1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *p2, const D3DXVECTOR2 *t2,
    FLOAT t)
{
    __asm {
        femms
        movd mm0, dword ptr [esp + 0x18]
        movq mm1, mm0
        pfmul mm1, mm1
        movq mm2, mm1
        pfmul mm2, mm0
        movq mm3, qword ptr [unk_10bec398]
        movq mm4, mm1
        movq mm7, mm2
        pfsub mm7, mm1
        pfmul mm4, mm3
        movq mm6, mm2
        pfmul mm1, qword ptr [unk_10bec3a0]
        pfmul mm2, mm3
        pfsub mm6, mm4
        movq mm5, mm1
        pfsub mm1, mm2
        pfadd mm6, mm0
        pfsub mm2, mm5
        pfadd mm2, qword ptr [unk_10bec388]
        mov eax, dword ptr [esp + 4]
        mov ecx, dword ptr [esp + 8]
        punpckldq mm1, mm1
        mov edx, dword ptr [esp + 0xc]
        punpckldq mm6, mm6
        punpckldq mm7, mm7
        punpckldq mm2, mm2
        pfmul mm2, qword ptr [ecx]
        mov ecx, dword ptr [esp + 0x10]
        pfmul mm6, qword ptr [edx]
        mov edx, dword ptr [esp + 0x14]
        pfadd mm2, mm6
        pfmul mm1, qword ptr [ecx]
        pfmul mm7, qword ptr [edx]
        pfadd mm1, mm7
        pfadd mm2, mm1
        movq qword ptr [eax], mm2
        femms
        ret 0x18
    }
}

// x3d_D3DXVec2BaryCentric
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR2 *__stdcall x3d_D3DXVec2BaryCentric(D3DXVECTOR2 *out,
    const D3DXVECTOR2 *a, const D3DXVECTOR2 *b, const D3DXVECTOR2 *c, FLOAT f, FLOAT g)
{
    __asm {
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 0x10]
        mov eax, dword ptr [esp + 8]
        movd mm6, dword ptr [esp + 0x14]
        movq mm0, qword ptr [edx]
        movq mm2, qword ptr [ecx]
        movq mm4, qword ptr [eax]
        punpckldq mm6, mm6
        movd mm7, dword ptr [esp + 0x18]
        pfsub mm0, mm4
        mov eax, dword ptr [esp + 4]
        punpckldq mm7, mm7
        pfmul mm0, mm6
        pfsub mm2, mm4
        pfadd mm4, mm0
        pfmul mm2, mm7
        pfadd mm4, mm2
        movq qword ptr [eax], mm4
        femms
        ret 0x18
    }
}

// x3d_D3DXVec2Normalize
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR2 *__stdcall x3d_D3DXVec2Normalize(D3DXVECTOR2 *out,
    const D3DXVECTOR2 *vector)
{
    __asm {
        mov edx, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        movq mm1, mm0
        pfmul mm0, mm0
        mov eax, dword ptr [esp + 4]
        pfacc mm0, mm0
        movq mm2, mm0
        pfrsqrt mm4, mm0
        pfcmpgt mm2, qword ptr [unk_10bec370]
        movq mm5, mm4
        pfmul mm4, mm4
        pfrsqit1 mm4, mm0
        pand mm1, mm2
        pfrcpit2 mm4, mm5
        pfmul mm1, mm4
        movq qword ptr [eax], mm1
        femms
        ret 8
    }
}

// x3d_D3DXVec2CatmullRom
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR2 *__stdcall x3d_D3DXVec2CatmullRom(D3DXVECTOR2 *out,
    const D3DXVECTOR2 *p0, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *p2, const D3DXVECTOR2 *p3,
    FLOAT t)
{
    __asm {
        movd mm0, dword ptr [esp + 0x18]
        movq mm1, mm0
        punpckldq mm0, mm0
        pfmul mm0, mm0
        punpckldq mm1, qword ptr [unk_10bec300]
        pfmul mm0, mm1
        movq mm3, mm1
        pfmul mm1, mm1
        mov edx, dword ptr [esp + 8]
        pxor mm7, mm7
        pfsub mm0, mm1
        punpckldq mm1, mm1
        movq mm4, mm0
        punpckldq mm3, mm3
        pfmul mm0, qword ptr [unk_10bec310]
        movq mm5, mm0
        punpckldq mm0, mm4
        pxor mm3, qword ptr [unk_10bec320]
        punpckhdq mm5, mm7
        pfadd mm1, mm3
        mov ecx, dword ptr [esp + 0xc]
        pfsub mm1, mm0
        pfsub mm0, mm5
        movq mm2, mm1
        punpckhdq mm1, mm1
        movq mm3, mm0
        punpckldq mm0, mm0
        mov eax, dword ptr [esp + 0x10]
        punpckldq mm2, mm2
        pfmul mm1, qword ptr [edx]
        punpckhdq mm3, mm3
        pfmul mm0, qword ptr [ecx]
        pfmul mm2, qword ptr [eax]
        pfadd mm0, mm1
        mov edx, dword ptr [esp + 0x14]
        pfadd mm4, mm5
        mov eax, dword ptr [esp + 4]
        pfadd mm0, mm2
        pfmul mm3, qword ptr [edx]
        pfadd mm0, mm3
        pfmul mm0, qword ptr [unk_10bec368]
        movq qword ptr [eax], mm0
        femms
        ret 0x18
    }
}

// x3d_D3DXVec4Transform
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR4 *__stdcall x3d_D3DXVec4Transform(D3DXVECTOR4 *out,
    const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix)
{
    __asm {
        femms
        mov eax, dword ptr [esp + 4]
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 8]
        movq mm0, qword ptr [ecx]
        movq mm1, mm0
        punpckldq mm0, mm0
        punpckhdq mm1, mm1
        movq mm2, qword ptr [ecx + 8]
        movq mm3, mm2
        punpckldq mm2, mm2
        punpckhdq mm3, mm3
        movq mm4, mm0
        pfmul mm0, qword ptr [edx]
        movq mm5, mm1
        pfmul mm1, qword ptr [edx + 0x10]
        movq mm6, mm2
        pfmul mm2, qword ptr [edx + 0x20]
        movq mm7, mm3
        pfmul mm3, qword ptr [edx + 0x30]
        pfadd mm0, mm1
        pfmul mm4, qword ptr [edx + 8]
        pfadd mm2, mm3
        pfmul mm5, qword ptr [edx + 0x18]
        pfmul mm6, qword ptr [edx + 0x28]
        pfmul mm7, qword ptr [edx + 0x38]
        pfadd mm0, mm2
        pfadd mm4, mm5
        pfadd mm6, mm7
        pfadd mm4, mm6
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm4
        femms
        mov eax, dword ptr [esp + 4]
        ret 0xc
    }
}

// x3d_D3DXVec4Normalize
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR4 *__stdcall x3d_D3DXVec4Normalize(D3DXVECTOR4 *out,
    const D3DXVECTOR4 *vector)
{
    __asm {
        femms
        mov ecx, dword ptr [esp + 8]
        movq mm0, qword ptr [ecx]
        movq mm1, mm0
        movq mm2, qword ptr [ecx + 8]
        movq mm3, mm2
        pfmul mm0, mm0
        pfmul mm2, mm2
        pfadd mm0, mm2
        pfacc mm0, mm0
        mov eax, dword ptr [esp + 4]
        movq mm5, mm0
        pfrsqrt mm4, mm0
        pfcmpgt mm5, qword ptr [unk_10bec370]
        movq mm2, mm4
        pfmul mm2, mm4
        pfrsqit1 mm0, mm2
        pand mm1, mm5
        pand mm3, mm5
        pfrcpit2 mm0, mm4
        pfmul mm1, mm0
        pfmul mm3, mm0
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm3
        femms
        ret 8
    }
}

// x3d_D3DXVec4Cross
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR4 *__stdcall x3d_D3DXVec4Cross(D3DXVECTOR4 *out, const D3DXVECTOR4 *a,
    const D3DXVECTOR4 *b, const D3DXVECTOR4 *c)
{
    __asm {
        push ebx
        femms
        mov ebx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 0x10]
        mov edx, dword ptr [esp + 0x14]
        mov eax, dword ptr [esp + 8]
        movq mm0, qword ptr [ecx]
        movq mm1, qword ptr [edx]
        movq mm2, qword ptr [ecx + 8]
        movq mm3, qword ptr [edx + 8]
        movq mm4, mm3
        movq mm6, mm2
        punpckhdq mm4, mm4
        punpckhdq mm6, mm6
        movq mm5, mm2
        movq mm7, mm3
        punpckldq mm5, mm5
        punpckldq mm7, mm7
        punpckhdq mm5, mm0
        punpckhdq mm7, mm1
        pfmul mm4, mm5
        pfmul mm6, mm7
        pfsub mm4, mm6
        movq mm5, mm0
        punpckhdq mm5, mm2
        movq mm6, mm3
        punpckldq mm6, mm1
        pfmul mm5, mm6
        movq mm6, mm1
        punpckhdq mm6, mm3
        movq mm7, mm2
        punpckldq mm7, mm0
        pfmul mm6, mm7
        pfsub mm5, mm6
        movq mm6, mm1
        punpckldq mm6, mm6
        punpckldq mm2, mm2
        punpckhdq mm2, mm0
        punpckldq mm3, mm3
        punpckldq mm0, mm0
        pfmul mm6, mm2
        punpckhdq mm3, mm1
        pfmul mm0, mm3
        pfsub mm6, mm0
        movq mm0, qword ptr [ebx]
        movq mm1, qword ptr [ebx + 8]
        movq mm7, qword ptr [unk_10bec380]
        movq mm2, mm4
        movq mm3, mm0
        punpckldq mm2, mm2
        punpckldq mm3, mm3
        pxor mm2, mm7
        punpckhdq mm0, mm3
        pfmul mm2, mm0
        movq mm0, mm7
        movq mm3, mm4
        movq mm7, mm5
        punpckhdq mm3, mm3
        punpckhdq mm7, mm7
        punpckldq mm3, mm5
        punpckldq mm7, mm6
        pfmul mm3, mm1
        pfmul mm7, mm1
        pxor mm3, mm0
        pxor mm7, mm0
        pfacc mm3, mm7
        movq mm7, mm0
        movq mm0, qword ptr [ebx]
        pfsub mm2, mm3
        movq qword ptr [eax], mm2
        punpckhdq mm4, mm5
        pxor mm4, mm7
        movq mm2, mm5
        psrlq mm7, 0x20
        punpckldq mm2, mm6
        pxor mm2, mm7
        punpckhdq mm6, mm6
        movq mm3, mm1
        punpckldq mm3, mm3
        pxor mm6, mm7
        punpckhdq mm1, mm3
        psllq mm7, 0x20
        pfmul mm4, mm0
        pfmul mm2, mm0
        pfmul mm1, mm6
        pxor mm4, mm7
        pxor mm2, mm7
        pfacc mm4, mm2
        pfadd mm1, mm4
        movq qword ptr [eax + 8], mm1
        femms
        pop ebx
        ret 0x10
    }
}

// x3d_D3DXVec4BaryCentric
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR4 *__stdcall x3d_D3DXVec4BaryCentric(D3DXVECTOR4 *out,
    const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c, FLOAT f, FLOAT g)
{
    __asm {
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 0x10]
        mov eax, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [edx + 8]
        movq mm2, qword ptr [ecx]
        movq mm3, qword ptr [ecx + 8]
        movq mm4, qword ptr [eax]
        movq mm5, qword ptr [eax + 8]
        movd mm6, dword ptr [esp + 0x14]
        movd mm7, dword ptr [esp + 0x18]
        pfsub mm0, mm4
        pfsub mm1, mm5
        mov eax, dword ptr [esp + 4]
        pfsub mm2, mm4
        pfsub mm3, mm5
        punpckldq mm6, mm6
        punpckldq mm7, mm7
        pfmul mm0, mm6
        pfmul mm1, mm6
        pfmul mm2, mm7
        pfadd mm0, mm4
        pfmul mm3, mm7
        pfadd mm1, mm5
        pfadd mm0, mm2
        pfadd mm1, mm3
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm1
        femms
        ret 0x18
    }
}

// x3d_D3DXVec4Hermite
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR4 *__stdcall x3d_D3DXVec4Hermite(D3DXVECTOR4 *out,
    const D3DXVECTOR4 *p1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *p2, const D3DXVECTOR4 *t2,
    FLOAT t)
{
    __asm {
        femms
        movd mm0, dword ptr [esp + 0x18]
        movq mm1, mm0
        pfmul mm1, mm1
        movq mm2, mm1
        pfmul mm2, mm0
        movq mm3, qword ptr [unk_10bec398]
        movq mm4, mm1
        movq mm7, mm2
        pfsub mm7, mm1
        pfmul mm4, mm3
        movq mm6, mm2
        pfmul mm1, qword ptr [unk_10bec3a0]
        pfmul mm2, mm3
        pfsub mm6, mm4
        movq mm5, mm1
        pfsub mm1, mm2
        pfadd mm6, mm0
        pfsub mm2, mm5
        pfadd mm2, qword ptr [unk_10bec388]
        mov eax, dword ptr [esp + 0x14]
        mov ecx, dword ptr [esp + 0x10]
        mov edx, dword ptr [esp + 0xc]
        punpckldq mm7, mm7
        punpckldq mm1, mm1
        punpckldq mm6, mm6
        punpckldq mm2, mm2
        movq mm5, mm7
        pfmul mm7, qword ptr [eax]
        movq mm0, mm1
        pfmul mm1, qword ptr [ecx]
        pfmul mm5, qword ptr [eax + 8]
        pfmul mm0, qword ptr [ecx + 8]
        mov ecx, dword ptr [esp + 8]
        mov eax, dword ptr [esp + 4]
        movq mm4, mm6
        pfmul mm6, qword ptr [edx]
        movq mm3, mm2
        pfmul mm2, qword ptr [ecx]
        pfmul mm4, qword ptr [edx + 8]
        pfmul mm3, qword ptr [ecx + 8]
        pfadd mm1, mm7
        pfadd mm0, mm5
        pfadd mm2, mm6
        pfadd mm3, mm4
        pfadd mm1, mm2
        pfadd mm0, mm3
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm0
        femms
        ret 0x18
    }
}

// x3d_D3DXVec4CatmullRom
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR4 *__stdcall x3d_D3DXVec4CatmullRom(D3DXVECTOR4 *out,
    const D3DXVECTOR4 *p0, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *p2, const D3DXVECTOR4 *p3,
    FLOAT t)
{
    __asm {
        movd mm0, dword ptr [esp + 0x18]
        mov edx, dword ptr [esp + 8]
        movq mm1, mm0
        punpckldq mm0, mm0
        pfmul mm0, mm0
        punpckldq mm1, qword ptr [unk_10bec300]
        pfmul mm0, mm1
        movq mm3, mm1
        pfmul mm1, mm1
        pxor mm7, mm7
        pfsub mm0, mm1
        punpckldq mm1, mm1
        movq mm4, mm0
        punpckldq mm3, mm3
        pfmul mm0, qword ptr [unk_10bec310]
        movq mm5, mm0
        punpckldq mm0, mm4
        pxor mm3, qword ptr [unk_10bec320]
        punpckhdq mm5, mm7
        pfadd mm1, mm3
        pfsub mm1, mm0
        mov ecx, dword ptr [esp + 0xc]
        pfsub mm0, mm5
        movq mm2, mm1
        punpckhdq mm1, mm1
        movq mm3, mm0
        punpckldq mm0, mm0
        mov eax, dword ptr [esp + 0x10]
        punpckldq mm2, mm2
        movq mm4, mm1
        pfmul mm1, qword ptr [edx]
        punpckhdq mm3, mm3
        movq mm5, mm0
        pfmul mm0, qword ptr [ecx]
        movq mm6, mm2
        pfmul mm2, qword ptr [eax]
        movq mm7, mm3
        pfmul mm4, qword ptr [edx + 8]
        mov edx, dword ptr [esp + 0x14]
        pfmul mm5, qword ptr [ecx + 8]
        pfadd mm0, mm1
        pfmul mm6, qword ptr [eax + 8]
        mov eax, dword ptr [esp + 4]
        pfadd mm4, mm5
        pfadd mm0, mm2
        pfmul mm3, qword ptr [edx]
        movq mm1, qword ptr [unk_10bec368]
        pfadd mm0, mm3
        pfmul mm7, qword ptr [edx + 8]
        pfadd mm4, mm6
        pfmul mm0, mm1
        pfadd mm4, mm7
        movq qword ptr [eax], mm0
        pfmul mm4, mm1
        movq qword ptr [eax + 8], mm4
        femms
        ret 0x18
    }
}

// x3d_D3DXPlaneFromPointNormal
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXPLANE *__stdcall x3d_D3DXPlaneFromPointNormal(D3DXPLANE *out,
    const D3DXVECTOR3 *point, const D3DXVECTOR3 *normal)
{
    __asm {
        femms
        mov eax, dword ptr [esp + 4]
        mov edx, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        movd mm1, dword ptr [edx + 8]
        movq mm2, qword ptr [ecx]
        movd mm3, dword ptr [ecx + 8]
        pfmul mm2, mm0
        pfmul mm3, mm1
        pfacc mm2, mm2
        pfadd mm2, mm3
        movq qword ptr [eax], mm0
        pxor mm2, qword ptr [unk_10bec378]
        movd dword ptr [eax + 8], mm1
        movd dword ptr [eax + 0xc], mm2
        femms
        ret 0xc
    }
}

// x3d_D3DXPlaneFromPoints
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXPLANE *__stdcall x3d_D3DXPlaneFromPoints(D3DXPLANE *out, const D3DXVECTOR3 *a,
    const D3DXVECTOR3 *b, const D3DXVECTOR3 *c)
{
    __asm {
        femms
        mov eax, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 0x10]
        mov edx, dword ptr [esp + 8]
        movq mm3, qword ptr [unk_10bec380]
        movq mm0, qword ptr [edx]
        movd mm1, dword ptr [edx + 8]
        movq mm2, mm1
        movq mm4, mm0
        movd mm6, dword ptr [ecx + 8]
        punpckldq mm1, mm1
        punpckldq mm6, qword ptr [eax + 8]
        pfsub mm0, qword ptr [eax]
        pfsub mm1, mm6
        pfsub mm4, qword ptr [ecx]
        pxor mm7, mm7
        pfsub mm7, mm4
        movq mm5, mm0
        punpckhdq mm0, mm7
        pfmul mm0, mm1
        movq mm6, mm7
        punpckldq mm6, mm1
        punpckhdq mm1, mm3
        punpckldq mm1, mm5
        pfmul mm1, mm6
        pfacc mm0, mm1
        pxor mm0, mm3
        movq mm1, mm4
        punpckldq mm4, mm7
        punpckhdq mm1, mm4
        pfmul mm1, mm5
        pfacc mm1, mm1
        movq mm6, mm0
        movq mm7, mm1
        psllq mm7, 0x20
        pfmul mm6, mm6
        pfmul mm7, mm7
        pfadd mm6, mm7
        pfacc mm6, mm6
        movq mm5, mm6
        pfrsqrt mm4, mm6
        pfcmpgt mm5, qword ptr [unk_10bec370]
        movq mm7, mm4
        pfmul mm7, mm4
        pfrsqit1 mm6, mm7
        pand mm0, mm5
        pand mm1, mm5
        pfrcpit2 mm6, mm4
        pfmul mm0, mm6
        pfmul mm1, mm6
        mov eax, dword ptr [esp + 4]
        movq mm4, mm0
        movq mm5, mm1
        pfmul mm0, qword ptr [edx]
        pfmul mm1, mm2
        pfacc mm0, mm0
        pfadd mm0, mm1
        punpckldq mm5, mm0
        pxor mm5, mm3
        movq qword ptr [eax], mm4
        movq qword ptr [eax + 8], mm5
        femms
        ret 0x10
    }
}

// x3d_D3DXPlaneIntersectLine
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXVECTOR3 *__stdcall x3d_D3DXPlaneIntersectLine(D3DXVECTOR3 *out,
    const D3DXPLANE *plane, const D3DXVECTOR3 *start, const D3DXVECTOR3 *end)
{
    __asm {
        mov eax, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0x10]
        movq mm0, qword ptr [eax]
        movq mm1, qword ptr [eax + 8]
        mov ecx, dword ptr [esp + 0xc]
        movq mm4, qword ptr [edx]
        movd mm5, dword ptr [edx + 8]
        movq mm3, mm1
        movq mm2, mm0
        movq mm6, qword ptr [ecx]
        pfmul mm2, mm4
        pfmul mm3, mm5
        movd mm7, dword ptr [ecx + 8]
        movq mm4, mm0
        pfadd mm2, mm3
        movq mm5, mm1
        pfmul mm4, mm6
        pfmul mm5, mm7
        pfadd mm4, mm5
        pxor mm3, mm3
        pfsub mm4, mm2
        punpckldq mm7, qword ptr [unk_10bec2f0]
        movq mm2, mm0
        pfacc mm4, mm4
        pfcmpeq mm3, mm4
        movd eax, mm3
        test eax, eax
        pfrcp mm5, mm4
        mov eax, dword ptr [esp + 4]
        movq mm3, mm1
        pfmul mm2, mm6
        je L007b
        xor eax, eax
        femms
        ret 0x10
    L007b:
        pfmul mm3, mm7
        pfrcpit1 mm4, mm5
        pfadd mm2, mm3
        movq mm3, qword ptr [edx]
        pfrcpit2 mm4, mm5
        pfacc mm2, mm2
        movd mm5, dword ptr [edx + 8]
        pfsub mm3, mm6
        pfmul mm2, mm4
        pfsub mm5, mm7
        pfmul mm3, mm2
        pfmul mm5, mm2
        pfadd mm3, mm6
        pfadd mm5, mm7
        movq qword ptr [eax], mm3
        movd dword ptr [eax + 8], mm5
        femms
        ret 0x10
    }
}

// x3d_D3DXPlaneNormalize
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXPLANE *__stdcall x3d_D3DXPlaneNormalize(D3DXPLANE *out,
    const D3DXPLANE *plane)
{
    __asm {
        mov edx, dword ptr [esp + 8]
        movq mm0, qword ptr [edx]
        movq mm2, qword ptr [edx + 8]
        movq mm1, mm0
        movq mm3, mm2
        pand mm2, qword ptr [unk_10bec350]
        pfmul mm0, mm0
        pfmul mm2, mm2
        pfadd mm0, mm2
        pfacc mm0, mm0
        movq mm5, mm0
        pfrsqrt mm4, mm0
        pfcmpgt mm5, qword ptr [unk_10bec370]
        movq mm2, mm4
        pfmul mm2, mm4
        pfrsqit1 mm0, mm2
        mov eax, dword ptr [esp + 4]
        pand mm1, mm5
        pand mm3, mm5
        pfrcpit2 mm0, mm4
        pfmul mm1, mm0
        pfmul mm3, mm0
        movq qword ptr [eax], mm1
        movq qword ptr [eax + 8], mm3
        femms
        ret 8
    }
}

// x3d_D3DXPlaneTransform
// ORIGINAL-ASM: hand-scheduled 3DNow! code, kept as the instructions of a naked function.
// Labels are named by their offset from the function start.
__declspec(naked) D3DXPLANE *__stdcall x3d_D3DXPlaneTransform(D3DXPLANE *out,
    const D3DXPLANE *plane, const D3DXMATRIX *matrix)
{
    __asm {
        femms
        mov ecx, dword ptr [esp + 8]
        mov edx, dword ptr [esp + 0xc]
        movq mm0, qword ptr [ecx]
        movq mm1, mm0
        punpckldq mm0, mm0
        punpckhdq mm1, mm1
        movq mm2, qword ptr [ecx + 8]
        movq mm3, mm2
        punpckldq mm2, mm2
        punpckhdq mm3, mm3
        movq mm4, mm0
        pfmul mm0, qword ptr [edx]
        movq mm5, mm1
        pfmul mm1, qword ptr [edx + 0x10]
        movq mm6, mm2
        pfmul mm2, qword ptr [edx + 0x20]
        movq mm7, mm3
        pfmul mm3, qword ptr [edx + 0x30]
        pfadd mm0, mm1
        pfmul mm4, qword ptr [edx + 8]
        pfadd mm2, mm3
        pfmul mm5, qword ptr [edx + 0x18]
        mov eax, dword ptr [esp + 4]
        pfmul mm6, qword ptr [edx + 0x28]
        pfmul mm7, qword ptr [edx + 0x38]
        pfadd mm0, mm2
        pfadd mm4, mm5
        pfadd mm6, mm7
        pfadd mm4, mm6
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm4
        femms
        ret 0xc
    }
}
