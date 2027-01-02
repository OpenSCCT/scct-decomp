// soft_body_shapes.cpp -- helpers for the arrays of a soft body that stand on their own
#include "../core/compiled_out_check.h"
#include "soft_body.h"

// TArray<FESBParticle>::CountBytes: tells an archive how much memory the particles take.
template void TArray<FESBParticle>::CountBytes(FArchive &Ar);

// VIEW: part of FPlane, to be joined with math/core_math.h: the copy constructor as it stands on its own here.
struct FShapePlane : public FPlane {
    FShapePlane(const FShapePlane &Other) { *(FPlane *)this = Other; }
};

// VIEW: part of FSphere, to be joined with math/core_math.h.
struct FShapeSphere : public FSphere {
    FShapeSphere(const FShapeSphere &Other) { *(FPlane *)this = Other; }
};

// Copies shapes out of the arrays. The assertions keep the copy constructors calls.
void CopyShapes(FShapePlane *Plane, FShapeSphere *Sphere, const FShapePlane &OldPlane, const FShapeSphere &OldSphere)
{
    check(Plane);
    check(Sphere);
    new (Plane) FShapePlane(OldPlane);
    new (Sphere) FShapeSphere(OldSphere);
}
