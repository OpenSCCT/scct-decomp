// core_math.h -- vectors, rotators, coordinate frames, matrices and the other math values
//
// The one definition of each for the Versus executable. Sizes and member names of the types that
// scripts know come from Core.Object in the script packages: Vector 0xc, Plane 0x10, Coords 0x30,
// Rotator 0xc, Quat 0x10, Matrix 0x40, Box 0x18, Scale 0x14, Range 0x8, RangeVector 0x18, Color 0x4.
// Method names are ours unless a comment says otherwise. Operators whose body stands below the
// classes are also kept as functions of their own in retail, which calls them in some places.
#ifndef VERSUS_MATH_CORE_MATH_H
#define VERSUS_MATH_CORE_MATH_H

#define UNREAL_MATH_H                   // this header takes the place of unreal_math.h

#include "../build.h"
#include "../../unreal_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

FLOAT appSqrt(FLOAT Value);
#ifndef VERSUS_SQRT_CALLED
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
#endif

struct FCoords;
struct FRotator;
struct FMatrix;
struct FQuat;
struct FScale;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}

    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator+(const FVector &V) const;
    FVector operator-(const FVector &V) const;
    FVector operator-() const;
    FVector operator*(FLOAT Scale) const;
    FVector operator*(const FVector &V) const { return FVector(X * V.X, Y * V.Y, Z * V.Z); }
    FVector operator/(FLOAT Scale) const;
    FVector operator+=(const FVector &V);
    FVector operator-=(const FVector &V);
    FVector operator*=(FLOAT Scale);
    FVector operator*=(const FVector &V)
    {
        X *= V.X;
        Y *= V.Y;
        Z *= V.Z;
        return *this;
    }
    FVector operator/=(FLOAT Scale);
    UBOOL operator==(const FVector &V) const;
    UBOOL operator!=(const FVector &V) const;
    FLOAT &operator[](INT Index) { return (&X)[Index]; }
    const FLOAT &operator[](INT Index) const { return (&X)[Index]; }
    FLOAT Component(INT Index) const { return (&X)[Index]; }

    FLOAT Size() const;                             // 0x40750
    FLOAT SizeSquared() const;                      // 0x40780
    FLOAT Size2D() const { return (appSqrt(X * X + Y * Y)); }
    FLOAT SizeSquared2D() const { return X * X + Y * Y; }
    UBOOL IsZero() const;                           // 0x407a0
    UBOOL IsNearlyZero() const;                     // 0x11dcd0
    FLOAT GetMax() const;
    FLOAT GetMin() const;
    FLOAT GetAbsMax() const;                        // 0x86230

    UBOOL Normalize();                              // 0x4f7a0
    FVector &Normalize(FLOAT Length);               // 0x9e000
    FVector SafeNormal() const;                     // 0x50d30
    FVector SafeNormalInPlace();                    // 0x140e00
    FVector UnsafeNormal() const;                   // 0x407e0
    FVector BoundToCube(FLOAT Radius) const;        // 0x9e130
    FVector MirrorByVector(const FVector &MirrorNormal) const
    {
        return *this - MirrorNormal * ((*this | MirrorNormal) * 2.f);
    }
    void FindBestAxisVectors(FVector &Axis1, FVector &Axis2) const;     // 0x50110
    void FindPerpendicularAxes(FVector &Axis1, FVector &Axis2) const;   // 0x53380
    const FVector &OrthogonalAxis() const;          // 0x885b0: the unit axis after the nearest one
    FLOAT SegmentDist(const FVector &Start, const FVector &End, FLOAT &T) const;

    FRotator Rotation();                            // 0x500c0
    FVector RotateAngleAxis(const INT Angle, const FVector &Axis) const;    // 0x40ba0
    FVector TransformPointBy(const FCoords &Coords) const;      // 0x40b20
    FVector TransformVectorBy(const FCoords &Coords) const;     // 0x40b60
};

