// convex_welder_shape.cpp -- hkConvexWelderShape, a shape around a convex one whose contacts are
// smoothed
#include "convex_welder_shape.h"

template struct hkCinfoFunctionsOf<hkConvexWelderShape>;

// Returns the class description of the shape.
const hkClass* hkConvexWelderShape::getClass() const
{
    return &hkConvexWelderShapeClass;
}

// The box around the shape inside.
void hkConvexWelderShape::getAabb(const hkTransform& transform, hkReal tolerance,
                                  hkAabb& aabb) const
{
    m_childShape->getAabb(transform, tolerance, aabb);
}

// Returns the number of this type of shape.
int hkConvexWelderShape::getType() const
{
    return TYPE_CONVEX_WELDER;
}

// The ray meets the shape inside.
hkBool hkConvexWelderShape::castRay(const hkShapeRayCastInput& input,
                                    hkShapeRayCastOutput& output) const
{
    return m_childShape->castRay(input, output);
}

// The ray meets the shape inside, which stands below this one.
void hkConvexWelderShape::castRayWithCollector(const hkShapeRayCastInput& input,
                                               const hkCollisionBody& body,
                                               hkRayHitCollector& collector) const
{
    hkCollisionBody child(body.m_motion, &body);
    child.setShape(m_childShape);
    m_childShape->castRayWithCollector(input, child, collector);
}
