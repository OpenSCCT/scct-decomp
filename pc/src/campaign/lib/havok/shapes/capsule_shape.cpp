// capsule_shape.cpp -- hkCapsuleShape, a line with a radius
//
// The names of the functions are invented, except castRay, getCinfo and updateFromCinfo.
#include "solid_shapes.h"

// The two ends of the line are kept by the shape itself.
void hkCapsuleShape::getSpheresInfo(SpheresInfo& info) const
{
    info.m_numSpheres = 2;
    info.m_bufferElementSize = sizeof(hkVector4);
    info.m_useBuffer = false;
}

// Fills in a construction record.
void hkCapsuleShape::getCinfo(Cinfo& cinfo) const
{
    hkConvexShape::getCinfo(cinfo);
    cinfo.m_vertexA = m_vertexA;
    cinfo.m_vertexB = m_vertexB;
}

// Takes the values of a construction record.
void hkCapsuleShape::updateFromCinfo(const Cinfo& cinfo)
{
    hkConvexShape::updateFromCinfo(cinfo);
    m_vertexA = cinfo.m_vertexA;
    m_vertexA(3) = cinfo.m_radius;
    m_vertexB = cinfo.m_vertexB;
    m_vertexB(3) = cinfo.m_radius;
}

// One of the ends.
void hkCapsuleShape::getFirstVertex(hkVector4& vertex) const
{
    vertex = m_vertexB;
}

// Makes a capsule from the ends of its line and its radius.
hkCapsuleShape::hkCapsuleShape(const hkVector4& vertexA, const hkVector4& vertexB, hkReal radius) : hkConvexShape(radius)
{
    m_vertexA = vertexA;
    m_vertexA(3) = radius;
    m_vertexB = vertexB;
    m_vertexB(3) = radius;
}

// Makes a capsule from a construction record.
hkCapsuleShape::hkCapsuleShape(const Cinfo& cinfo) : hkConvexShape(cinfo)
{
    m_vertexA = cinfo.m_vertexA;
    m_vertexA(3) = cinfo.m_radius;
    m_vertexB = cinfo.m_vertexB;
    m_vertexB(3) = cinfo.m_radius;
}
