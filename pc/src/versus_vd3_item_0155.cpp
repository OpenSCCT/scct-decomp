// Work item 0155: Versus RVA 0x40ca0-0x40fed.
// Core math: FCoords::operator*= (by coords and by
// rotator) and FCoords::operator* (by rotator). These were compiled with /GL
// and linked with /LTCG, so the retail calls use register conventions.

#include "versus_core_math.h"

// FGlobalMath at 0x10ccac00; its sine/cosine helper is RVA 0x40950.

// Constant vectors reached through references (0x10ccacb8..0x10ccacc4).

// RVA 0x40a30 and 0x40ab0 (item 0154).
void TransformPoint_40a30(const FCoords &Coords, const FVector &Point, FVector &Result);
void TransformVector_40ab0(const FCoords &Coords, const FVector &V, FVector &Result);

// RVA 0x40b20 (item 0154); retail inlines it here under LTCG.
FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Result;
    TransformPoint_40a30(Coords, *this, Result);
    return Result;
}

// RVA 0x40b60 (item 0154); retail inlines it here under LTCG.
FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Result;
    TransformVector_40ab0(Coords, *this, Result);
    return Result;
}

// RVA 0x40ca0
__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &TransformCoords)
{
    Origin = Origin.TransformPointBy(TransformCoords);
    XAxis = XAxis.TransformVectorBy(TransformCoords);
    YAxis = YAxis.TransformVectorBy(TransformCoords);
    ZAxis = ZAxis.TransformVectorBy(TransformCoords);
    return *this;
}

// RVA 0x40d90
__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;

    // Apply yaw rotation.
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.f), FVector(-S, +C, 0.f), GMath_UnitZ);

    // Apply pitch rotation.
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.f, +S), GMath_UnitY, FVector(-S, 0.f, +C));

    // Apply roll rotation.
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, +C, -S), FVector(0.f, +S, +C));

    return *this;
}

// RVA 0x40f40
__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}

// Scaffolding for the link, not part of the unit.
// __declspec(noinline) above stands in for retail call sites the LTCG inliner declined.
void Escape(void *);
void Driver_40f40(FCoords *Out, const FCoords *C, const FRotator *R)
{
    Escape(&GMath);
    *Out = *C * *R;
}
typedef FCoords &(FCoords::*CoordsMul_40ca0)(const FCoords &);
void EscapeMember(CoordsMul_40ca0);
void Driver_40ca0(FCoords *A, const FCoords *B)
{
    EscapeMember(&FCoords::operator*=);
    *A *= *B;
}
