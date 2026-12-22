// versus_anim_notify_effect_users.cpp -- an ordinary caller, compiled without /GL as link context
//
// Never a unit of its own. Retail calls TransformVectorBy from objects outside the link-time code
// generation too, so it keeps the ordinary member convention.
#include "versus_anim_notify_effect.h"

FVector UseTransformVector(const FVector &Vector, const FCoords &Coords)
{
    return Vector.TransformVectorBy(Coords);
}
FVector (FVector::*GTransformVector)(const FCoords &) const = &FVector::TransformVectorBy;
