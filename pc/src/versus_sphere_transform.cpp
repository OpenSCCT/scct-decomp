// versus_sphere_transform.cpp -- FSphere::TransformBy, a sphere moved by a matrix
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// The larger of two numbers that are not negative, compared by their bits.
inline FLOAT FloatMax(FLOAT A, FLOAT B)
{
    if (*(DWORD *)&A < *(DWORD *)&B)
        return B;
    return A;
}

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