FVector operator*(FLOAT Scale, const FVector &V);
FVector operator^(const FVector &A, const FVector &B);      // cross product

#ifndef VERSUS_VECTOR_CROSS_CALLED
inline FVector operator^(const FVector &A, const FVector &B)
{
    return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}
#endif
#ifndef VERSUS_VECTOR_PLUS_CALLED
inline FVector FVector::operator+(const FVector &V) const
{
    return FVector(X + V.X, Y + V.Y, Z + V.Z);
}
#endif
#ifndef VERSUS_VECTOR_SUBTRACT_CALLED
inline FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}
#endif
#ifndef VERSUS_VECTOR_NEGATE_CALLED
inline FVector FVector::operator-() const { return FVector(-X, -Y, -Z); }
#endif
#ifndef VERSUS_VECTOR_TIMES_CALLED
inline FVector FVector::operator*(FLOAT Scale) const
{
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
#endif
#ifndef VERSUS_SCALE_VECTOR_CALLED
inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}
#endif
#ifndef VERSUS_VECTOR_DIVIDE_CALLED
inline FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}
#endif
#ifndef VERSUS_VECTOR_ADD_TO_CALLED
inline FVector FVector::operator+=(const FVector &V)
{
    X += V.X;
    Y += V.Y;
    Z += V.Z;
    return *this;
}
#endif
#ifndef VERSUS_VECTOR_SUBTRACT_FROM_CALLED
inline FVector FVector::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}
#endif
#ifndef VERSUS_VECTOR_SCALE_BY_CALLED
inline FVector FVector::operator*=(FLOAT Scale)
{
    X *= Scale;
    Y *= Scale;
    Z *= Scale;
    return *this;
}
#endif
#ifndef VERSUS_VECTOR_DIVIDE_BY_CALLED
inline FVector FVector::operator/=(FLOAT Scale)
{
    FLOAT RScale = 1.f / Scale;
    X *= RScale;
    Y *= RScale;
    Z *= RScale;
    return *this;
}
#endif
#ifndef VERSUS_VECTOR_EQUAL_CALLED
inline UBOOL FVector::operator==(const FVector &V) const
{
    return X == V.X && Y == V.Y && Z == V.Z;
}
#endif
#ifndef VERSUS_VECTOR_NOT_EQUAL_CALLED
inline UBOOL FVector::operator!=(const FVector &V) const
{
    return X != V.X || Y != V.Y || Z != V.Z;
}
#endif
#ifndef VERSUS_VECTOR_SIZE_CALLED
// The brackets round the result are the original's: callers that keep the length across another
// store (0x1b90f0, 0x194e00, 0x1a5a10) show the extra copy of the value that they make.
inline FLOAT FVector::Size() const { return (appSqrt(X * X + Y * Y + Z * Z)); }
#endif
#ifndef VERSUS_VECTOR_SIZE_SQUARED_CALLED
inline FLOAT FVector::SizeSquared() const { return X * X + Y * Y + Z * Z; }
#endif
#ifndef VERSUS_VECTOR_IS_ZERO_CALLED
inline UBOOL FVector::IsZero() const { return X == 0.f && Y == 0.f && Z == 0.f; }
#endif

// A plane: the unit normal and W, the distance from the origin along it.
struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW);
    FPlane(const FVector &InNormal, FLOAT InW) : FVector(InNormal), W(InW) {}
    FPlane(const FVector &InNormal) : FVector(InNormal), W(0.f) {}
    FPlane(const FVector &InBase, const FVector &InNormal);
    FPlane(const FVector &A, const FVector &B, const FVector &C);

    void Set(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW)
    {
        X = InX;
        Y = InY;
        Z = InZ;
        W = InW;
    }
    // Adds the first three parts. The fourth stays as it is (0x66010).
    FPlane operator+(FPlane P) const
    {
        return FPlane(X + P.X, Y + P.Y, Z + P.Z, W);
    }
    FPlane operator-(const FPlane &P) const
    {
        return FPlane(X - P.X, Y - P.Y, Z - P.Z, W - P.W);
    }
    FPlane operator*(FLOAT Scale) const
    {
        return FPlane(X * Scale, Y * Scale, Z * Scale, W * Scale);
    }
    FPlane operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        W *= Scale;
        return *this;
    }
    UBOOL operator==(const FPlane &P) const
    {
        return X == P.X && Y == P.Y && Z == P.Z && W == P.W;
    }

    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
    FPlane Flip() const { return FPlane(-X, -Y, -Z, -W); }
    UBOOL StraddlesBox_51dc0(const FVector *Corners) const;
    FPlane TransformByUsingAdjointT(const FMatrix &M, const FMatrix &TA) const;     // 0x140f70
};

