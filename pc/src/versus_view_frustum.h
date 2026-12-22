// versus_view_frustum.h -- corner points, planes and bounding sphere of a view volume (Versus)
//
// The structure name is invented; its size and members follow the function at 0x1409c0.
#ifndef VERSUS_VIEW_FRUSTUM_H
#define VERSUS_VIEW_FRUSTUM_H

typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;
typedef double DOUBLE;

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT X) { return (FLOAT)sqrt(X); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}

    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator/(FLOAT Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FVector(X * RScale, Y * RScale, Z * RScale);
    }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
};

__declspec(dllimport) extern const FVector GMath_Zero;  // through the pointer at 0x10ccacc0
__declspec(dllimport) extern const FVector GMath_UnitX; // through the pointer at 0x10ccacc4

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}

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
};

struct FBox {
    FVector Min, Max;

    FBox(const FVector *Points, INT Count);
    FVector GetCenter() const { return FVector((Min + Max) * 0.5f); }
    FBox &operator+=(const FVector &Other);
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
    FSphere(const FVector *Points, INT Count);
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FLOAT Determinant() const;
    FMatrix Inverse() const;
    FPlane TransformFPlane(const FPlane &P) const;
};

extern FMatrix GIdentityMatrix;

struct FViewFrustum {
    FVector Vertices[8]; // 0x00
    FPlane Planes[6];    // 0x60
    FSphere Bounds;      // 0xc0

    void Set(const FMatrix &Matrix);
};

#endif
