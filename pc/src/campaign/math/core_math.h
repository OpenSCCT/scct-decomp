// core_math.h -- vectors, rotators, coordinate frames, matrices and the other math values
//
// The one definition of each for the Campaign. Member names of the types that scripts know come from
// Core.Object in the script packages. A trailing address is the place of retail's own copy of the function;
// "unproved" marks what is taken over from the Versus executable and not yet seen in the Campaign's code.
#ifndef CAMPAIGN_MATH_CORE_MATH_H
#define CAMPAIGN_MATH_CORE_MATH_H

#define UNREAL_MATH_H                   // this header takes the place of unreal_math.h

#include "../../unreal_types.h"

#define PI (3.1415926535897932)
#define MAXWORD 0xffff
#define KINDA_SMALL_NUMBER 1.e-4f

// The C runtime's functions under the engine's names (0x3cab10 to 0x3cabc0).
DOUBLE appSqrt(DOUBLE Value);
DOUBLE appAtan2(DOUBLE Y, DOUBLE X);
DOUBLE appExp(DOUBLE Value);
DOUBLE appLoge(DOUBLE Value);
DOUBLE appSin(DOUBLE Value);
DOUBLE appCos(DOUBLE Value);
DOUBLE appAsin(DOUBLE Value);
DOUBLE appTan(DOUBLE Value);
DOUBLE appAtan(DOUBLE Value);

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Abs(const T A) { return A >= 0 ? A : -A; }
// Clamp: X limited to the range Min..Max
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}
template<class T> inline T Square(const T A) { return A * A; }
template<class T> inline void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

struct FCoords;
struct FRotator;
struct FMatrix;
struct FQuat;
struct FScale;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    // No copy constructor: retail copies a vector as three words, not as three floats.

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
    FVector &SetSize(FLOAT NewSize);                // 0x5a990, leaves a zero vector alone; the name is invented
    FVector &operator*=(const FVector &V)
    {
        X *= V.X;
        Y *= V.Y;
        Z *= V.Z;
        return *this;
    }
    FVector operator/=(FLOAT Scale);
    FVector &operator/=(const FVector &V)
    {
        X /= V.X;
        Y /= V.Y;
        Z /= V.Z;
        return *this;
    }
    UBOOL operator==(const FVector &V) const;
    UBOOL operator!=(const FVector &V) const;
    FLOAT &operator[](INT Index) { return (&X)[Index]; }
    const FLOAT &operator[](INT Index) const { return (&X)[Index]; }
    FLOAT Component(INT Index) const { return (&X)[Index]; }

    FLOAT Size() const;
    FLOAT SizeSquared() const;
    FLOAT Size2D() const { return (FLOAT)appSqrt(X * X + Y * Y); }
    FLOAT SizeSquared2D() const { return X * X + Y * Y; }
    UBOOL IsZero() const;
    UBOOL IsNearlyZero() const;             // 0x185bb0, in app_math.h
    FLOAT GetMax() const;
    FLOAT GetMin() const;
    FLOAT GetAbsMax() const;

    UBOOL Normalize();
    FVector &Normalize(FLOAT Length);
    FVector SafeNormal() const;                     // 0x3f96b0
    FVector SafeNormalInPlace();
    FVector UnsafeNormal() const;
    FVector BoundToCube(FLOAT Radius) const;
    FVector MirrorByVector(const FVector &MirrorNormal) const
    {
        return *this - MirrorNormal * ((*this | MirrorNormal) * 2.f);
    }
    void FindBestAxisVectors(FVector &Axis1, FVector &Axis2) const;
    void FindPerpendicularAxes(FVector &Axis1, FVector &Axis2) const;
    const FVector &OrthogonalAxis() const;          // the unit axis after the nearest one
    FLOAT SegmentDist(const FVector &Start, const FVector &End, FLOAT &T) const;

    FRotator Rotation();                            // 0x3f8840
    FRotator Rotation() const;                      // 0x3f88c0, the same body
    FVector RotateAngleAxis(const INT Angle, const FVector &Axis) const;
    FVector TransformPointBy(const FCoords &Coords) const;
    FVector TransformVectorBy(const FCoords &Coords) const;
};