#ifndef VERSUS_PLANE_FLOATS_CALLED
inline FPlane::FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW)
    : FVector(InX, InY, InZ), W(InW)
{
}
#endif
#ifndef VERSUS_PLANE_POINT_NORMAL_CALLED
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal), W(InBase | InNormal)
{
}
#endif

// A sphere: the center and W, the radius.
struct FSphere : public FPlane {
    FSphere() {}
    FSphere(INT) : FPlane(0.f, 0.f, 0.f, 0.f) {}
    FSphere(const FPlane &P) : FPlane(P) {}
    FSphere(const FVector &Center, FLOAT Radius) : FPlane(Center, Radius) {}
    FSphere(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FPlane(InX, InY, InZ, InW) {}
    FSphere(const FVector *Points, INT Count);
    FSphere TransformBy(const FMatrix &M) const;    // 0x117db0
};

// A color as Direct3D packs it.
struct FColor {
    union {
        struct { BYTE B, G, R, A; };
        DWORD Value;                    // all four components at once
    };

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
    FColor(DWORD InValue) : Value(InValue) {}
    FColor(const FPlane &P);
    operator DWORD() const { return Value; }
    FColor operator+(FColor C) const;
    void operator+=(FColor C);
    FColor Brighten(FLOAT Scale) const;             // 0x99310
    FLOAT Brightness() const;                       // 0x1218e0
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}

    FRotator operator+(const FRotator &R) const
    {
        return FRotator(Pitch + R.Pitch, Yaw + R.Yaw, Roll + R.Roll);
    }
    FRotator operator-(const FRotator &R) const;    // 0x408e0
    FRotator operator*(FLOAT Scale) const
    {
        return FRotator((INT)(Pitch * Scale), (INT)(Yaw * Scale), (INT)(Roll * Scale));
    }
    FRotator operator/(FLOAT Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FRotator((INT)(Pitch * RScale), (INT)(Yaw * RScale), (INT)(Roll * RScale));
    }
    FRotator operator+=(const FRotator &R);         // 0x40910
    FRotator operator-=(const FRotator &R)
    {
        Pitch -= R.Pitch;
        Yaw -= R.Yaw;
        Roll -= R.Roll;
        return *this;
    }
    FRotator operator*=(FLOAT Scale)
    {
        Pitch = (INT)(Pitch * Scale);
        Yaw = (INT)(Yaw * Scale);
        Roll = (INT)(Roll * Scale);
        return *this;
    }
    FRotator operator/=(FLOAT Scale)
    {
        FLOAT RScale = 1.f / Scale;
        Pitch = (INT)(Pitch * RScale);
        Yaw = (INT)(Yaw * RScale);
        Roll = (INT)(Roll * RScale);
        return *this;
    }
    UBOOL operator==(const FRotator &R) const;
    UBOOL operator!=(const FRotator &R) const;
    UBOOL IsZero() const
    {
        return (Pitch & 65535) == 0 && (Yaw & 65535) == 0 && (Roll & 65535) == 0;
    }
    FRotator Clamp() const { return FRotator(Pitch & 65535, Yaw & 65535, Roll & 65535); }
    FVector Vector();                               // 0x41330
};

