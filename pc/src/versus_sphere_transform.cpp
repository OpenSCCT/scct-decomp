// versus_sphere_transform.cpp -- FSphere::TransformBy, a sphere moved by a matrix
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

// The larger of two numbers that are not negative, compared by their bits.
inline FLOAT FloatMax(FLOAT A, FLOAT B)
{
    if (*(DWORD *)&A < *(DWORD *)&B)
        return B;
    return A;
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const;
    FVector TransformFVector(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
    }
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
    FSphere TransformBy(const FMatrix &M) const;
};

// FSphere::TransformBy
FSphere FSphere::TransformBy(const FMatrix &M) const
{
    FVector Center = M.TransformFVector(*this);
    FVector XAxis(M.M[0][0], M.M[0][1], M.M[0][2]);
    FVector YAxis(M.M[1][0], M.M[1][1], M.M[1][2]);
    FVector ZAxis(M.M[2][0], M.M[2][1], M.M[2][2]);
    FLOAT Scale = appSqrt(FloatMax(XAxis.SizeSquared(),
                                   FloatMax(YAxis.SizeSquared(), ZAxis.SizeSquared())));
    return FSphere(Center, Scale * W);
}

// Scaffolding for the link, not part of the unit.
void Driver_117db0(FSphere *Out, const FSphere *Sphere, const FMatrix *M)
{
    Out[0] = Sphere[0].TransformBy(M[0]);
    Out[1] = Sphere[1].TransformBy(M[1]);
}
