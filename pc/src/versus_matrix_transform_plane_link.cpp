// versus_matrix_transform_plane_link.cpp -- FMatrix::TransformFPlane as link context
//
// Never a unit of its own: retail's 0x4fe60 is one block of assembly. Its callers take two things
// from this body: which registers it changes, and that it throws nothing.
#include "versus_core_math.h"

// FMatrix::TransformFPlane (0x4fe60)
FPlane FMatrix::TransformFPlane(const FPlane &P) const
{
    FPlane Result;
    __asm {
        mov esi, P
        mov edx, this
        lea edi, Result
        fld dword ptr [esi]
        fmul dword ptr [edx]
        fld dword ptr [esi]
        fmul dword ptr [edx + 4]
        fld dword ptr [esi]
        fmul dword ptr [edx + 8]
        fld dword ptr [esi]
        fmul dword ptr [edx + 12]
        fld dword ptr [esi + 4]
        fmul dword ptr [edx + 16]
        fld dword ptr [esi + 4]
        fmul dword ptr [edx + 20]
        fld dword ptr [esi + 4]
        fmul dword ptr [edx + 24]
        fld dword ptr [esi + 4]
        fmul dword ptr [edx + 28]
        fxch st(3)
        faddp st(7), st(0)
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fld dword ptr [esi + 8]
        fmul dword ptr [edx + 32]
        fld dword ptr [esi + 8]
        fmul dword ptr [edx + 36]
        fld dword ptr [esi + 8]
        fmul dword ptr [edx + 40]
        fld dword ptr [esi + 8]
        fmul dword ptr [edx + 44]
        fxch st(3)
        faddp st(7), st(0)
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fld dword ptr [esi + 12]
        fmul dword ptr [edx + 48]
        fld dword ptr [esi + 12]
        fmul dword ptr [edx + 52]
        fld dword ptr [esi + 12]
        fmul dword ptr [edx + 56]
        fld dword ptr [esi + 12]
        fmul dword ptr [edx + 60]
        fxch st(3)
        faddp st(7), st(0)
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch st(3)
        fstp dword ptr [edi]
        fxch st(1)
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
        fstp dword ptr [edi + 12]
    }
    return Result;
}
