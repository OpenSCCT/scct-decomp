// point_shapes.h -- the shapes that are made of a list of points
//
// hkConvexVerticesShape is a name of the library's own class descriptions. The names of its members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_POINT_SHAPES_H
#define CAMPAIGN_LIB_HAVOK_POINT_SHAPES_H

#include "hull/hull_points.h"
#include "hull/hull_topology.h"
#include "shapes.h"

// Any convex shape: its corners and planes.
class __declspec(align(16)) hkConvexVerticesShape : public hkConvexShape {
public:
    hkConvexVerticesShape(hkStridedPoints points, const hkArray<hkVector4>& planes); // 0x50b5a0

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const void* input, void* output) const;
    virtual void castRayWithCollector(const void* input, const void* body, void* collector) const;
    virtual void getSpheresInfo(SpheresInfo& info) const;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const;
    virtual void getVertices(const int* ids, int numIds, hkVector4* vertices) const;
    virtual void getFirstVertex(hkVector4& vertex) const;
    virtual int getNumVertices() const;

    int unk_10[52];
};

// Triangles that the shape holds itself. The name is invented.
class hkSimpleMeshShape : public hkShapeCollection {
public:
    hkSimpleMeshShape(const hkHullGeometry& geometry); // 0x508df0

    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const void* input, void* output) const;
    virtual void castRayWithCollector(const void* input, const void* body, void* collector) const;
    virtual int getFirstKey() const;
    virtual int getNextKey(int key) const;
    virtual const hkShape* getChildShape(int key, hkShapeBuffer& buffer) const;

    hkReal m_radius;
    hkArray<hkVector4> m_vertices;
    hkArray<hkHullTriangle> m_triangles;
    hkArray<int> unk_28;
};

#endif // CAMPAIGN_LIB_HAVOK_POINT_SHAPES_H
