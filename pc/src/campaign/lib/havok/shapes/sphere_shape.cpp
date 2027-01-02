// sphere_shape.cpp -- hkSphereShape, a point with a radius
//
// The names of the functions are invented, except castRay.
#include "solid_shapes.h"

// The shape is one sphere, which the caller has to keep.
void hkSphereShape::getSpheresInfo(SpheresInfo& info) const
{
    info.m_numSpheres = 1;
    info.m_bufferElementSize = sizeof(hkVector4);
    info.m_useBuffer = true;
}

// The only vertex is the origin.
void hkSphereShape::getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const
{
    vertex.setZero();
}

// Every vertex is the origin.
void hkSphereShape::getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const
{
    for (int i = numIds - 1; i >= 0; i--) {
        vertices->setZero();
        vertices++;
    }
}

// The only vertex is the origin.
void hkSphereShape::getFirstVertex(hkVector4& vertex) const
{
    vertex.setZero();
}

// The box around the sphere.
void hkSphereShape::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    hkVector4 reach;
    reach.setAll(tolerance + m_radius);
    aabb.m_min.setSub(transform.m_translation, reach);
    aabb.m_max.setAdd(transform.m_translation, reach);
}

// The sphere itself.
const hkVector4* hkSphereShape::getSpheres(hkVector4* buffer) const
{
    hkVector4 sphere(0.0f, 0.0f, 0.0f, m_radius);
    *buffer = sphere;
    return buffer;
}

// A sphere from a construction record.
hkSphereShape::hkSphereShape(const Cinfo& cinfo) : hkConvexShape(cinfo)
{
}
