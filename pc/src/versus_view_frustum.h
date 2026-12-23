// versus_view_frustum.h -- corner points, planes and bounding sphere of a view volume (Versus)
//
// The structure name is invented; its size and members follow the function at 0x1409c0.
#ifndef VERSUS_VIEW_FRUSTUM_H
#define VERSUS_VIEW_FRUSTUM_H

#include "versus_core_math.h"

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
#pragma intrinsic(sqrt)

extern FMatrix GIdentityMatrix;

struct FViewFrustum {
    FVector Vertices[8]; // 0x00
    FPlane Planes[6];    // 0x60
    FSphere Bounds;      // 0xc0

    void Set(const FMatrix &Matrix);
};

#endif
