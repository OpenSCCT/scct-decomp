// shapes.h -- the shapes of the Havok library
//
// The class names and the names of the members are those of the library's own class descriptions.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_H

#include "hk_math.h"
#include "hk_serializable.h"
#include "hk_inline_array.h"

class hkCollisionBody;
class hkCollisionInput;
struct hkMoppCode;
struct hkAabb;

// The type names getType and castRay follow the texts of the library. The other names of functions are invented.
class hkShape : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_SHAPE)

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

    hkListShape(const hkShape* const* shapes, int numShapes); // 0x50dd90

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const void* input, void* output) const;
    virtual void castRayWithCollector(const void* input, const void* body, void* collector) const;
    virtual int getNumChildShapes() const;
    virtual int getFirstKey() const;
    virtual int getNextKey(int key) const;
    virtual const hkShape* getChildShape(int key, hkShapeBuffer& buffer) const;
    virtual int getFilterInfo(int key) const;

    hkInlineArray<Child, 4> m_children;
};

// A shape in another place.
class hkTransformShape : public hkShape {
public:
    HK_SIZED_ALLOCATION(hkTransformShape, HK_USE_SHAPE)

    hkTransformShape(const hkShape* childShape); // 0x50d300

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const void* input, void* output) const;
    virtual void castRayWithCollector(const void* input, const void* body, void* collector) const;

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
    virtual void unk_28() const = 0;
    virtual void unk_2c() const = 0;
    // The numbers of the shapes whose boxes meet a box. The name is invented.
    virtual void getKeysInBox(const hkAabb& box, hkArray<unsigned int>& keys) const = 0;

    const hkShapeCollection* m_collection;
};

// The same with the tree in the library's own code.
class hkMoppBvTreeShape : public hkBvTreeShape {
public:
    hkMoppBvTreeShape(const hkShapeCollection* collection, const hkMoppCode* code); // 0x507930

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const void* input, void* output) const;
    virtual void castRayWithCollector(const void* input, const void* body, void* collector) const;
    virtual void unk_28() const;
    virtual void unk_2c() const;
    virtual void getKeysInBox(const hkAabb& box, hkArray<unsigned int>& keys) const;

    const hkMoppCode* m_code;
};

// A shape without contacts that is told what touches it. The names of its functions are invented.
class hkPhantomCallbackShape : public hkShape {
public:
    virtual void bodyEntered(const hkCollisionBody* body, const hkCollisionBody* other,
                             const hkCollisionInput& input) const = 0;
    virtual void bodyLeft(const hkCollisionBody* body, const hkCollisionBody* other) const = 0;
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

    // 0x111cf3fc: the radius of a shape whose maker does not say one.
    static hkReal s_defaultRadius;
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
    // What the shape is made of.
    struct Data {
        Data(); // 0x53c1a0

        void* unk_00;
        hkReal m_radius;
        hkVector4 m_vertexA;
        hkVector4 m_vertexB;
    };

    hkCapsuleShape(const hkVector4& a, const hkVector4& b, hkReal radius); // 0x50c380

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

    void getData(Data& data) const; // 0x50bb10
    void setData(const Data& data); // 0x50bb60

    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
};

// 0x1131b6d8: the description of the class.
extern const hkClass hkCapsuleShapeClass;

// A box around the origin.
class hkBoxShape : public hkConvexShape {
public:
    hkBoxShape(const hkVector4& halfExtents, hkReal radius); // 0x509e40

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

    hkVector4 m_halfExtents;
};

// A tree of shapes whose inner edges are smoothed.
class hkConvexWelderShape : public hkShape {
public:
    const hkShape* m_compoundShape;
};

// A convex shape along a way. The name of the member is invented.
class hkConvexSweepShape : public hkConvexShape {
public:
    hkVector4 unk_10;
    hkVector4 unk_20;
    const hkShape* m_childShape;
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
