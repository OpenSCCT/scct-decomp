// triangle_shape.cpp -- hkTriangleShape, a triangle with a radius
//
// The names of the functions are invented, except castRay.
#include "solid_shapes.h"

// The corners are put together on demand.
void hkTriangleShape::getSpheresInfo(SpheresInfo& info) const
{
    info.m_numSpheres = 3;
    info.m_bufferElementSize = sizeof(hkVector4);
    info.m_useBuffer = true;
}

// Puts the number of a vertex in its place behind the coordinates, as a number close to a half.
static __forceinline void setVertexId(hkVector4& vertex, int id)
{
    *reinterpret_cast<unsigned int*>(&vertex.w) = 0x3f000000 | (unsigned int)id;
}

// Copies the four numbers one by one.
static __forceinline void assignVertex(hkVector4& to, const hkVector4& from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
    to.w = from.w;
}

// Copies the vertices that are asked for. The number of a vertex is its distance from the first one in bytes.
void hkTriangleShape::getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const
{
    for (int i = numIds - 1; i >= 0; --i, ids++, vertices++) {
        const hkVector4* from = (const hkVector4*)((const char*)&getVertex(0) + *ids);
        assignVertex(*vertices, *from);
        setVertexId(*vertices, *ids);
    }
}

// The first of the corners.
void hkTriangleShape::getFirstVertex(hkVector4& vertex) const
{
    vertex = m_vertexA;
}

// The box along the axes of the world around the triangle.
void hkTriangleShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    hkReal reach = tolerance + m_radius;
    hkVector4 a;
    hkVector4 b;
    hkVector4 c;
    a.setTransformedPoint(transform, m_vertexA);
    b.setTransformedPoint(transform, m_vertexB);
    c.setTransformedPoint(transform, m_vertexC);
    aabb.m_min.setMin(a, b);
    aabb.m_max.setMax(a, b);
    aabb.m_min.setMin(aabb.m_min, c);
    aabb.m_max.setMax(aabb.m_max, c);
    hkVector4 border;
    border.setAll(reach);
    aabb.m_min.setSub(aabb.m_min, border);
    aabb.m_max.setAdd(aabb.m_max, border);
}

// The corners; the radius is the last number of each.
const hkVector4* hkTriangleShape::getSpheres(hkVector4* buffer) const
{
    hkVector4* sphere = buffer;
    *sphere = m_vertexA;
    (*sphere)(3) = m_radius;
    sphere++;
    *sphere = m_vertexB;
    (*sphere)(3) = m_radius;
    sphere++;
    *sphere = m_vertexC;
    (*sphere)(3) = m_radius;
    return buffer;
}

// The corner that lies farthest in a direction.
void hkTriangleShape::getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const
{
    hkReal x = direction.x;
    hkReal y = direction.y;
    hkReal z = direction.z;
    hkVector4 projections;
    projections.x = x * m_vertexA.x + y * m_vertexA.y + z * m_vertexA.z;
    projections.y = x * m_vertexB.x + y * m_vertexB.y + z * m_vertexB.z;
    projections.z = x * m_vertexC.x + y * m_vertexC.y + z * m_vertexC.z;
    int id;
    hkReal largest;
    if (projections.z > projections.y) {
        largest = projections.z;
        id = 2 * sizeof(hkVector4);
    } else {
        largest = projections.y;
        id = sizeof(hkVector4);
    }
    if (projections.x > largest) {
        id = 0;
    }
    // The number of a corner is its distance from the first one in bytes.
    const hkVector4& farthest =
        *reinterpret_cast<const hkVector4*>(reinterpret_cast<const char*>(&m_vertexA) + id);
    vertex = farthest;
    hkSetVertexId(vertex, id);
}
