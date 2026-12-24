// asm_transform.h -- a point and a direction taken into a coordinate system, in assembly
//
// Retail holds the two x87 blocks on their own at 0x2dca0 and 0x2df00 and expands them in callers,
// instruction for instruction, with the three pointers read from stack slots. math/core_math.h reads this file
// below FVector and FCoords.
#ifndef CAMPAIGN_MATH_ASM_TRANSFORM_H
#define CAMPAIGN_MATH_ASM_TRANSFORM_H

// ASMTransformPoint: OutVector = InVector - Origin, along the three axes of Coords.
inline void ASMTransformPoint(const FCoords &Coords, const FVector &InVector,
                                     FVector &OutVector)
{
    __asm {
        mov esi, InVector
        mov edx, Coords
        mov edi, OutVector
        fld dword ptr [esi]
        fld dword ptr [esi + 4]
        fld dword ptr [esi + 8]
        fxch st(2)
        fsub dword ptr [edx]
        fxch
        fsub dword ptr [edx + 4]
        fxch st(2)
        fsub dword ptr [edx + 8]
        fxch
        fld st(0)
        fmul dword ptr [edx + 12]
        fld st(1)
        fmul dword ptr [edx + 24]
        fxch st(2)
        fmul dword ptr [edx + 36]
        fxch st(4)
        fld st(0)
        fmul dword ptr [edx + 16]
        fld st(1)
        fmul dword ptr [edx + 28]
        fxch st(2)
        fmul dword ptr [edx + 40]
        fxch
        faddp st(3), st(0)
        faddp st(5), st(0)
        faddp st(2), st(0)
        fxch st(2)
        fld st(0)
        fmul dword ptr [edx + 20]
        fld st(1)
        fmul dword ptr [edx + 32]
        fxch st(2)
        fmul dword ptr [edx + 44]
        fxch
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch
        fstp dword ptr [edi]
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
    }
}

// ASMTransformVector: OutVector = InVector along the three axes of Coords.
inline void ASMTransformVector(const FCoords &Coords, const FVector &InVector,
                                      FVector &OutVector)
{
    __asm {
        mov esi, InVector
        mov edx, Coords
        mov edi, OutVector
        fld dword ptr [esi]
        fld dword ptr [esi + 4]
        fxch
        fld dword ptr [esi + 8]
        fxch
        fld st(0)
        fmul dword ptr [edx + 12]
        fld st(1)
        fmul dword ptr [edx + 24]
        fxch st(2)
        fmul dword ptr [edx + 36]
        fxch st(4)
        fld st(0)
        fmul dword ptr [edx + 16]
        fld st(1)
        fmul dword ptr [edx + 28]
        fxch st(2)
        fmul dword ptr [edx + 40]
        fxch
        faddp st(3), st(0)
        faddp st(5), st(0)
        faddp st(2), st(0)
        fxch st(2)
        fld st(0)
        fmul dword ptr [edx + 20]
        fld st(1)
        fmul dword ptr [edx + 32]
        fxch st(2)
        fmul dword ptr [edx + 44]
        fxch
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch
        fstp dword ptr [edi]
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
    }
}

#endif