// The distance of two points. The name is invented.
inline FLOAT FDist(const FVector &A, const FVector &B)      // 0x150d0
{
    return appSqrt(Square(B.X - A.X) + Square(B.Y - A.Y) + Square(B.Z - A.Z));
}
// Where the line through Start and End meets the plane through Origin. The name is invented.
inline FVector FLinePlaneIntersection(const FVector &Start, const FVector &End, const FVector &Origin,
                                      const FVector &Normal)    // 0x6f4c0
{
    return Start + (End - Start) * (((Origin - Start) | Normal) / ((End - Start) | Normal));
}

FVector operator*(FLOAT Scale, const FVector &V);
FVector operator^(const FVector &A, const FVector &B);      // cross product

__forceinline FVector operator^(const FVector &A, const FVector &B)
{
    return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}
inline FVector FVector::operator+(const FVector &V) const
{
    return FVector(X + V.X, Y + V.Y, Z + V.Z);
}
inline FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}
inline FVector FVector::operator-() const { return FVector(-X, -Y, -Z); }
inline FVector FVector::operator*(FLOAT Scale) const
{
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}
inline FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}
// Forced in line: retail holds no copy of its own, not even where the compiler calls smaller functions.
__forceinline FVector FVector::operator+=(const FVector &V)
{
    X += V.X;
    Y += V.Y;
    Z += V.Z;
    return *this;
}
inline FVector FVector::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}
inline FVector FVector::operator*=(FLOAT Scale)
{
    X *= Scale;
    Y *= Scale;
    Z *= Scale;
    return *this;
}
inline FVector FVector::operator/=(FLOAT Scale)
{
    FLOAT RScale = 1.f / Scale;
    X *= RScale;
    Y *= RScale;
    Z *= RScale;
    return *this;
}
inline UBOOL FVector::operator==(const FVector &V) const
{
    return X == V.X && Y == V.Y && Z == V.Z;
}
inline UBOOL FVector::operator!=(const FVector &V) const
{
    return X != V.X || Y != V.Y || Z != V.Z;
}
inline FLOAT FVector::Size() const { return (FLOAT)appSqrt(X * X + Y * Y + Z * Z); }
inline FLOAT FVector::SizeSquared() const { return X * X + Y * Y + Z * Z; }
inline UBOOL FVector::IsZero() const { return X == 0.f && Y == 0.f && Z == 0.f; }

// A plane: the unit normal and W, the distance from the origin along it.
struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FPlane &P) : FVector(P), W(P.W) {}             // proved by 0x2c040
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW);
    FPlane(const FVector &InNormal, FLOAT InW) : FVector(InNormal), W(InW) {}
    FPlane(const FVector &InNormal) : FVector(InNormal), W(0.f) {}
    FPlane(FVector InBase, const FVector &InNormal);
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
    FPlane TransformByUsingAdjointT(const FMatrix &M, const FMatrix &TA) const;
    // A plane seen from a coordinate system whose axes are unit vectors, and one seen from any other. The names are
    // invented after those of FVector.
    FPlane TransformPlaneBy(const FCoords &Coords) const;           // 0x182150
    FPlane TransformScaledPlaneBy(const FCoords &Coords) const;     // 0x199090
};

inline FPlane::FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW)
    : FVector(InX, InY, InZ), W(InW)
{
}
inline FPlane::FPlane(FVector InBase, const FVector &InNormal)
    : FVector(InNormal), W(InBase | InNormal)
{
}

