// vertex_bounds.cpp -- the box around the vertices that a convex shape is made from
#include "../aabb.h"
#include "../hk_math.h"

// A vertex some bytes behind another one. The name is invented.
inline const hkReal* hkAddStride(const hkReal* vertex, int numBytes)
{
    return reinterpret_cast<const hkReal*>(reinterpret_cast<const char*>(vertex) + numBytes);
}

// Finds the box around vertices that lie stride bytes apart. The name is invented.
void hkFindVertexBounds(const hkReal* vertices, int numVertices, int stride, hkAabb& aabb)
{
    aabb.m_min(0) = vertices[0];
    aabb.m_min(1) = vertices[1];
    aabb.m_min(2) = vertices[2];
    aabb.m_min(3) = 0.0f;
    aabb.m_max = aabb.m_min;
    for (int i = 0; i < numVertices; ++i) {
        const hkReal* vertex = hkAddStride(vertices, i * stride);
        aabb.m_max(0) = hkMax(aabb.m_max(0), vertex[0]);
        aabb.m_max(1) = hkMax(aabb.m_max(1), vertex[1]);
        aabb.m_max(2) = hkMax(aabb.m_max(2), vertex[2]);
        aabb.m_min(0) = hkMin(aabb.m_min(0), vertex[0]);
        aabb.m_min(1) = hkMin(aabb.m_min(1), vertex[1]);
        aabb.m_min(2) = hkMin(aabb.m_min(2), vertex[2]);
    }
}
