// collision_math.h -- the small calculations that several collision checks share
#ifndef CAMPAIGN_COLLISION_COLLISION_MATH_H
#define CAMPAIGN_COLLISION_COLLISION_MATH_H

#include "../math/core_math.h"

// CylinderPushOut: how far an upright cylinder reaches along Normal from its middle. The name is invented.
FLOAT CylinderPushOut(const FVector &Normal, FLOAT Radius, FLOAT Height);      // 0xb7c20

#endif // CAMPAIGN_COLLISION_COLLISION_MATH_H