// A sphere: the center and W, the radius.
struct FSphere : public FPlane {
    FSphere() {}
    FSphere(INT) : FPlane(0.f, 0.f, 0.f, 0.f) {}
    FSphere(const FPlane &P) : FPlane(P) {}
    FSphere(const FVector &Center, FLOAT Radius) : FPlane(Center, Radius) {}
    FSphere(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FPlane(InX, InY, InZ, InW) {}
    FSphere(const FVector *Points, INT Count);
    FSphere &operator+=(const FSphere &Other);                  // 0xc8b40
    FSphere TransformBy(const FMatrix &M) const;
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
    FPlane Plane() const;       // 0x750a0: each part divided by 255
    operator DWORD() const { return Value; }
    FColor operator+(FColor C) const;
    void operator+=(FColor C);
    FColor Brighten(FLOAT Scale) const;
    FLOAT Brightness() const;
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
    FRotator operator-(const FRotator &R) const;
    FRotator operator*(FLOAT Scale) const
    {
        return FRotator((INT)(Pitch * Scale), (INT)(Yaw * Scale), (INT)(Roll * Scale));
    }
    FRotator operator/(FLOAT Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FRotator((INT)(Pitch * RScale), (INT)(Yaw * RScale), (INT)(Roll * RScale));
    }
    FRotator operator+=(const FRotator &R);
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
    FRotator Normalized() const;                    // 0x32510: each angle in -32768..32767; the name is invented
    FVector Vector();
};

inline FRotator FRotator::operator-(const FRotator &R) const
{
    return FRotator(Pitch - R.Pitch, Yaw - R.Yaw, Roll - R.Roll);
}
inline FRotator FRotator::operator+=(const FRotator &R)
{
    Pitch += R.Pitch;
    Yaw += R.Yaw;
    Roll += R.Roll;
    return *this;
}
inline UBOOL FRotator::operator==(const FRotator &R) const
{
    return Pitch == R.Pitch && Yaw == R.Yaw && Roll == R.Roll;
}
inline UBOOL FRotator::operator!=(const FRotator &R) const
{
    return Pitch != R.Pitch || Yaw != R.Yaw || Roll != R.Roll;
}

inline FRotator operator*(FLOAT Scale, const FRotator &R)
{
    return FRotator((INT)(R.Pitch * Scale), (INT)(R.Yaw * Scale), (INT)(R.Roll * Scale));
}

struct FQuat {
    FLOAT X, Y, Z, W;

    FQuat() {}
    FQuat(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
    FQuat(const FCoords &Coords);
    FQuat operator*(const FQuat &Q) const;
    UBOOL Normalize();
    FVector RotateVector(FVector V) const;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ);
    FCoords(const FVector &InOrigin); // axes along the world's
    FCoords(FQuat Quat);                                    // 0xc9a20

    FCoords &operator*=(const FCoords &Coords);
    FCoords &operator*=(const FRotator &Rot);
    FCoords &operator*=(const FScale &Scale);               // 0x940a0
    FCoords &operator*=(const FVector &Point);
    FCoords &operator/=(const FRotator &Rot);
    FCoords &operator/=(const FScale &Scale);               // 0x93d80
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
    FCoords operator/(const FScale &Scale) const;
    FCoords operator/(const FVector &Point) const;
    FCoords operator+(const FVector &Point) const;

    FCoords Inverse() const;
    FCoords ApplyPivot(const FCoords &CoordsB) const;
    FCoords PivotInverse(const FCoords &CoordsB) const;
    FCoords GetInverse() const;
    FCoords Transpose() const;
    FCoords &RotateAboutAxis(const FVector &Axis, FLOAT Angle);
    FLOAT Determinant() const;
    FRotator OrthoRotation() const;
    FMatrix Matrix() const;
};

inline FCoords::FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY,
    const FVector &InZ)
    : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ)
{
}
inline FCoords &FCoords::operator*=(const FVector &Point)
{
    Origin -= Point;
    return *this;
}

#include "asm_transform.h"

inline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}
inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

