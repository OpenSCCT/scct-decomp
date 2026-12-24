// plane_transforms.cpp -- a plane seen from a coordinate system
#include "core_math.h"

// FPlane::TransformPlaneBy: the plane seen from a system whose axes are unit vectors. The name is invented.
FPlane FPlane::TransformPlaneBy(const FCoords &Coords) const
{
    FVector Normal = TransformVectorBy(Coords);
    return FPlane(Normal, W - (Coords.Origin.TransformVectorBy(Coords) | Normal));
}
