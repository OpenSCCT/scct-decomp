// versus_convex_volume_checks.h -- FConvexVolume as its sphere and box tests see it (Versus)
#ifndef VERSUS_CONVEX_VOLUME_CHECKS_H
#define VERSUS_CONVEX_VOLUME_CHECKS_H

#include <xmmintrin.h>
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_globals.h"
#include "versus_core_math.h"

enum { CF_Inside = 0x01, CF_Outside = 0x02 };

class FConvexVolume {
public:
    FPlane BoundingPlanes[32];
    INT NumPlanes;

    BYTE SphereCheck(const FSphere &Sphere) const;
    BYTE BoxCheck(const FVector &Origin, const FVector &Extent) const;
};

#endif
