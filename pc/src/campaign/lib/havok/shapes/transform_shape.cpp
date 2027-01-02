// transform_shape.cpp -- hkTransformShape, a shape in another place
//
// The names of the functions are invented, except castRay and getCinfo.
#include "solid_shapes.h"

// Fills in a construction record.
void hkTransformShape::getCinfo(Cinfo& cinfo) const
{
    hkShape::getCinfo(cinfo);
    cinfo.m_childShape = const_cast<hkShape*>(m_childShape);
    cinfo.m_transform = m_transform;
}

// The box around the other shape.
void hkTransformShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    hkTransform childTransform;
    childTransform.setMul(transform, m_transform);
    m_childShape->getAabb(childTransform, tolerance, aabb);
}

// Holds the other shape; it is not moved at first.
hkTransformShape::hkTransformShape(const hkShape* childShape) : m_childShape(childShape)
{
    m_transform.setIdentity();
    const_cast<hkShape*>(m_childShape)->addReference();
}

// Lets the other shape go.
hkTransformShape::~hkTransformShape()
{
    const_cast<hkShape*>(m_childShape)->removeReference();
}

// Takes the other shape and its place from a construction record.
hkTransformShape::hkTransformShape(const Cinfo& cinfo) : hkShape(cinfo)
{
    m_transform = cinfo.m_transform;
    m_childShape = cinfo.m_childShape;
    const_cast<hkShape*>(m_childShape)->addReference();
}

// Where a ray meets the other shape.
hkBool hkTransformShape::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    hkShapeRayCastInput childInput = input;
    childInput.m_from.setInverseTransformedInline(m_transform, input.m_from);
    childInput.m_to.setInverseTransformedInline(m_transform, input.m_to);
    hkBool hit = m_childShape->castRay(childInput, output);
    if (hit) {
        hkVector4 normal = output.m_normal;
        output.m_normal.setRotated(m_transform.m_rotation, normal);
    }
    return hit;
}