#ifndef VERSUS_ROTATOR_SUBTRACT_CALLED
inline FRotator FRotator::operator-(const FRotator &R) const
{
    return FRotator(Pitch - R.Pitch, Yaw - R.Yaw, Roll - R.Roll);
}
#endif
#ifndef VERSUS_ROTATOR_ADD_TO_CALLED
inline FRotator FRotator::operator+=(const FRotator &R)
{
    Pitch += R.Pitch;
    Yaw += R.Yaw;
    Roll += R.Roll;
    return *this;
}
#endif
#ifndef VERSUS_ROTATOR_EQUAL_CALLED
inline UBOOL FRotator::operator==(const FRotator &R) const
{
    return Pitch == R.Pitch && Yaw == R.Yaw && Roll == R.Roll;
}
#endif
#ifndef VERSUS_ROTATOR_NOT_EQUAL_CALLED
inline UBOOL FRotator::operator!=(const FRotator &R) const
{
    return Pitch != R.Pitch || Yaw != R.Yaw || Roll != R.Roll;
}
#endif

struct FQuat {
    FLOAT X, Y, Z, W;

    FQuat() {}
    FQuat(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
    FQuat(const FCoords &Coords);
    FQuat operator*(const FQuat &Q) const;
    UBOOL Normalize();                              // 0x4f940
    FVector RotateVector(FVector V) const;          // 0x413f0
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ);
    FCoords(const FVector &InOrigin);               // 0x1fecf0: axes along the world's
    FCoords(const FCoords &Other);
    FCoords(const FQuat &Quat);

    FCoords &operator*=(const FCoords &Coords);
    FCoords &operator*=(const FRotator &Rot);
    FCoords &operator*=(const FScale &Scale);
    FCoords &operator*=(const FVector &Point);
    FCoords &operator/=(const FRotator &Rot);
    FCoords &operator/=(const FVector &Point)
    {
        Origin += Point;
        return *this;
    }
    FCoords operator*(const FCoords &Coords) const;
    FCoords operator*(const FRotator &Rot) const;
    FCoords operator*(const FScale &Scale) const;
    FCoords operator*(const FVector &Point) const;
    FCoords operator/(const FRotator &Rot) const;
    FCoords operator/(const FVector &Point) const;
    FCoords operator+(const FVector &Point) const;

    FCoords Inverse() const;                        // 0x50220
    FCoords ApplyPivot(const FCoords &CoordsB) const;       // 0x503c0
    FCoords PivotInverse(const FCoords &CoordsB) const;     // 0x50480
    FCoords GetInverse() const;                     // 0x50580
    FCoords Transpose() const;                      // 0x92c40
    FCoords &RotateAboutAxis(const FVector &Axis, FLOAT Angle);     // 0x50920
    FLOAT Determinant() const;
    FRotator OrthoRotation() const;                 // 0x50770
    FMatrix Matrix() const;                         // 0x50830
};

#ifndef VERSUS_COORDS_AXES_CALLED
inline FCoords::FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY,
    const FVector &InZ)
    : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ)
{
}
#endif
#ifndef VERSUS_COORDS_SUBTRACT_POINT_CALLED
inline FCoords &FCoords::operator*=(const FVector &Point)
{
    Origin -= Point;
    return *this;
}
#endif
#ifndef VERSUS_COORDS_COPY_CALLED
inline FCoords::FCoords(const FCoords &Other)
    : Origin(Other.Origin), XAxis(Other.XAxis), YAxis(Other.YAxis), ZAxis(Other.ZAxis)
{
}
#endif

enum ESheerAxis {
    SHEER_None, SHEER_XY, SHEER_XZ, SHEER_YX, SHEER_YZ, SHEER_ZX, SHEER_ZY
};

struct FScale {
    FVector Scale;
    FLOAT SheerRate;
    BYTE SheerAxis;                     // an ESheerAxis

