// simple_mesh_shape.h -- hkSimpleMeshShape, triangles over some vertices
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_SIMPLE_MESH_SHAPE_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_SIMPLE_MESH_SHAPE_H

#include "../hull/hull_topology.h"
#include "solid_shapes.h"

// An array over elements that somebody else owns. The name is invented.
template<class T> class hkArrayView : public hkArray<T> {
public:
    hkArrayView(const T* data, int numElements) : hkArray<T>(const_cast<T*>(data), numElements, numElements | NOT_OWNED) {}
};

// Triangles over some vertices. The shape of a triangle is made on demand.
// VIEW: part of hkSimpleMeshShape, to be joined with mesh_shape.h
class hkSimpleMeshShape : public hkShapeCollection {
public:
    struct Cinfo : public hkShapeCollection::Cinfo {
        Cinfo() { m_radius = 0.05f; } // 0x5125f0

        hkReal m_radius;
        hkArray<int> m_trianglesIndices;
        hkArray<hkVector4> m_trianglesVertices;
        hkArray<unsigned char> m_materialIndices;
    };
    // The numbers of the three vertices.
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
    };

    hkSimpleMeshShape();                                        // 0x509170
    explicit hkSimpleMeshShape(const Cinfo& cinfo);             // 0x508b30
    explicit hkSimpleMeshShape(const hkHullGeometry& geometry); // 0x508df0

    void getCinfo(Cinfo& cinfo) const;       // 0x508f10
    void addTriangle(int a, int b, int c);   // 0x5081c0

    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const; // 0x508220
    virtual hkShapeKey getFirstKey() const;
    virtual hkShapeKey getNextKey(hkShapeKey key) const;                                   // 0x5083b0
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeBuffer& buffer) const;     // 0x508760

    hkReal m_radius;                         // 0x0c
    hkArray<hkVector4> m_vertices;           // 0x10
    hkArray<Triangle> m_triangles;           // 0x1c
    hkArray<unsigned char> m_materialIndices; // 0x28
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_SIMPLE_MESH_SHAPE_H
