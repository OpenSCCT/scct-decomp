// versus_static_mesh_calculate_lighting_link.cpp -- bodies the static mesh lighting is linked with
//
// The link fits the registers of a caller to the bodies it calls. Each body below gives retail's
// bytes at the offset named above it. None of them is part of the unit.
#include "versus_static_mesh_calculate_lighting.h"

extern const FVector *GMath_Zero;

// FMatrix::TransformFPlane (0x4fe60, written in assembly)
__declspec(noinline) FPlane FMatrix::TransformFPlane(const FPlane &P) const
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

// FColor::operator+= (0x121880, written in assembly) -- adds the channels with saturation
__declspec(noinline) void FColor::operator+=(FColor C)
{
    __asm {
        mov edi, this
        mov ebx, C
        mov eax, dword ptr [edi]
        xor ecx, ecx
        add al, bl
        adc ecx, 0xffffffff
        not ecx
        or al, cl
        mov byte ptr [edi], al
        inc edi
        shr eax, 8
        shr ebx, 8
        xor ecx, ecx
        add al, bl
        adc ecx, 0xffffffff
        not ecx
        or al, cl
        mov byte ptr [edi], al
        inc edi
        shr eax, 8
        shr ebx, 8
        xor ecx, ecx
        add al, bl
        adc ecx, 0xffffffff
        not ecx
        or al, cl
        mov byte ptr [edi], al
        inc edi
        shr eax, 8
        shr ebx, 8
        xor ecx, ecx
        add al, bl
        adc ecx, 0xffffffff
        not ecx
        or al, cl
        mov byte ptr [edi], al
    }
}

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }

inline INT Clamp(INT Value, INT Min, INT Max)
{
    return Value < Min ? Min : Value < Max ? Value : Max;
}

// FVector::SafeNormal (0x50d30)
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return *GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FColor::FColor (0xf8870)
__declspec(noinline) FColor::FColor(const FPlane &P)
    : B((BYTE)Clamp(appFloor(P.Z * 256.f), 0, 255)),
      G((BYTE)Clamp(appFloor(P.Y * 256.f), 0, 255)),
      R((BYTE)Clamp(appFloor(P.X * 256.f), 0, 255)),
      A((BYTE)Clamp(appFloor(P.W * 256.f), 0, 255))
{
}