    FScale() {}
    FScale(const FVector &InScale, FLOAT InSheerRate, ESheerAxis InSheerAxis)
        : Scale(InScale), SheerRate(InSheerRate), SheerAxis(InSheerAxis) {}
};

struct FMatrix {
    FLOAT M[4][4];                      // the planes X, Y, Z and W of the script type, one a row

    static FMatrix Identity;

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);  // 0x4fbc0
    FMatrix(const FLOAT &M00, const FLOAT &M01, const FLOAT &M02, const FLOAT &M03,
            const FLOAT &M10, const FLOAT &M11, const FLOAT &M12, const FLOAT &M13,
            const FLOAT &M20, const FLOAT &M21, const FLOAT &M22, const FLOAT &M23,
            const FLOAT &M30, const FLOAT &M31, const FLOAT &M32, const FLOAT &M33)
    {
        M[0][0] = M00;
        M[0][1] = M01;
        M[0][2] = M02;
        M[0][3] = M03;
        M[1][0] = M10;
        M[1][1] = M11;
        M[1][2] = M12;
        M[1][3] = M13;
        M[2][0] = M20;
        M[2][1] = M21;
        M[2][2] = M22;
        M[2][3] = M23;
        M[3][0] = M30;
        M[3][1] = M31;
        M[3][2] = M32;
        M[3][3] = M33;
    }
    FMatrix(const FVector &Location, const FRotator &Rotation, const FVector &DrawScale3D,
            const FLOAT &DrawScale, const FVector &PrePivot);       // an actor's placement

    FMatrix operator*(const FMatrix &Other) const;
    void operator*=(const FMatrix &Other);
    UBOOL operator==(const FMatrix &Other) const;

    FPlane TransformFPlane(const FPlane &P) const throw();  // 0x4fe60, assembly: nothing in it throws
    FVector TransformFVector(const FVector &V) const;       // 0x4ff40: a point
    FPlane TransformNormal(const FVector &V) const;         // 0x9e330: a direction
    FMatrix Inverse() const;                        // 0x53af0
    FMatrix TransposeAdjoint() const;               // 0x140e80
    FLOAT Determinant() const;                      // 0x4ff90
    FCoords Coords();                               // 0x74740
};

#ifndef VERSUS_MATRIX_PLANES_CALLED
inline FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW)
{
    M[0][0] = InX.X;
    M[0][1] = InX.Y;
    M[0][2] = InX.Z;
    M[0][3] = InX.W;
    M[1][0] = InY.X;
    M[1][1] = InY.Y;
    M[1][2] = InY.Z;
    M[1][3] = InY.W;
    M[2][0] = InZ.X;
    M[2][1] = InZ.Y;
    M[2][2] = InZ.Z;
    M[2][3] = InZ.W;
    M[3][0] = InW.X;
    M[3][1] = InW.Y;
    M[3][2] = InW.Z;
    M[3][3] = InW.W;
}
#endif
#ifndef VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED
inline FVector FMatrix::TransformFVector(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
}
#endif
#ifndef VERSUS_MATRIX_TRANSFORM_NORMAL_CALLED
inline FPlane FMatrix::TransformNormal(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.f));
}
#endif

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};

struct FRotationMatrix : public FMatrix {
    FRotationMatrix(const FRotator &Rot);
};

struct FInverseRotationMatrix : public FMatrix {
    FInverseRotationMatrix(const FRotator &Rot);
};

// Math constants and tables, built at startup (0x50050).
struct FGlobalMath {
    FCoords UnitCoords;
    FScale UnitScale;
    FCoords ViewCoords;

    FGlobalMath();
    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);       // 0x40950
};

extern FGlobalMath GMath;

#ifndef VERSUS_ROTATOR_VECTOR_CALLED
inline FVector FRotator::Vector() { return (GMath.UnitCoords / *this).XAxis; }
#endif

