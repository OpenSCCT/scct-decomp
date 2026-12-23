// Work item w4 0047: Versus RVA 0x12f260 (AActor vtable slot 65).
// Clamps Velocity (+0x8c) to the magnitude of the vector at +0x98 when +0x98
// is non-zero. Link-time code generated because it calls FVector::SafeNormal
// (0x50d30) with its LTCG register convention (result in ecx, this in edx).

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// Zero vector (retail 0x10ccacc0, read through a pointer).

class AActor
{
public:
    virtual void VirtualSlot65();

    BYTE unk_04[0x7c];
    FVector Location;   // 0x80
    FVector Velocity;   // 0x8c
    FVector unk_98;     // 0x98
};

// RVA 0x12f260 (AActor vtable slot 65)
void AActor::VirtualSlot65()
{
    if (!unk_98.IsZero())
    {
        if (Velocity.SizeSquared() > unk_98.SizeSquared())
        {
            Velocity = Velocity.SafeNormal();
            Velocity *= unk_98.Size();
        }
    }
}

// Callee, defined here so the link gives it its retail register convention.
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_12f260(AActor *A)
{
    void (AActor::*P)() = &AActor::VirtualSlot65;
    Escape(&P);
    A->AActor::VirtualSlot65();
}
