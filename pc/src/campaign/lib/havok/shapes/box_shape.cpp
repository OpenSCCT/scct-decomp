// box_shape.cpp -- hkBoxShape, a box around the origin
//
// The names of the functions are invented.
#include "solid_shapes.h"
#include "box_bounds.h"

// 0x1114a430: the signs of the corners of a box.
extern const hkVector4 hkBoxCornerSigns[8];

// The box has eight corners, which the caller has to keep.
void hkBoxShape::getSpheresInfo(SpheresInfo& info) const
{
    info.m_numSpheres = 8;
    info.m_bufferElementSize = sizeof(hkVector4);
    info.m_useBuffer = true;
}

// Fills in a construction record.
void hkBoxShape::getCinfo(Cinfo& cinfo) const
{
    hkConvexShape::getCinfo(cinfo);
    cinfo.m_halfExtents = m_halfExtents;
}

// Takes another size. The last number is the smallest of the three.
void hkBoxShape::setHalfExtents(const hkVector4& halfExtents)
{
    m_halfExtents = halfExtents;
    m_halfExtents(3) = m_halfExtents(0) < m_halfExtents(1) ? m_halfExtents(0) : m_halfExtents(1);
    m_halfExtents(3) = m_halfExtents(2) < m_halfExtents(3) ? m_halfExtents(2) : m_halfExtents(3);
}

// One of the corners.
void hkBoxShape::getFirstVertex(hkVector4& vertex) const
{
    vertex = m_halfExtents;
}

// The box along the axes of the world around the turned box.
void hkBoxShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    hkGetBoxBounds(transform, m_halfExtents, m_radius + tolerance, aabb);
}

// The corner that lies farthest in a direction.
void hkBoxShape::getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const
{
    vertex = m_halfExtents;
    hkFlipSigns(vertex, direction);
    int id = hkGetNegativeMask(vertex) & 0xe;
    hkSetVertexId(vertex, id);
}

// The corners with the numbers given.
void hkBoxShape::getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const
{
    for (int i = numIds - 1; i >= 0; i--) {
        int id = *ids;
        // The numbers are even ones.
        const hkVector4& signs = *reinterpret_cast<const hkVector4*>(&hkBoxCornerSigns[0].x + id * 2);
        vertices->setMul4(m_halfExtents, signs);
        hkSetVertexId(*vertices, *ids);
        ids++;
        vertices++;
    }
}

// Makes a box from half its size and the radius of its edges.
hkBoxShape::hkBoxShape(const hkVector4& halfExtents, hkReal radius) : hkConvexShape(radius)
{
    setHalfExtents(halfExtents);
}

// Makes a box from a construction record.
hkBoxShape::hkBoxShape(const Cinfo& cinfo) : hkConvexShape(cinfo)
{
    setHalfExtents(cinfo.m_halfExtents);
}
