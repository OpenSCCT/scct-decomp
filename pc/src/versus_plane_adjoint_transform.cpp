// versus_plane_adjoint_transform.cpp -- carrying a plane through a transform (Versus, 0x140f70)
//
// The executable names none of these math types and functions. The names follow the recorded
// callers in versus_model_hull_check.cpp and are not confirmed by evidence.
typedef float FLOAT;
typedef int INT;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}

    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FVector SafeNormal() const; // 0x50d30
};

struct FMatrix;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(const FVector &Base, const FVector &Normal) : FVector(Normal), W(Base | Normal) {}

    FPlane operator*(FLOAT Scale) const
    {
        return FPlane(X * Scale, Y * Scale, Z * Scale, W * Scale);
    }
    FPlane TransformByUsingAdjointT(const FMatrix &Transform, const FMatrix &Adjoint) const;
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const; // 0x4fe60
    FVector TransformFVector(const FVector &V) const { return TransformFPlane(FPlane(V, 1.f)); }
    FPlane TransformNormal(const FVector &V) const { return TransformFPlane(FPlane(V, 0.f)); }
    FLOAT Determinant() const; // 0x4ff90
};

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
