// versus_plane_adjoint_transform.cpp -- carrying a plane through a transform (Versus, 0x140f70)
//
// The executable names none of these math types and functions. The names follow the recorded
// callers in versus_model_hull_check.cpp and are not confirmed by evidence.
#include "versus_core_math.h"


#include "versus_matrix_determinant.inl"

// 0x140f70: carries a plane through a transform whose transposed adjoint is known. The normal is
// turned by the adjoint and made unit length. It changes side where the determinant is negative.
FPlane FPlane::TransformByUsingAdjointT(const FMatrix &Transform, const FMatrix &Adjoint) const
{
    FVector Normal = Adjoint.TransformNormal(*this).SafeNormal();
    if (Transform.Determinant() < 0.f)
        Normal *= -1.f;
    return FPlane(Transform.TransformFVector(*this * W), Normal);
}

// Scaffolding for the link, not part of the unit.
void Driver_PlaneTransform(FPlane *Planes, const FMatrix *Transforms, INT Index)
{
    Planes[0] = Planes[1].TransformByUsingAdjointT(Transforms[Index], Transforms[1]);
    Planes[Index] = Planes[Index + 3].TransformByUsingAdjointT(Transforms[2], Transforms[Index]);
}
