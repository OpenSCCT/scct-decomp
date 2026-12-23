// versus_actor_world_matrix.cpp -- the transformation from the world to an actor's space
#include "versus_build.h"
#include "versus_unreal_object.h"
#include "versus_canvas_matrix.h"

// guess: the product is an inline function. Retail has one copy of it on its own (RVA 0x7b110).
inline
#include "versus_matrix_product.inl"

struct FInverseRotationMatrix : public FMatrix {
    FInverseRotationMatrix(const FRotator &Rot);            // RVA 0x50ed0
};

class AActor : public UObject {
public:
    FMatrix WorldToLocal() const;

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;
    FVector PrePivot;
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;
    BYTE unk_ec[0x23c - 0xec];
    FLOAT DrawScale;
};

// AActor::WorldToLocal
FMatrix AActor::WorldToLocal() const
{
    return FTranslationMatrix(FVector(-Location.X, -Location.Y, -Location.Z))
        * FInverseRotationMatrix(Rotation)
        * FScaleMatrix(FVector(1.f / DrawScale3D.X, 1.f / DrawScale3D.Y, 1.f / DrawScale3D.Z)
                       / DrawScale)
        * FTranslationMatrix(PrePivot);
}

// Scaffolding for the link, not part of the unit. These bodies only give the calls the
// register conventions retail has.
struct FScaffoldPlane : public FPlane {
    FScaffoldPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW);
};
// FAKEMATCH: the original is the scale matrix at 0x81910, which has the scale on its diagonal. This
// body puts the scale in the fourth row; with the diagonal the link no longer gives retail's code.
FScaleMatrix::FScaleMatrix(const FVector &Scale)
    : FMatrix(FScaffoldPlane(1.f, 0.f, 0.f, 0.f), FScaffoldPlane(0.f, 1.f, 0.f, 0.f),
              FScaffoldPlane(0.f, 0.f, 1.f, 0.f),
              FScaffoldPlane(Scale.X, Scale.Y, Scale.Z, 0.f))
{
}
FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(FScaffoldPlane(1.f, 0.f, 0.f, 0.f), FScaffoldPlane(0.f, 1.f, 0.f, 0.f),
              FScaffoldPlane(0.f, 0.f, 1.f, 0.f),
              FScaffoldPlane(Delta.X, Delta.Y, Delta.Z, 1.f))
{
}

struct FScaffoldMatrix : public FMatrix {
    void operator*=(const FMatrix &Other);
};
void FScaffoldMatrix::operator*=(const FMatrix &Other)
{
    *(FMatrix *)this = *this * Other;
}
FInverseRotationMatrix::FInverseRotationMatrix(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(-Rot.Yaw, &S, &C);
    FScaffoldPlane W(0.f, 0.f, 0.f, 1.f);
    *(FMatrix *)this = FMatrix(FScaffoldPlane(+C, +S, 0.f, 0.f), FScaffoldPlane(-S, +C, 0.f, 0.f),
        FScaffoldPlane(0.f, 0.f, 1.f, 0.f), W);
    GMath.SinCos(-Rot.Pitch, &S, &C);
    *(FScaffoldMatrix *)this *= FMatrix(FScaffoldPlane(+C, 0.f, +S, 0.f), FScaffoldPlane(0.f, 1.f, 0.f, 0.f),
        FScaffoldPlane(-S, 0.f, +C, 0.f), W);
    GMath.SinCos(-Rot.Roll, &S, &C);
    *(FScaffoldMatrix *)this *= FMatrix(FScaffoldPlane(1.f, 0.f, 0.f, 0.f), FScaffoldPlane(0.f, +C, -S, 0.f),
        FScaffoldPlane(0.f, +S, +C, 0.f), W);
}

void Driver_ActorTransforms(const AActor *Actor, FMatrix *Out)
{
    Out[0] = Actor->WorldToLocal() * Out[2];
    Out[1] = Out[2] * Actor->WorldToLocal();
    Out[3] = FScaleMatrix(Actor->DrawScale3D) * FTranslationMatrix(Actor->Location);
}
FMatrix Driver_ReturnWorldToLocal(const AActor *Actor)
{
    return Actor->WorldToLocal();
}
