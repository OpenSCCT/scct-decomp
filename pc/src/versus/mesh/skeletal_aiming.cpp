// skeletal_aiming.cpp -- turns single bones by the aim angles of a skeletal mesh instance
// Each helper turns the coordinate system of one bone about an axis of its transposed frame and
// writes the three axes back. GetFrame calls ApplyBoneRotations once for each bone. The names are
// invented.

#include "../math/core_math.h"


extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, cos, fabs)

#define PI (3.1415926535897932f)

inline FLOAT appCos(FLOAT F) { return (FLOAT)cos(F); }
inline FLOAT Abs(FLOAT F) { return (FLOAT)fabs(F); }
inline FLOAT Square(FLOAT F) { return F * F; }
inline FLOAT Sgn(FLOAT A) { return A < 0.f ? -1.f : (A > 0.f ? 1.f : 0.f); }

void TransformVector_40ab0(const FCoords &Coords, const FVector &V, FVector &Result);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Result;
    TransformVector_40ab0(Coords, *this, Result);
    return Result;
}

FCoords FCoords::Transpose() const
{
    return FCoords
    (
        -Origin.TransformVectorBy(*this),
        FVector(XAxis.X, YAxis.X, ZAxis.X),
        FVector(XAxis.Y, YAxis.Y, ZAxis.Y),
        FVector(XAxis.Z, YAxis.Z, ZAxis.Z)
    );
}

// The callers match only with the axis before the angle.
FCoords &FCoords::RotateAboutAxis(const FVector &Axis, FLOAT Angle)
{
    FLOAT A = Angle - (INT)(Angle * (1.f / (2.f * PI))) * (2.f * PI);
    FLOAT C = appCos(Angle);
    FLOAT S = (Abs(A) < PI ? Sgn(A) : -Sgn(A)) * appSqrt(1.f - C * C);
    FLOAT OMC = 1.f - C;
    FCoords R;
    R.Origin = GMath_Zero;
    FLOAT XX = Square(Axis.X);
    R.XAxis.X = (1.f - XX) * C + XX;
    R.XAxis.Y = Axis.Y * Axis.X * OMC + S * Axis.Z;
    R.XAxis.Z = Axis.Z * Axis.X * OMC - S * Axis.Y;
    R.YAxis.X = Axis.Y * Axis.X * OMC - S * Axis.Z;
    FLOAT YY = Square(Axis.Y);
    R.YAxis.Y = (1.f - YY) * C + YY;
    R.YAxis.Z = Axis.Z * Axis.Y * OMC + S * Axis.X;
    R.ZAxis.X = Axis.Z * Axis.X * OMC + S * Axis.Y;
    R.ZAxis.Y = Axis.Z * Axis.Y * OMC - S * Axis.X;
    FLOAT ZZ = Square(Axis.Z);
    R.ZAxis.Z = (1.f - ZZ) * C + ZZ;
    *this *= R;
    return *this;
}

// The mesh instance keeps a bone coordinate array at 0xb4, two rotation
// axes (0x338, 0x344) and a block of angle parameters (0x2e0-0x304).
class UMesh;

class USkeletalMeshInstance
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual UMesh *GetMesh();  // vtable +0x80

    char unk_4[0xb4 - 4];
    FCoords *BonePose;        // 0xb4
    char unk_b8[0x2e0 - 0xb8];
    FLOAT Param2E0;         // 0x2e0
    FLOAT Param2E4;         // 0x2e4
    FLOAT Param2E8;         // 0x2e8
    FLOAT Param2EC;         // 0x2ec
    FLOAT Param2F0;         // 0x2f0
    FLOAT Param2F4;         // 0x2f4
    FLOAT Param2F8;         // 0x2f8
    FLOAT Param2FC;         // 0x2fc
    FLOAT Param300;         // 0x300
    FLOAT Param304;         // 0x304
    char unk_308[0x338 - 0x308];
    FVector Axis338;        // 0x338
    FVector Axis344;        // 0x344

    void SetAxes(INT Index, const FCoords &C)
    {
        BonePose[Index].XAxis = C.XAxis;
        BonePose[Index].YAxis = C.YAxis;
        BonePose[Index].ZAxis = C.ZAxis;
    }
    void RotateAboutFirstAxis(INT Index, FLOAT Angle);
    void RotateAboutUnitZ(INT Index, FLOAT Angle);
    void RotateAboutAxisAndZ(INT Index, FLOAT AngleA, FLOAT AngleZ);
    void RotateAboutSecondAxis(INT Index, FLOAT Angle);
    void ApplyBoneRotations(INT Index);
};

void USkeletalMeshInstance::RotateAboutFirstAxis(INT Index, FLOAT Angle)
{
    FCoords C = BonePose[Index].Transpose();
    C.RotateAboutAxis(Axis338, Angle);
    C = C.Transpose();
    SetAxes(Index, C);
}

void USkeletalMeshInstance::RotateAboutUnitZ(INT Index, FLOAT Angle)
{
    FCoords C = BonePose[Index].Transpose();
    C.RotateAboutAxis(GMath_UnitZ, Angle);
    C = C.Transpose();
    SetAxes(Index, C);
}

void USkeletalMeshInstance::RotateAboutAxisAndZ(INT Index, FLOAT AngleA, FLOAT AngleZ)
{
    FCoords C = BonePose[Index].Transpose();
    C.RotateAboutAxis(Axis338, AngleA);
    C.RotateAboutAxis(GMath_UnitZ, AngleZ);
    C = C.Transpose();
    SetAxes(Index, C);
}

void USkeletalMeshInstance::RotateAboutSecondAxis(INT Index, FLOAT Angle)
{
    FCoords C = BonePose[Index].Transpose();
    C.RotateAboutAxis(Axis344, Angle);
    C = C.Transpose();
    SetAxes(Index, C);
}

void USkeletalMeshInstance::ApplyBoneRotations(INT Index)
{
    GetMesh();
    switch (Index)
    {
    case 4:
        if (Param300 != 0.f || Param304 != 0.f)
            RotateAboutAxisAndZ(Index, Param304, Param300);
        // fall through
    case 5:
        if (Param2E8 != 0.f)
            RotateAboutFirstAxis(Index, Param2E8 * 0.5f);
        break;
    case 6:
        if (Param2E0 != 0.f || Param2E4 != 0.f)
            RotateAboutAxisAndZ(Index, Param2E4, Param2E0);
        else if (Param2EC != 0.f)
            RotateAboutSecondAxis(Index, Param2EC);
        else if (Param2F0 != 0.f || Param2F4 != 0.f)
            RotateAboutAxisAndZ(Index, Param2F4 * 0.5f, Param2F0 * 0.5f);
        else if (Param2F8 != 0.f || Param2FC != 0.f)
            RotateAboutAxisAndZ(Index, Param2FC * 0.5f, Param2F8 * 0.5f);
        break;
    case 21:
        if (Param2F0 != 0.f || Param2F4 != 0.f)
            RotateAboutAxisAndZ(Index, Param2F4, Param2F0);
        break;
    case 23:
        if (Param2F8 != 0.f || Param2FC != 0.f)
            RotateAboutAxisAndZ(Index, Param2FC, Param2F8 * 0.33333f);
        break;
    case 24:
        if (Param2F8 != 0.f)
            RotateAboutUnitZ(Index, Param2F8 * 0.66666f);
        break;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_be620(USkeletalMeshInstance *O, INT Index)
{
    O->ApplyBoneRotations(Index);
}
