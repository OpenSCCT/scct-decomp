// versus_sky_scene_node_link.cpp -- link context for versus_sky_scene_node.cpp: the two
// matrices it builds, with the bodies recorded at 0x819b0 and 0x50ed0
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"


// 0x819b0
__declspec(noinline) FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(0, 0, 1, 0),
              FPlane(Delta.X, Delta.Y, Delta.Z, 1))
{
}

// 0x50ed0
__declspec(noinline) FInverseRotationMatrix::FInverseRotationMatrix(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(-Rot.Yaw, &S, &C);
    FPlane W(GMath_Zero, 1.f);
    *(FMatrix *)this = FMatrix(FPlane(+C, +S, 0.f, 0.f), FPlane(-S, +C, 0.f, 0.f),
                               FPlane(GMath_UnitZ, 0.f), W);
    GMath.SinCos(-Rot.Pitch, &S, &C);
    *this *= FMatrix(FPlane(+C, 0.f, +S, 0.f), FPlane(GMath_UnitY, 0.f), FPlane(-S, 0.f, +C, 0.f), W);
    GMath.SinCos(-Rot.Roll, &S, &C);
    *this *= FMatrix(FPlane(GMath_UnitX, 0.f), FPlane(0.f, +C, -S, 0.f), FPlane(0.f, +S, +C, 0.f), W);
}