// A constant vector: an object that holds the address of a vector and stands for it. The class and
// its name are invented; the evidence for a class is twofold. Each of these variables has an
// initializer function of its own (0x2d8640 to 0x2d8690), where this compiler fills in a plain
// reference or pointer to GMath's vectors at build time. And retail reads the variable again after
// a store through some pointer, which it does not do for a reference or a pointer variable.
struct FConstantVector {
    const FVector *Vector;

    FConstantVector(const FVector &V) : Vector(&V) {}
    operator const FVector &() const { return *Vector; }
    FLOAT operator|(const FVector &V) const { return *Vector | V; }
    FVector operator+(const FVector &V) const { return *Vector + V; }
    FVector operator-(const FVector &V) const { return *Vector - V; }
    FVector operator-() const { return -*Vector; }
    FVector operator*(FLOAT Scale) const { return *Vector * Scale; }
};

// The names are invented.
extern FConstantVector GMath_Zero;      // GMath.UnitCoords.Origin
extern FConstantVector GMath_UnitX;
extern FConstantVector GMath_UnitY;
extern FConstantVector GMath_UnitZ;
extern FConstantVector GMath_One;       // GMath.UnitScale.Scale

// An axis-aligned box. An empty one runs from UnitX to Zero, so that Min.X - Max.X is 1.
struct FBox {
    FVector Min;
    FVector Max;

    FBox() {}
    FBox(INT) : Min(GMath_UnitX), Max(GMath_Zero) {}
    FBox(const FVector &InMin, const FVector &InMax);
    FBox(const FVector *Points, INT Count);

    FBox &operator+=(const FVector &Other);
    FBox &operator+=(const FBox &Other);
    FBox operator+(const FBox &Other) const;
    UBOOL operator==(const FBox &Other) const { return Min == Other.Min && Max == Other.Max; }

    void Init();                                    // 0x81b40
    UBOOL IsValid() const { return Min.X - Max.X != 1.f; }
    UBOOL CheckValid() const;                       // 0x4f800
    UBOOL IsInside(const FVector &P) const
    {
        return P.X >= Min.X && P.X <= Max.X && P.Y >= Min.Y && P.Y <= Max.Y && P.Z >= Min.Z
            && P.Z <= Max.Z;
    }
    const FVector &GetExtrema(INT Index) const { return (&Min)[Index]; }
    FVector GetCenter() const;                      // 0x81b80
    FVector GetExtent() const;                      // 0x9e0f0
    void GetCenterAndExtents(FVector &Center, FVector &Extents) const;      // 0x92880
    FBox ExpandBy(FLOAT W) const;                   // 0x81a70
    FBox TransformBy(const FMatrix &M) const;       // 0x50da0
};

#ifndef VERSUS_BOX_INIT_CALLED
inline void FBox::Init()
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
}
#endif
#ifndef VERSUS_BOX_CENTER_CALLED
inline FVector FBox::GetCenter() const { return FVector((Min + Max) * 0.5f); }
#endif
#ifndef VERSUS_BOX_EXTENT_CALLED
inline FVector FBox::GetExtent() const { return (Max - Min) * 0.5f; }
#endif

struct FRange {
    FLOAT Min;
    FLOAT Max;

    FRange() {}
    FRange(FLOAT InMin, FLOAT InMax);
    void operator*=(FLOAT Scale)
    {
        Min *= Scale;
        Max *= Scale;
    }
    UBOOL IsZero() const { return Min == 0.f && Max == 0.f; }
    FLOAT GetCenter() const { return (Max + Min) * 0.5f; }
    FLOAT GetMax() const;
    FLOAT GetMin() const;                           // 0xb2a40
    FLOAT Size() const;                             // 0xb2a00
    FLOAT GetRand() const;                          // 0xaf020
};

struct FRangeVector {
    FRange X;
    FRange Y;
    FRange Z;

    void operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
    }
    FLOAT GetMax() const;
    FLOAT GetMaxSize() const;
    FVector GetRand() const;                        // 0xaf050
};

#endif // VERSUS_CORE_MATH_H
