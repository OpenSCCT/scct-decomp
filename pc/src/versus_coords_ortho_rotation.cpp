// versus_coords_ortho_rotation.cpp -- FCoords::OrthoRotation, one store away from the executable
// Core math (UnMath.cpp): FCoords::Inverse, FCoords::OrthoRotation,
// FCoords::Matrix and an axis-angle rotation of FCoords. These were compiled
// with /GL and linked with /LTCG, so the retail calls use register conventions.

typedef int INT;
typedef float FLOAT;

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, atan2, cos, fabs)

#define PI (3.1415926535897932f)

inline FLOAT appSqrt(FLOAT F) { return (FLOAT)sqrt(F); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT appCos(FLOAT F) { return (FLOAT)cos(F); }
inline FLOAT Abs(FLOAT F) { return (FLOAT)fabs(F); }
inline FLOAT Square(FLOAT F) { return F * F; }

struct FCoords;

struct FVector
{
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}

    FVector operator^(const FVector &V) const { return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X); }
    FLOAT SizeSquared2D() const { return X * X + Y * Y; }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector TransformVectorBy(const FCoords &Coords) const;
};

inline FVector operator*(FLOAT Scale, const FVector &V) { return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale); }

inline FLOAT FTriple(const FVector &X, const FVector &Y, const FVector &Z)
{
    return (X.X * (Y.Y * Z.Z - Y.Z * Z.Y)) + (X.Y * (Y.Z * Z.X - Y.X * Z.Z)) + (X.Z * (Y.X * Z.Y - Y.Y * Z.X));
}

struct FRotator
{
    INT Pitch, Yaw, Roll;
    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

struct FPlane : public FVector
{
    FLOAT W;
    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix
{
    FLOAT M[4][4];
    FMatrix() {}
    FMatrix(FPlane InX, FPlane InY, FPlane InZ, FPlane InW)
    {
        M[0][0] = InX.X; M[0][1] = InX.Y; M[0][2] = InX.Z; M[0][3] = InX.W;
        M[1][0] = InY.X; M[1][1] = InY.Y; M[1][2] = InY.Z; M[1][3] = InY.W;
        M[2][0] = InZ.X; M[2][1] = InZ.Y; M[2][2] = InZ.Z; M[2][3] = InZ.W;
        M[3][0] = InW.X; M[3][1] = InW.Y; M[3][2] = InW.Z; M[3][3] = InW.W;
    }
};

struct FCoords
{
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;
    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords &operator*=(const FCoords &TransformCoords);
    FCoords operator/(const FRotator &Rot) const;
    FCoords Inverse() const;
    FRotator OrthoRotation() const;
    FMatrix Matrix() const;
    FCoords &RotateAxis_50920(FLOAT Angle, const FVector &Axis);
};

// Global math table (GMath at 0x10ccac00); UnitCoords is its first member.
struct FGlobalMath
{
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

// Constant zero vector reached through a reference (0x10ccacc0).
extern const FVector &GMath_Zero;

// RVA 0x40ab0 (item 0154).
void TransformVector_40ab0(const FCoords &Coords, const FVector &V, FVector &Result);

// RVA 0x40b60 (item 0154); retail inlines it under LTCG.
FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Result;
    TransformVector_40ab0(Coords, *this, Result);
    return Result;
}

// RVA 0x50770 (LTCG: this in ESI, result pointer in EDI)
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
 FRotator R((INT)(appAtan2(XAxis.Z, appSqrt((Square(XAxis.X)) + Square(XAxis.Y))) * (32768.f / PI)), (INT)(appAtan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
 INT Pitch = R.Pitch, Yaw = R.Yaw;
 FCoords S = GMath.UnitCoords / R;
 FRotator Out(Pitch, Yaw, (INT)(appAtan2(ZAxis | S.YAxis, YAxis | S.YAxis) * (32768.f / PI)));
 return Out;
}

void Escape(void *);
void Driver_50770(FRotator *Out, const FCoords *C) { Escape(&GMath); *Out = C->OrthoRotation(); }
