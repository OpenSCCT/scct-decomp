// shapes.h -- the shapes of the Havok library
//
// The class names and the names of the members are those of the library's own class descriptions.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_H

#include "hk_math.h"
#include "hk_serializable.h"
#include "hk_array.h"

struct hkAabb;

// The type names getType and castRay follow the texts of the library. The other names of functions are invented.
class hkShape : public hkSerializable {
public:
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& box) const = 0;
    virtual hkReal unk_1c(const void* argument) const;
    virtual hkBool castRay(const void* input, void* output) const = 0;
    virtual void castRayWithCollector(const void* input, const void* body, void* collector) const = 0;

    int m_userData;
};

// A place for a shape that a collection makes on demand.
struct __declspec(align(16)) hkShapeBuffer {
    char m_data[256];
};

// A shape made of numbered shapes.
class hkShapeCollection : public hkShape {
public:
    virtual int getNumChildShapes() const;
    virtual int getFirstKey() const = 0;
    virtual int getNextKey(int key) const = 0; // -1 after the last one
    virtual const hkShape* getChildShape(int key, hkShapeBuffer& buffer) const = 0;
    virtual int getFilterInfo(int key) const;
};

// A collection that holds its shapes.
class hkListShape : public hkShapeCollection {
public:
    struct Child {
        const hkShape* m_shape;
        int m_filterInfo;
    };

    hkArray<Child> m_children;
};

// A shape in another place.
class hkTransformShape : public hkShape {
public:
    const hkShape* m_childShape;
    hkTransform m_transform;
};

// A shape in a simpler shape around it.
class hkBvShape : public hkShape {
public:
    const hkShape* m_boundingShape;
    const hkShape* m_childShape;
};

// A tree of boxes over the shapes of a collection.
class hkBvTreeShape : public hkShape {
public:
    const hkShapeCollection* m_collection;
};

// The same with the tree in the library's own code.
class hkMoppBvTreeShape : public hkBvTreeShape {
public:
    const struct hkMoppCode* m_code;
};

// A shape that can give spheres in its place.
class hkSphereRepShape : public hkShape {
public:
    struct SpheresInfo {
        int m_numSpheres;
        hkBool m_useBuffer;
        const hkVector4* m_spheres;
    };

    virtual void getSpheresInfo(SpheresInfo& info) const = 0;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const = 0;
};

// A convex shape with a rounded surface.
class hkConvexShape : public hkSphereRepShape {
public:
    // The names of these four are invented.
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const = 0;
    virtual void getVertices(const int* ids, int numIds, hkVector4* vertices) const = 0;
    virtual void getFirstVertex(hkVector4& vertex) const = 0;
    virtual int getNumVertices() const = 0;

    hkReal m_radius;
};

class hkSphereShape : public hkConvexShape {
public:
    hkSphereShape(hkReal radius); // 0x50cce0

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
};

// Two points and a radius.
class hkCapsuleShape : public hkConvexShape {
public:
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
};

// A box around the origin.
class hkBoxShape : public hkConvexShape {
public:
    hkVector4 m_halfExtents;
};

// A tree of shapes whose inner edges are smoothed.
class hkConvexWelderShape : public hkShape {
public:
    const hkShape* m_compoundShape;
};

// A bundle of rays.
class hkMultiRayShape : public hkShape {
public:
    struct Ray {
        hkVector4 m_start;
        hkVector4 m_end;
    };

    hkReal m_rayPenetrationDistance;
    hkArray<Ray> m_rays;
};

// Spheres; the radius is the last number of each.
class hkMultiSphereShape : public hkSphereRepShape {
public:
    int m_numSpheres;
    hkVector4 m_spheres[8];
};

class hkTriangleShape : public hkConvexShape {
public:
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
    hkVector4 m_vertexC;
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_H
