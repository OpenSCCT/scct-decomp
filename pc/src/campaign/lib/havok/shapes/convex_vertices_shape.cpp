// convex_vertices_shape.cpp -- hkConvexVerticesShape, the smallest convex shape around some points
//
// The names of the functions are invented, except castRay and getCinfo.
#include "solid_shapes.h"
#include "box_bounds.h"

// A vertex some bytes behind another one.
static inline const hkReal* hkAddStride(const hkReal* vertex, int numBytes)
{
    return reinterpret_cast<const hkReal*>(reinterpret_cast<const char*>(vertex) + numBytes);
}

// The vertices are put together on demand.
void hkConvexVerticesShape::getSpheresInfo(SpheresInfo& info) const
{
    info.m_numSpheres = m_numVertices;
    info.m_bufferElementSize = sizeof(hkVector4);
    info.m_useBuffer = true;
}

// The first of the vertices.
void hkConvexVerticesShape::getFirstVertex(hkVector4& vertex) const
{
    vertex.x = m_rotatedVertices[0].m_x(0);
    vertex.y = m_rotatedVertices[0].m_y(0);
    vertex.z = m_rotatedVertices[0].m_z(0);
    vertex.w = 0.0f;
}

// All vertices; the radius is the last number of each.
const hkVector4* hkConvexVerticesShape::getSpheres(hkVector4* buffer) const
{
    hkVector4 vertex;
    const FourVertices* four = m_rotatedVertices.begin();
    hkVector4* sphere = buffer;
    int i;
    for (i = m_numVertices - 1; i >= 3; i -= 4) {
        vertex.set(four->m_x(0), four->m_y(0), four->m_z(0), m_radius);
        *sphere++ = vertex;
        vertex.set(four->m_x(1), four->m_y(1), four->m_z(1), m_radius);
        *sphere++ = vertex;
        vertex.set(four->m_x(2), four->m_y(2), four->m_z(2), m_radius);
        *sphere++ = vertex;
        vertex.set(four->m_x(3), four->m_y(3), four->m_z(3), m_radius);
        *sphere++ = vertex;
        four++;
    }
    if (i >= 0) {
        vertex.set(four->m_x(0), four->m_y(0), four->m_z(0), m_radius);
        *sphere++ = vertex;
    }
    if (i >= 1) {
        vertex.set(four->m_x(1), four->m_y(1), four->m_z(1), m_radius);
        *sphere++ = vertex;
    }
    if (i >= 2) {
        vertex.set(four->m_x(2), four->m_y(2), four->m_z(2), m_radius);
        *sphere++ = vertex;
    }
    return buffer;
}

// The vertices with the numbers given.
void hkConvexVerticesShape::getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const
{
    for (int i = numIds - 1; i >= 0; i--) {
        int id = *ids;
        const FourVertices& four = m_rotatedVertices[id >> 2];
        int column = id & 3;
        hkVector4& vertex = *vertices;
        vertex.x = four.m_x(column);
        vertex.y = four.m_y(column);
        vertex.z = four.m_z(column);
        hkSetVertexId(*vertices, id);
        ids++;
        vertices++;
    }
}

// The box along the axes of the world around the shape.
void hkConvexVerticesShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    hkGetBoxBounds(transform, m_aabbHalfExtents, m_aabbCenter, m_radius + tolerance, aabb);
}

// Takes other vertices. The last one fills the places that are left over.
void hkConvexVerticesShape::setVertices(const hkReal* vertices, int stride, int numVertices)
{
    int numPlaces = (numVertices + 3) & ~3;
    m_numVertices = numVertices;
    m_rotatedVertices.setSize(numPlaces / 4);
    const hkReal* vertex = vertices;
    int i;
    for (i = 0; i < numVertices; i++) {
        m_rotatedVertices[i / 4].m_x(i & 3) = vertex[0];
        m_rotatedVertices[i / 4].m_y(i & 3) = vertex[1];
        m_rotatedVertices[i / 4].m_z(i & 3) = vertex[2];
        vertex = hkAddStride(vertex, stride);
    }
    vertex = hkAddStride(vertex, -stride);
    for (; i < numPlaces; i++) {
        m_rotatedVertices[i >> 2].m_x(i & 3) = vertex[0];
        m_rotatedVertices[i >> 2].m_y(i & 3) = vertex[1];
        m_rotatedVertices[i >> 2].m_z(i & 3) = vertex[2];
    }
    hkAabb bounds;
    hkFindVertexBounds(vertices, numVertices, stride, bounds);
    m_aabbCenter.setAdd(bounds.m_min, bounds.m_max);
    m_aabbCenter.setMul(0.5f);
    m_aabbHalfExtents.setSub(bounds.m_max, bounds.m_min);
    m_aabbHalfExtents.setMul(0.5f);
}

// Makes a shape from its vertices and planes.
hkConvexVerticesShape::hkConvexVerticesShape(hkStridedPoints points, const hkArray<hkVector4>& planeEquations)
    : hkConvexShape(s_defaultRadius)
{
    m_planeEquations = planeEquations;
    setVertices(points.m_points, points.m_stride, points.m_numPoints);
}

// Makes a shape from a construction record.
hkConvexVerticesShape::hkConvexVerticesShape(const Cinfo& cinfo) : hkConvexShape(cinfo)
{
    m_planeEquations = cinfo.m_planeEquations;
    setVertices(&cinfo.m_vertices[0].x, sizeof(hkVector4), cinfo.m_vertices.getSize());
}
