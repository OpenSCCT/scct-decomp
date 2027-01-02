// convex_shape.cpp -- hkConvexShape, the base of the convex shapes
//
// The names of the functions are invented.
#include "solid_shapes.h"

// Takes the radius and the number of its user from a construction record.
void hkConvexShape::getCinfo(Cinfo& cinfo) const
{
    hkSphereRepShape::getCinfo(cinfo);
    cinfo.m_radius = m_radius;
}

// How far the shape reaches in a direction.
hkReal hkConvexShape::getMaximumProjection(const hkVector4& direction) const
{
    hkVector4 vertex;
    getSupportingVertex(direction, vertex);
    return vertex.dot3(direction) + m_radius;
}
