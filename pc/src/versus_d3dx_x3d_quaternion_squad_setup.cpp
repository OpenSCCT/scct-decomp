// versus_d3dx_x3d_quaternion_squad_setup.cpp -- D3DX 3DNow! quaternion squad setup routine

#include "d3dx_math_cpu_implementations.h"

// Constants of the D3DX 3DNow! math routines. Their names are not recovered.
extern "C" unsigned __int64 unk_10bec318;
extern "C" unsigned __int64 unk_10bec328;
extern "C" unsigned __int64 unk_10bec338;
extern "C" unsigned __int64 unk_10bec340;
extern "C" unsigned __int64 unk_10bec348;
extern "C" unsigned __int64 unk_10bec350;
extern "C" unsigned __int64 unk_10bec370;
extern "C" unsigned __int64 unk_10bec388;
extern "C" unsigned __int64 unk_10bec3d0;
extern "C" unsigned __int64 unk_10beca60;

// Helpers of the D3DX 3DNow! math routines. Their names and signatures are not recovered.
extern "C" void sub_10b97bc0();
extern "C" void sub_10b981a0();
extern "C" void sub_10b982c0();

// x3d_D3DXQuaternionSquadSetup
// ORIGINAL-ASM: hand-scheduled 3DNow! code. femms sits between pop ebp and ret, which no
// compiler emits, so the body is kept as the instructions of a naked function. Labels
// are named by their offset from the function start.
__declspec(naked) void __stdcall x3d_D3DXQuaternionSquadSetup(D3DXQUATERNION *outA, D3DXQUATERNION *outB,
    D3DXQUATERNION *outC, const D3DXQUATERNION *q0, const D3DXQUATERNION *q1,
    const D3DXQUATERNION *q2, const D3DXQUATERNION *q3)
{
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xa0
        and esp, 0xfffffff8
        mov edx, dword ptr [ebp + 0x14]
        mov ecx, dword ptr [ebp + 0x18]
        movq mm0, qword ptr [edx]
        movq mm1, qword ptr [edx + 8]
        movq mm2, mm0
        movq mm3, mm1
        movq qword ptr [esp], mm0
        movq qword ptr [esp + 8], mm1
        movq mm4, qword ptr [ecx]
        movq mm5, qword ptr [ecx + 8]
        movq qword ptr [esp + 0x10], mm4
        pfadd mm0, mm4
        movq qword ptr [esp + 0x18], mm5
        pfadd mm1, mm5
        pfsub mm2, mm4
        pfmul mm0, mm0
        pfsub mm3, mm5
        pfmul mm1, mm1
        mov edx, dword ptr [ebp + 0x1c]
        pfmul mm2, mm2
        pfmul mm3, mm3
        pfadd mm0, mm1
        pfadd mm2, mm3
        movq mm6, qword ptr [edx]
        movq mm7, qword ptr [edx + 8]
        movq qword ptr [esp + 0x20], mm6
        movq qword ptr [esp + 0x28], mm7
        movq mm1, mm4
        movq mm3, mm5
        pfadd mm4, mm6
        pfadd mm5, mm7
        pfsub mm1, mm6
        pfsub mm3, mm7
        pfmul mm4, mm4
        pfmul mm5, mm5
        pfmul mm1, mm1
        pfmul mm3, mm3
        pfadd mm4, mm5
        pfadd mm1, mm3
        pfacc mm0, mm4
        pfacc mm2, mm1
        pfcmpgt mm2, mm0
        packsswb mm2, mm2
        movd eax, mm2
        test eax, 1
        movq mm0, qword ptr [unk_10bec328]
        je L00dc
        mov edx, dword ptr [ebp + 0x14]
        movq mm1, mm0
        movq mm2, mm0
        pxor mm1, qword ptr [edx]
        pxor mm2, qword ptr [edx + 8]
        movq qword ptr [esp], mm1
        movq qword ptr [esp + 8], mm2
    L00dc:
        test eax, 0x10000
        je L00fd
        mov ecx, dword ptr [ebp + 0x1c]
        movq mm1, mm0
        movq mm2, mm0
        pxor mm1, qword ptr [ecx]
        pxor mm2, qword ptr [ecx + 8]
        movq qword ptr [esp + 0x20], mm1
        movq qword ptr [esp + 0x28], mm2
    L00fd:
        mov ecx, dword ptr [ebp + 0x20]
        movq mm6, qword ptr [esp + 0x20]
        movq mm7, qword ptr [esp + 0x28]
        movq mm1, qword ptr [ecx]
        movq mm4, qword ptr [ecx + 8]
        movq mm3, mm6
        movq mm5, mm7
        pfadd mm6, mm1
        movq qword ptr [esp + 0x30], mm1
        pfadd mm7, mm4
        movq qword ptr [esp + 0x38], mm4
        pfsub mm3, mm1
        pfsub mm5, mm4
        pfmul mm6, mm6
        pfmul mm7, mm7
        pfmul mm3, mm3
        pfmul mm5, mm5
        pfadd mm6, mm7
        pfadd mm3, mm5
        pfacc mm6, mm6
        pfacc mm3, mm3
        pfcmpgt mm3, mm6
        movd eax, mm3
        test eax, 1
        je L0176
        mov edx, dword ptr [ebp + 0x20]
        movq mm2, mm0
        pxor mm0, qword ptr [edx]
        pxor mm2, qword ptr [edx + 8]
        movq qword ptr [esp + 0x30], mm0
        movq qword ptr [esp + 0x38], mm2
    L0176:
        movq mm0, qword ptr [esp + 0x10]
        movq mm1, mm0
        movq mm2, qword ptr [esp + 0x18]
        movq mm3, mm2
        pfmul mm0, mm0
        pfmul mm2, mm2
        pfadd mm0, mm2
        pfacc mm0, mm0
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
        movq qword ptr [esp + 0x40], mm1
        movq qword ptr [esp + 0x48], mm3
        movq mm2, qword ptr [esp]
        movq mm3, qword ptr [esp + 8]
        movq mm4, mm2
        movq mm5, mm3
        movq mm0, qword ptr [esp + 0x40]
        punpckhdq mm4, mm2
        punpckhdq mm5, mm3
        movq mm1, qword ptr [esp + 0x48]
        punpckldq mm4, mm2
        punpckldq mm5, mm3
        movq mm6, mm4
        movq mm7, mm5
        pfmul mm2, mm1
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        pxor mm2, qword ptr [unk_10bec318]
        pfmul mm5, mm0
        pfmul mm4, mm1
        pfadd mm2, mm3
        movq mm3, qword ptr [esp]
        pfsub mm4, mm5
        movq mm5, qword ptr [esp + 8]
        pfmul mm7, mm1
        pxor mm6, qword ptr [unk_10bec318]
        pfacc mm4, mm2
        pfmul mm6, mm0
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        movq qword ptr [esp + 0x80], mm4
        pfmul mm5, mm1
        pfadd mm6, mm7
        pfsub mm5, mm3
        pfacc mm6, mm5
        movq qword ptr [esp + 0x88], mm6
        movq mm2, qword ptr [esp + 0x20]
        movq mm3, qword ptr [esp + 0x28]
        movq mm4, mm2
        movq mm5, mm3
        movq mm0, qword ptr [esp + 0x40]
        punpckhdq mm4, mm2
        punpckhdq mm5, mm3
        movq mm1, qword ptr [esp + 0x48]
        punpckldq mm4, mm2
        punpckldq mm5, mm3
        movq mm6, mm4
        movq mm7, mm5
        pfmul mm2, mm1
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        pxor mm2, qword ptr [unk_10bec318]
        pfmul mm5, mm0
        pfmul mm4, mm1
        pfadd mm2, mm3
        movq mm3, qword ptr [esp + 0x20]
        pfsub mm4, mm5
        movq mm5, qword ptr [esp + 0x28]
        pfmul mm7, mm1
        pxor mm6, qword ptr [unk_10bec318]
        pfacc mm4, mm2
        pfmul mm6, mm0
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        movq qword ptr [esp + 0x90], mm4
        pfmul mm5, mm1
        pfadd mm6, mm7
        pfsub mm5, mm3
        pfacc mm6, mm5
        movq qword ptr [esp + 0x98], mm6
        sub esp, 0xc
        movq mm1, qword ptr [esp + 0x8c]
        movq mm2, qword ptr [esp + 0x94]
        movq mm3, mm2
        punpckhdq mm3, mm3
        movq mm0, mm3
        pfcmpge mm3, qword ptr [unk_10bec388]
        movd ecx, mm3
        test ecx, ecx
        jne L039e
        call sub_10b97bc0
        movd dword ptr [esp], mm0
        mov dword ptr [esp + 4], esi
        mov dword ptr [esp + 8], ebx
        call sub_10b982c0
        movq mm3, mm0
        mov edx, dword ptr [esp + 0x10]
        mov esi, dword ptr [esp + 4]
        pand mm3, qword ptr [unk_10bec340]
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 4]
        pfcmpge mm3, qword ptr [unk_10bec348]
        movd ecx, mm3
        movq mm1, qword ptr [esp + 0x8c]
        movq mm2, qword ptr [esp + 0x94]
        test ecx, ecx
        je L039e
        movd mm3, dword ptr [esp]
        pfrcp mm4, mm0
        punpckldq mm3, mm3
        pfrcpit1 mm0, mm4
        pfrcpit2 mm0, mm4
        pfmul mm3, mm0
        pfmul mm1, mm3
        pfmul mm2, mm3
    L039e:
        pand mm2, qword ptr [unk_10bec350]
        movq qword ptr [esp + 0x5c], mm1
        movq qword ptr [esp + 0x64], mm2
        add esp, 0xc
        sub esp, 0xc
        movq mm1, qword ptr [esp + 0x9c]
        movq mm2, qword ptr [esp + 0xa4]
        movq mm3, mm2
        punpckhdq mm3, mm3
        movq mm0, mm3
        pfcmpge mm3, qword ptr [unk_10bec388]
        movd ecx, mm3
        test ecx, ecx
        jne L044b
        call sub_10b97bc0
        movd dword ptr [esp], mm0
        mov dword ptr [esp + 4], esi
        mov dword ptr [esp + 8], ebx
        call sub_10b982c0
        movq mm3, mm0
        mov edx, dword ptr [esp + 0x10]
        mov esi, dword ptr [esp + 4]
        pand mm3, qword ptr [unk_10bec340]
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 4]
        pfcmpge mm3, qword ptr [unk_10bec348]
        movd ecx, mm3
        movq mm1, qword ptr [esp + 0x9c]
        movq mm2, qword ptr [esp + 0xa4]
        test ecx, ecx
        je L044b
        movd mm3, dword ptr [esp]
        pfrcp mm4, mm0
        punpckldq mm3, mm3
        pfrcpit1 mm0, mm4
        pfrcpit2 mm0, mm4
        pfmul mm3, mm0
        pfmul mm1, mm3
        pfmul mm2, mm3
    L044b:
        pand mm2, qword ptr [unk_10bec350]
        movq qword ptr [esp + 0x6c], mm1
        movq qword ptr [esp + 0x74], mm2
        add esp, 0xc
        movq mm0, qword ptr [esp + 0x50]
        movq mm1, qword ptr [esp + 0x58]
        pfadd mm0, qword ptr [esp + 0x60]
        pfadd mm1, qword ptr [esp + 0x68]
        pfmul mm0, qword ptr [unk_10beca60]
        pfmul mm1, qword ptr [unk_10beca60]
        movq qword ptr [esp + 0x80], mm0
        movq qword ptr [esp + 0x88], mm1
        movq mm7, qword ptr [unk_10bec348]
        sub esp, 0xc
        movq mm0, qword ptr [esp + 0x8c]
        movd mm1, dword ptr [esp + 0x94]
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
        pfcmpge mm0, qword ptr [unk_10bec348]
        punpckhdq mm0, mm0
        movd ecx, mm0
        movq mm2, qword ptr [esp + 0x8c]
        movq mm0, mm1
        punpckhdq mm1, mm1
        test ecx, 1
        pfmul mm1, qword ptr [esp]
        movd mm3, dword ptr [esp + 0x94]
        je L052d
        punpckldq mm1, mm1
        pfmul mm3, mm1
        pfmul mm2, mm1
    L052d:
        punpckldq mm3, mm0
        movq qword ptr [esp + 0x7c], mm2
        movq qword ptr [esp + 0x84], mm3
        mov esi, dword ptr [esp + 4]
        mov ebx, dword ptr [esp + 8]
        add esp, 0xc
        mov eax, dword ptr [ebp + 8]
        movq mm2, qword ptr [esp + 0x70]
        movq mm3, qword ptr [esp + 0x78]
        movq mm4, mm2
        movq mm5, mm3
        movq mm0, qword ptr [esp + 0x10]
        punpckhdq mm4, mm2
        punpckhdq mm5, mm3
        movq mm1, qword ptr [esp + 0x18]
        punpckldq mm4, mm2
        punpckldq mm5, mm3
        movq mm6, mm4
        movq mm7, mm5
        pfmul mm2, mm1
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        pxor mm2, qword ptr [unk_10bec318]
        pfmul mm5, mm0
        pfmul mm4, mm1
        pfadd mm2, mm3
        movq mm3, qword ptr [esp + 0x70]
        pfsub mm4, mm5
        movq mm5, qword ptr [esp + 0x78]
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
        movq mm0, qword ptr [esp + 0x20]
        movq mm1, mm0
        movq mm2, qword ptr [esp + 0x28]
        movq mm3, mm2
        pfmul mm0, mm0
        pfmul mm2, mm2
        pfadd mm0, mm2
        pfacc mm0, mm0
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
        movq qword ptr [esp + 0x40], mm1
        movq qword ptr [esp + 0x48], mm3
        movq mm2, qword ptr [esp + 0x10]
        movq mm3, qword ptr [esp + 0x18]
        movq mm4, mm2
        movq mm5, mm3
        movq mm0, qword ptr [esp + 0x40]
        punpckhdq mm4, mm2
        punpckhdq mm5, mm3
        movq mm1, qword ptr [esp + 0x48]
        punpckldq mm4, mm2
        punpckldq mm5, mm3
        movq mm6, mm4
        movq mm7, mm5
        pfmul mm2, mm1
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        pxor mm2, qword ptr [unk_10bec318]
        pfmul mm5, mm0
        pfmul mm4, mm1
        pfadd mm2, mm3
        movq mm3, qword ptr [esp + 0x10]
        pfsub mm4, mm5
        movq mm5, qword ptr [esp + 0x18]
        pfmul mm7, mm1
        pxor mm6, qword ptr [unk_10bec318]
        pfacc mm4, mm2
        pfmul mm6, mm0
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        movq qword ptr [esp + 0x80], mm4
        pfmul mm5, mm1
        pfadd mm6, mm7
        pfsub mm5, mm3
        pfacc mm6, mm5
        movq qword ptr [esp + 0x88], mm6
        movq mm2, qword ptr [esp + 0x30]
        movq mm3, qword ptr [esp + 0x38]
        movq mm4, mm2
        movq mm5, mm3
        movq mm0, qword ptr [esp + 0x40]
        punpckhdq mm4, mm2
        punpckhdq mm5, mm3
        movq mm1, qword ptr [esp + 0x48]
        punpckldq mm4, mm2
        punpckldq mm5, mm3
        movq mm6, mm4
        movq mm7, mm5
        pfmul mm2, mm1
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        pxor mm2, qword ptr [unk_10bec318]
        pfmul mm5, mm0
        pfmul mm4, mm1
        pfadd mm2, mm3
        movq mm3, qword ptr [esp + 0x30]
        pfsub mm4, mm5
        movq mm5, qword ptr [esp + 0x38]
        pfmul mm7, mm1
        pxor mm6, qword ptr [unk_10bec318]
        pfacc mm4, mm2
        pfmul mm6, mm0
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        movq qword ptr [esp + 0x90], mm4
        pfmul mm5, mm1
        pfadd mm6, mm7
        pfsub mm5, mm3
        pfacc mm6, mm5
        movq qword ptr [esp + 0x98], mm6
        sub esp, 0xc
        movq mm1, qword ptr [esp + 0x8c]
        movq mm2, qword ptr [esp + 0x94]
        movq mm3, mm2
        punpckhdq mm3, mm3
        movq mm0, mm3
        pfcmpge mm3, qword ptr [unk_10bec388]
        movd ecx, mm3
        test ecx, ecx
        jne L0806
        call sub_10b97bc0
        movd dword ptr [esp], mm0
        mov dword ptr [esp + 4], esi
        mov dword ptr [esp + 8], ebx
        call sub_10b982c0
        movq mm3, mm0
        mov edx, dword ptr [esp + 0x10]
        mov esi, dword ptr [esp + 4]
        pand mm3, qword ptr [unk_10bec340]
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 4]
        pfcmpge mm3, qword ptr [unk_10bec348]
        movd ecx, mm3
        movq mm1, qword ptr [esp + 0x8c]
        movq mm2, qword ptr [esp + 0x94]
        test ecx, ecx
        je L0806
        movd mm3, dword ptr [esp]
        pfrcp mm4, mm0
        punpckldq mm3, mm3
        pfrcpit1 mm0, mm4
        pfrcpit2 mm0, mm4
        pfmul mm3, mm0
        pfmul mm1, mm3
        pfmul mm2, mm3
    L0806:
        pand mm2, qword ptr [unk_10bec350]
        movq qword ptr [esp + 0x5c], mm1
        movq qword ptr [esp + 0x64], mm2
        add esp, 0xc
        sub esp, 0xc
        movq mm1, qword ptr [esp + 0x9c]
        movq mm2, qword ptr [esp + 0xa4]
        movq mm3, mm2
        punpckhdq mm3, mm3
        movq mm0, mm3
        pfcmpge mm3, qword ptr [unk_10bec388]
        movd ecx, mm3
        test ecx, ecx
        jne L08b3
        call sub_10b97bc0
        movd dword ptr [esp], mm0
        mov dword ptr [esp + 4], esi
        mov dword ptr [esp + 8], ebx
        call sub_10b982c0
        movq mm3, mm0
        mov edx, dword ptr [esp + 0x10]
        mov esi, dword ptr [esp + 4]
        pand mm3, qword ptr [unk_10bec340]
        mov eax, dword ptr [esp + 0x10]
        mov ebx, dword ptr [esp + 4]
        pfcmpge mm3, qword ptr [unk_10bec348]
        movd ecx, mm3
        movq mm1, qword ptr [esp + 0x9c]
        movq mm2, qword ptr [esp + 0xa4]
        test ecx, ecx
        je L08b3
        movd mm3, dword ptr [esp]
        pfrcp mm4, mm0
        punpckldq mm3, mm3
        pfrcpit1 mm0, mm4
        pfrcpit2 mm0, mm4
        pfmul mm3, mm0
        pfmul mm1, mm3
        pfmul mm2, mm3
    L08b3:
        pand mm2, qword ptr [unk_10bec350]
        movq qword ptr [esp + 0x6c], mm1
        movq qword ptr [esp + 0x74], mm2
        add esp, 0xc
        movq mm0, qword ptr [esp + 0x50]
        movq mm1, qword ptr [esp + 0x58]
        pfadd mm0, qword ptr [esp + 0x60]
        pfadd mm1, qword ptr [esp + 0x68]
        pfmul mm0, qword ptr [unk_10beca60]
        pfmul mm1, qword ptr [unk_10beca60]
        movq qword ptr [esp + 0x80], mm0
        movq qword ptr [esp + 0x88], mm1
        sub esp, 0xc
        movq mm0, qword ptr [esp + 0x8c]
        movd mm1, dword ptr [esp + 0x94]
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
        pfcmpge mm0, qword ptr [unk_10bec348]
        punpckhdq mm0, mm0
        movd ecx, mm0
        movq mm2, qword ptr [esp + 0x8c]
        movq mm0, mm1
        punpckhdq mm1, mm1
        test ecx, 1
        pfmul mm1, qword ptr [esp]
        movd mm3, dword ptr [esp + 0x94]
        je L098e
        punpckldq mm1, mm1
        pfmul mm3, mm1
        pfmul mm2, mm1
    L098e:
        punpckldq mm3, mm0
        movq qword ptr [esp + 0x7c], mm2
        movq qword ptr [esp + 0x84], mm3
        mov esi, dword ptr [esp + 4]
        mov ebx, dword ptr [esp + 8]
        add esp, 0xc
        mov eax, dword ptr [ebp + 0xc]
        movq mm2, qword ptr [esp + 0x70]
        movq mm3, qword ptr [esp + 0x78]
        movq mm4, mm2
        movq mm5, mm3
        movq mm0, qword ptr [esp + 0x20]
        punpckhdq mm4, mm2
        punpckhdq mm5, mm3
        movq mm1, qword ptr [esp + 0x28]
        punpckldq mm4, mm2
        punpckldq mm5, mm3
        movq mm6, mm4
        movq mm7, mm5
        pfmul mm2, mm1
        pxor mm5, qword ptr [unk_10bec318]
        pfmul mm3, mm0
        pxor mm2, qword ptr [unk_10bec318]
        pfmul mm5, mm0
        pfmul mm4, mm1
        pfadd mm2, mm3
        movq mm3, qword ptr [esp + 0x70]
        pfsub mm4, mm5
        movq mm5, qword ptr [esp + 0x78]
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
        mov eax, dword ptr [ebp + 0x10]
        movq mm0, qword ptr [esp + 0x20]
        movq mm1, qword ptr [esp + 0x28]
        movq qword ptr [eax], mm0
        movq qword ptr [eax + 8], mm1
        mov esp, ebp
        pop ebp
        femms
        ret 0x1c
    }
}
