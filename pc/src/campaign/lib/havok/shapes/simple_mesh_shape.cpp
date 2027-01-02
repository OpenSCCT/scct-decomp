// simple_mesh_shape.cpp -- hkSimpleMeshShape, triangles over some vertices
//
// The names of the functions are invented, except getCinfo.
#include "simple_mesh_shape.h"

// Adds a triangle over three of the vertices.
void hkSimpleMeshShape::addTriangle(int a, int b, int c)
{
    Triangle& triangle = m_triangles.expandOne();
    triangle.m_a = a;
    triangle.m_b = b;
    triangle.m_c = c;
}

// The box around all vertices.
void hkSimpleMeshShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    aabb.m_min.set(FLT_MAX, FLT_MAX, FLT_MAX);
    aabb.m_max.set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (int i = 0; i < m_vertices.getSize(); i++) {
        hkVector4 vertex;
        vertex.setTransformedPoint(transform, m_vertices[i]);
        aabb.m_min.setMin(aabb.m_min, vertex);
        aabb.m_max.setMax(aabb.m_max, vertex);
    }
    hkVector4 reach;
    reach.setAll(tolerance + m_radius);
    aabb.m_min.setSub(aabb.m_min, reach);
    aabb.m_max.setAdd(aabb.m_max, reach);
}

// The number of the next triangle.
hkShapeKey hkSimpleMeshShape::getNextKey(hkShapeKey key) const
{
    int next = key + 1;
    if (next < m_triangles.getSize()) {
        return next;
    }
    return HK_INVALID_SHAPE_KEY;
}

// Makes the shape of a triangle in the buffer.
const hkShape* hkSimpleMeshShape::getChildShape(hkShapeKey key, hkShapeBuffer& buffer) const
{
    hkTriangleShape* shape = ::new (&buffer) hkTriangleShape(m_radius);
    shape->setVertex(0, m_vertices[m_triangles[key].m_a]);
    shape->setVertex(1, m_vertices[m_triangles[key].m_b]);
    shape->setVertex(2, m_vertices[m_triangles[key].m_c]);
    return shape;
}

// Makes a shape without triangles.
hkSimpleMeshShape::hkSimpleMeshShape() : m_radius(0.05f)
{
}
