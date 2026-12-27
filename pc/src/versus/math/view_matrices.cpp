// view_matrices.cpp -- matrices that mirror a scene by a plane or look at a point

#include "../build.h"
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "../../unreal_types.h"
#include "core_math.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

struct FMirrorMatrix : public FMatrix
{
    FMirrorMatrix(const FPlane &Plane);
};

// FAKEMATCH: the original reads the variables GMath_UnitX, GMath_UnitY and GMath_UnitZ of core_math.h, at
// 0x10ccacb8 to 0x10ccacc4. As three variables they swap the operands of one product at 0x117a73;
// as parts of one object that starts at GMath (0x10ccac00) they do not. The names are invented.
struct FUnitVectors {
    BYTE unk_0[0xb8];
    FConstantVector UnitY;
    FConstantVector UnitZ;
    FConstantVector Zero;
    FConstantVector UnitX;
};
extern FUnitVectors GUnitVectors;

// MirrorByVector: a vector mirrored by the plane through the origin with the given normal.
// The name is invented.
// FAKEMATCH: the original is most likely one expression, V - Normal * (2 * (V | Normal)). The two
// reference locals and the extra parentheses only bring the x87 products into retail's order.
inline FVector MirrorByVector(const FVector &V, const FPlane &Normal)
{
    const FLOAT &Distance = V | Normal;
    const FVector &Offset = Normal * ((2.f * Distance));
    return V - Offset;
}

// MirrorByPlane: the unit coordinate system mirrored by a plane, as a matrix. The name is invented.
__forceinline FMatrix MirrorByPlane(const FPlane &Plane)
{
    FVector Origin;
    Origin = Plane * (2.f * Plane.W);
    FVector XAxis = MirrorByVector(GUnitVectors.UnitX, Plane);
    FVector YAxis = MirrorByVector(GUnitVectors.UnitY, Plane);
    FVector ZAxis = MirrorByVector(GUnitVectors.UnitZ, Plane);
    FVector Translation;
    Translation = -Origin;
    FMatrix Result(FPlane(XAxis.X, YAxis.X, ZAxis.X, 0.f),
                   FPlane(XAxis.Y, YAxis.Y, ZAxis.Y, 0.f),
                   FPlane(XAxis.Z, YAxis.Z, ZAxis.Z, 0.f),
                   FPlane(Translation | XAxis, Translation | YAxis, Translation | ZAxis, 1.f));
    return Result;
}

// FMirrorMatrix::FMirrorMatrix
__declspec(noinline) FMirrorMatrix::FMirrorMatrix(const FPlane &Plane)
{
    *(FMatrix *)this = MirrorByPlane(Plane);
}

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#define SMALL_NUMBER 1.e-8f

// FVector::Normalize: context for the link, matched elsewhere. As an inline function it is compiled
// after its callers, which then keep every register over the call as retail does.
__declspec(noinline) inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= SMALL_NUMBER) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

#pragma auto_inline(off)

// MakeLookAtMatrix (name invented): the world-to-view matrix of a viewer at Eye that looks at
// Target. The two planes are subtracted as FPlane (four components), which is why the difference
// passes through a temporary before it becomes the Z axis.
void MakeLookAtMatrix(FMatrix &Result, const FPlane &Target, const FPlane &Eye, const FVector &Up)
{
    FVector ZAxis = Target - Eye;
    ZAxis.Normalize();
    FVector XAxis = ZAxis ^ Up;
    XAxis.Normalize();
    FVector YAxis = XAxis ^ ZAxis;
    YAxis.Normalize();
    Result = FMatrix(
        FPlane(XAxis.X, YAxis.X, ZAxis.X, 0.0f),
        FPlane(XAxis.Y, YAxis.Y, ZAxis.Y, 0.0f),
        FPlane(XAxis.Z, YAxis.Z, ZAxis.Z, 0.0f),
        FPlane(-(XAxis | Eye), -(YAxis | Eye), -(ZAxis | Eye), 1.0f));
}

#pragma auto_inline(on)

// Scaffolding for the link, not part of the units.
// FMatrix::FMatrix (0x4fbc0), recorded elsewhere.
__declspec(noinline) FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ,
                                      const FPlane &InW)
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

void Driver_117a00(FMatrix *Out, const FPlane *Planes)
{
    new (&Out[0]) FMirrorMatrix(Planes[0]);
    new (&Out[1]) FMirrorMatrix(Planes[1]);
}

void Escape(void *);

void Driver_Vectors(FVector *V)
{
    Escape(V);
    V[0].Normalize();
    V[5].Normalize();
}

void Driver_LookAt(FMatrix *M, const FPlane *P, const FVector *V)
{
    MakeLookAtMatrix(M[0], P[0], P[1], V[0]);
    MakeLookAtMatrix(M[1], P[2], P[3], V[1]);
}