inline FCoords FCoords::operator*(const FCoords &Coords) const { return FCoords(*this) *= Coords; }
inline FCoords FCoords::operator*(const FRotator &Rot) const { return FCoords(*this) *= Rot; }
inline FCoords FCoords::operator*(const FScale &Scale) const { return FCoords(*this) *= Scale; }
inline FCoords FCoords::operator*(const FVector &Point) const { return FCoords(*this) *= Point; }
inline FCoords FCoords::operator/(const FRotator &Rot) const { return FCoords(*this) /= Rot; }
inline FCoords FCoords::operator/(const FScale &Scale) const { return FCoords(*this) /= Scale; }
inline FCoords FCoords::operator/(const FVector &Point) const { return FCoords(*this) /= Point; }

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
    FMatrix(FPlane InX, FPlane InY, FPlane InZ, FPlane InW);    // 0x2c0b0, always a call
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

    FPlane TransformFPlane(const FPlane &P) const throw();  // 0x43d00, assembly: nothing in it throws
    FVector TransformFVector(const FVector &V) const; // a point
    FPlane TransformNormal(const FVector &V) const; // a direction
    FMatrix Inverse() const;
    FMatrix TransposeAdjoint() const;
    FLOAT Determinant() const;
    FCoords Coords();
};

// Forced in line: retail holds no copy of its own, not even where the compiler calls smaller functions.
__forceinline FVector FMatrix::TransformFVector(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
}
inline FPlane FMatrix::TransformNormal(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.f));
}

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(FVector Delta);                          // 0x2c040
};

// The matrix that scales a point along the three axes.
struct FScaleMatrix : public FMatrix {
    FScaleMatrix(FVector Scale);            // 0x2c270
};

struct FRotationMatrix : public FMatrix {
    FRotationMatrix(const FRotator &Rot);
};

struct FInverseRotationMatrix : public FMatrix {
    FInverseRotationMatrix(const FRotator &Rot);
};

// Math constants and tables, built at startup (0x3f85f0).
class FGlobalMath {
public:
    FVector WorldMin;                   // -32700 on each axis; the name is invented
    FVector WorldMax;                   // 32700 on each axis; the name is invented
    FCoords UnitCoords;
    FScale UnitScale;
    FCoords ViewCoords;

    FGlobalMath();
    // An angle is rounded down to a multiple of four.
    FLOAT SinTab(INT i) { return TrigFLOAT[(i >> ANGLE_SHIFT) & (NUM_ANGLES - 1)]; }
    FLOAT CosTab(INT i) { return TrigFLOAT[((i + 16384) >> ANGLE_SHIFT) & (NUM_ANGLES - 1)]; }
    // The same for an angle in radians.
    FLOAT SinFloat(FLOAT Angle) { return SinTab((INT)((Angle * 65536.f) / (2.f * PI))); }     // 0x11c1e0
    FLOAT CosFloat(FLOAT Angle) { return CosTab((INT)((Angle * 65536.f) / (2.f * PI))); }     // 0x11c210

private:
    enum { ANGLE_SHIFT = 2, NUM_ANGLES = 16384, NUM_SQRTS = 16384 };    // the names are invented

    FLOAT TrigFLOAT[NUM_ANGLES];        // the sine of i * 2 * PI / NUM_ANGLES; the name is invented
    FLOAT SqrtFLOAT[NUM_SQRTS];         // the square root of i / NUM_SQRTS; the name is invented
};

extern FGlobalMath GMath;               // 0x11232838
extern FVector GDefaultVector;          // 0x113169f8: the zero vector

// FRotator::Vector: the unit vector the rotation points along
inline FVector FRotator::Vector() { return (GMath.UnitCoords / *this).XAxis; }

// An axis-aligned box. Unlike the Versus one it says in a member whether it holds anything: UPrimitive leaves
// 0x1c bytes for it, and Core.Object declares the member.
struct FBox {
    FVector Min;
    FVector Max;
    BYTE IsValid;

