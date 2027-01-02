// bounding_volume_shape.cpp -- hkBvShape, a shape with a simpler one around it
#include "bounding_volume_shape.h"

template struct hkCinfoFunctionsOf<hkBvShape>;

// Returns the class description of the shape.
const hkClass* hkBvShape::getClass() const
{
    return &hkBvShapeClass;
}

// The box around the simpler shape.
void hkBvShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    m_boundingVolumeShape->getAabb(transform, tolerance, aabb);
}

// Returns the number of this type of shape.
int hkBvShape::getType() const
{
    return TYPE_BV;
}

// The ray meets the shape inside.
hkBool hkBvShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    return m_childShape->castRay(input, output);
}

// The ray meets the shape inside, which stands below this one.
void hkBvShape::castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                     hkRayHitCollector& collector) const
{
    hkCollisionBody child(body.m_motion, &body);
    child.setShape(m_childShape);
    m_childShape->castRayWithCollector(input, child, collector);
}

// Takes both shapes from a construction record.
hkBvShape::hkBvShape(const Cinfo& cinfo)
    : hkShape(cinfo), m_boundingVolumeShape(cinfo.m_boundingVolumeShape),
        m_childShape(cinfo.m_childShape)
{
    const_cast<hkShape*>(m_childShape)->addReference();
    const_cast<hkShape*>(m_boundingVolumeShape)->addReference();
}

// Lets go of both shapes.
hkBvShape::~hkBvShape()
{
    const_cast<hkShape*>(m_childShape)->removeReference();
    const_cast<hkShape*>(m_boundingVolumeShape)->removeReference();
}
