// coords_operators.cpp -- FCoords::operator*=, FCoords::operator*
//
// Core math: FCoords::operator*= (by coords and by rotator) and FCoords::operator* (by rotator).

#include "core_math.h"

// Constant vectors reached through references.

void TransformPoint_40a30(const FCoords &Coords, const FVector &Point, FVector &Result);
void TransformVector_40ab0(const FCoords &Coords, const FVector &V, FVector &Result);

// FVector::TransformPointBy
FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Result;
    TransformPoint_40a30(Coords, *this, Result);
    return Result;
}

// FVector::TransformVectorBy
FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Result;
    TransformVector_40ab0(Coords, *this, Result);
    return Result;
}

// FCoords::operator*=
__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &TransformCoords)
{
    Origin = Origin.TransformPointBy(TransformCoords);
    XAxis = XAxis.TransformVectorBy(TransformCoords);
    YAxis = YAxis.TransformVectorBy(TransformCoords);
    ZAxis = ZAxis.TransformVectorBy(TransformCoords);
    return *this;
}

// FCoords::operator*=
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

// FCoords::operator*
__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_40f40(FCoords *Out, const FCoords *C, const FRotator *R)
{
    Escape(&GMath);
    *Out = *C * *R;
}
typedef FCoords &(FCoords::*MultiplyCoords)(const FCoords &);
void EscapeMember(MultiplyCoords);
void Driver_40ca0(FCoords *A, const FCoords *B)
{
    EscapeMember(&FCoords::operator*=);
    *A *= *B;
}
