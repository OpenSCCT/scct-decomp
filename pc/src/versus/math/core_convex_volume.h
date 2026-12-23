// core_convex_volume.h -- the planes that bound a volume (Versus)
#ifndef VERSUS_MATH_CORE_CONVEX_VOLUME_H
#define VERSUS_MATH_CORE_CONVEX_VOLUME_H

// The includer brings FVector and FPlane (math/core_math.h). The name is invented; size and
// members follow the functions listed with them.

class FPoly;
struct FSphere;

// The planes that bound what is seen through a chain of portals.
class FConvexVolume {
public:
    enum { MaxPlanes = 32 };

    FPlane BoundingPlanes[MaxPlanes];
    INT NumPlanes;

    FConvexVolume() : NumPlanes(0) {}

    BYTE SphereCheck(const FSphere &Sphere) const;                          // 0x110e00
    BYTE BoxCheck(const FVector &Origin, const FVector &Extent) const;      // 0x111050
    FPoly ClipPolygon(FPoly Polygon) const;
};

#endif
