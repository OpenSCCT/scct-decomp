// cylinder_shape.h -- the shape of a cylinder for the rigid body of an actor
#ifndef CAMPAIGN_PHYSICS_CYLINDER_SHAPE_H
#define CAMPAIGN_PHYSICS_CYLINDER_SHAPE_H

#include "../math/core_math.h"

class hkConvexShape;

hkConvexShape *CreateCylinderShape(INT Axis, INT NumSides, FLOAT Radius, FLOAT HalfHeight);     // 0x1074e0

#endif // CAMPAIGN_PHYSICS_CYLINDER_SHAPE_H
