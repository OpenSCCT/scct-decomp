// core_view_frustum.h -- the volume of a view (Versus)
#ifndef VERSUS_MATH_CORE_VIEW_FRUSTUM_H
#define VERSUS_MATH_CORE_VIEW_FRUSTUM_H

// The includer brings FVector, FPlane, FSphere and FMatrix (math/core_math.h). The name is
// invented; size and members follow the functions listed with them.

struct FMatrix;

// The corner points, planes and bounding sphere of a view.
struct FViewFrustum {
    FVector Vertices[8]; // 0x00
    FPlane Planes[6];    // 0x60
    FSphere Bounds;      // 0xc0

    void Set(const FMatrix &Matrix);                    // 0x1409c0
    UBOOL SphereCheck(const FSphere &Sphere) const;     // 0x117ca0
    UBOOL Intersects(const FViewFrustum &Other) const;  // 0x51870
};

#endif