    FBox() {}
    FBox(INT) { Init(); }
    FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax), IsValid(1) {}
    FBox(const FVector *Points, INT Count);         // unproved

    void Init()                                     // proved by the constructor of UPrimitive (0x732b0)
    {
        Min = Max = GDefaultVector;
        IsValid = 0;
    }

    FBox &operator+=(const FVector &Other);         // 0x47700
    FBox &operator+=(const FBox &Other);
    FBox operator+(const FBox &Other) const;        // unproved
    const FVector &GetExtrema(INT Index) const { return (&Min)[Index]; }
    FVector GetCenter() const { return FVector((Min + Max) * 0.5f); }
    FVector GetExtent() const { return (Max - Min) * 0.5f; }
    FBox ExpandBy(FLOAT W) const;                   // unproved
    FBox TransformBy(const FMatrix &M) const;       // unproved
    FBox TransformBy(const FCoords &Coords) const;  // 0xd2ac0
};

// FBox::operator+=: grows the box until it holds a point. Retail puts both in line despite their size.
__forceinline FBox &FBox::operator+=(const FVector &Other)
{
    if (IsValid) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Min = Max = Other;
        IsValid = 1;
    }
    return *this;
}

// FBox::operator+=: grows the box until it holds another one
__forceinline FBox &FBox::operator+=(const FBox &Other)
{
    if (IsValid && Other.IsValid) {
        Min.X = ::Min(Min.X, Other.Min.X);
        Min.Y = ::Min(Min.Y, Other.Min.Y);
        Min.Z = ::Min(Min.Z, Other.Min.Z);
        Max.X = ::Max(Max.X, Other.Max.X);
        Max.Y = ::Max(Max.Y, Other.Max.Y);
        Max.Z = ::Max(Max.Z, Other.Max.Z);
    } else
        *this = Other;
    return *this;
}

struct FRange {
    FLOAT Min;
    FLOAT Max;

    FRange() {}
    FRange(FLOAT InMin, FLOAT InMax);
    // Returns a copy.
    FRange operator*=(FLOAT Scale)                          // 0x11c140
    {
        Min *= Scale;
        Max *= Scale;
        return *this;
    }
    UBOOL IsZero() const { return Min == 0.f && Max == 0.f; }
    FLOAT GetCenter() const { return (Max + Min) * 0.5f; }
    FLOAT GetMax() const;
    FLOAT GetMin() const;
    FLOAT Size() const;
    // GetRand draws from the C runtime, GetSynchedRand from the generator the engine seeds itself.
    FLOAT GetRand() const;                                  // 0xa4740
    FLOAT GetSynchedRand() const;                           // 0xa4720
};

struct FRangeVector {
    FRange X;
    FRange Y;
    FRange Z;

    // Returns a copy.
    FRangeVector operator*=(FLOAT Scale)                    // 0x11c170
    {
        X.Min *= Scale;
        X.Max *= Scale;
        Y.Min *= Scale;
        Y.Max *= Scale;
        Z.Min *= Scale;
        Z.Max *= Scale;
        return *this;
    }
    FLOAT GetMax() const;
    FLOAT GetMaxSize() const;
    FVector GetRand() const;                                // 0xa47d0
    FVector GetSynchedRand() const;                         // 0xa4770
};

// Helpers without a class.
FLOAT PointToLineDistance(const FVector &Point, FVector &LineOrigin, FVector &LineDir);
FRotator InterpolateRotator(FLOAT Alpha, const FRotator &A, const FRotator &B);
INT InterpolateRotatorValue(FLOAT Rate, INT Current, INT Desired);                                  // 0x3f8490
FLOAT DampFloat(FLOAT Current, FLOAT Target, FLOAT Rate, FLOAT DeltaTime);                          // 0x3fc980
INT DampInt(INT Current, INT Target, FLOAT Rate, FLOAT DeltaTime);                                  // 0x3fc9d0
FVector DampVec(const FVector &Current, const FVector &Target, FLOAT Rate, FLOAT DeltaTime);        // 0x3fca20

#endif // CAMPAIGN_MATH_CORE_MATH_H
