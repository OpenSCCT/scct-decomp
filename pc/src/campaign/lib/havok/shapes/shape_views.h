// shape_views.h -- the shapes of the Havok library with their construction records
//
// The class names, the members of the construction records and hkShape::castRay are names of the
// library itself (class descriptions at 0x1131b514 to 0x1131b654, timer texts). The other names are
// invented.
//
// VIEW: full declarations of hkShape, hkShapeCollection, hkSphereRepShape, hkConvexShape and
// hkTriangleShape, to be joined with shapes.h.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_SHAPE_VIEWS_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_SHAPE_VIEWS_H

#include <float.h>
#include "../aabb.h"
#include "../cinfo_functions.h"
#include "../hk_array.h"
#include "../hk_serializable.h"
#include "../shape_ray_cast_input.h"

class hkMotionState;

// An address some bytes behind another one.
inline const void* hkAddByteOffset(const void* base, int numBytes)
{
    return static_cast<const char*>(base) + numBytes;
}

// VIEW: hkVector4::setMul(hkReal) that reaches the numbers by index, to be joined with hk_math.h.
// The bytes tell the two apart: numbers that were just set are read back from memory.
__forceinline void hkScaleByIndex(hkVector4& vector, hkReal scale)
{
    vector(0) *= scale;
    vector(1) *= scale;
    vector(2) *= scale;
    vector(3) *= scale;
}

// VIEW: hkVector4::setTransformed that reaches the last number by index, to be joined with
// hk_math.h.
__forceinline void hkTransformPoint(hkVector4& p, const hkTransform& t, const hkVector4& point)
{
    hkReal x = point.x;
    hkReal y = point.y;
    hkReal z = point.z;
    p.x = x * t.m_rotation.m_column0.x + y * t.m_rotation.m_column1.x +
          z * t.m_rotation.m_column2.x + t.m_translation.x;
    p.y = x * t.m_rotation.m_column0.y + y * t.m_rotation.m_column1.y +
          z * t.m_rotation.m_column2.y + t.m_translation.y;
    p.z = x * t.m_rotation.m_column0.z + y * t.m_rotation.m_column1.z +
          z * t.m_rotation.m_column2.z + t.m_translation.z;
    p(3) = 0.0f;
}

// Moves points into the space of a transform, one after the other.
__forceinline void hkTransformPoints(const hkTransform& transform, const hkVector4* from,
                                     int numPoints, hkVector4* to)
{
    for (int i = numPoints - 1; i >= 0; i--) {
        hkVector4* point = to;
        hkTransformPoint(*point, transform, *from);
        to++;
        from++;
    }
}

// VIEW: hkInlineArray with a size from the start, to be joined with hk_inline_array.h.
template<class T, int NUM_ELEMENTS> class hkElementsInside : public hkArray<T> {
public:
    hkElementsInside() : hkArray<T>(m_storage, 0, NUM_ELEMENTS | NOT_OWNED) {}
    // Elements that the caller fills in.
    explicit hkElementsInside(int numElements) : hkArray<T>(m_storage, numElements, NUM_ELEMENTS |
                                                            NOT_OWNED) {}

    __forceinline ~hkElementsInside() {}

    T m_storage[NUM_ELEMENTS];
};

// The number of a shape in a collection.
typedef unsigned int hkShapeKey;

// Where a ray meets a shape.
struct hkShapeRayCastOutput {
    hkVector4 m_normal;
    hkShapeKey m_shapeKey;
    hkReal m_hitFraction;
};

// A shape in the world.
class hkCollisionBody {
public:
    hkCollisionBody() {}
    // Another shape of a body.
    hkCollisionBody(const hkMotionState* motion, const hkCollisionBody* parent) : m_motion(motion),
        m_parent(parent) {}
    // Takes a shape that stands for that of the parent, with the same number.
    void setShape(const class hkShape* shape)
    {
        m_shapeKey = m_parent->m_shapeKey;
        m_shape = shape;
    }

    const class hkShape* m_shape;
    hkShapeKey m_shapeKey;
    const hkMotionState* m_motion;
    const hkCollisionBody* m_parent;
};

// How a body lies in the world.
class hkMotionState {
public:
    hkVector4 m_centerBefore;
    hkVector4 m_centerAfter;
    hkTransform m_transform;
};

// Takes the hits of a ray.
class hkRayHitCollector {
public:
    virtual void addRayHit(const hkCollisionBody& body, const hkShapeRayCastOutput& hit) = 0;

    // A hit farther along the ray is of no use.
    hkReal m_earlyOutHitFraction;
};

class hkShape : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_SHAPE)

    struct Cinfo {
        Cinfo(); // 0x510d90

        int m_userData;
    };

    enum Type {
        TYPE_MULTI_SPHERE = 9,
        TYPE_MESH = 11,
        TYPE_MULTI_RAY = 12,
        TYPE_HEIGHT_FIELD = 13,
        TYPE_BV = 17,
        TYPE_PLANE = 18,
        TYPE_CONVEX_WELDER = 20
    };

    hkShape() : m_userData(0) {}
    hkShape(const Cinfo& cinfo) : m_userData(cinfo.m_userData) {}

    void getCinfo(Cinfo& cinfo) const;          // 0x50f570
    void updateFromCinfo(const Cinfo& cinfo);   // 0x50f560

    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const = 0;
    virtual hkReal getMaximumProjection(const hkVector4& direction) const; // 0x50f580
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const =
        0;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const = 0;

    int m_userData;
};

// A place for a shape that a collection makes on demand.
struct __declspec(align(16)) hkShapeBuffer {
    char m_data[256];
};

// A shape made of numbered shapes.
class hkShapeCollection : public hkShape {
public:
    struct Cinfo : public hkShape::Cinfo {
        Cinfo(); // 0x5119d0
    };

    hkShapeCollection() {}
    hkShapeCollection(const Cinfo& cinfo) : hkShape(cinfo) {}

    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const = 0;
    virtual hkReal getMaximumProjection(const hkVector4& direction) const; // 0x5117c0
    // 0x5114b0
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const; // 0x511890
    virtual int getNumChildShapes() const;                                 // 0x511460
    virtual hkShapeKey getFirstKey() const = 0;
    virtual hkShapeKey getNextKey(hkShapeKey key) const = 0; // -1 after the last one
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeBuffer& buffer) const = 0;
    virtual int getFilterInfo(hkShapeKey key) const = 0;
};

// A shape that can give spheres in its place.
class hkSphereRepShape : public hkShape {
public:
    struct Cinfo : public hkShape::Cinfo {
        Cinfo(); // 0x5119f0
    };

    struct SpheresInfo {
        int m_numSpheres;
        hkBool m_useBuffer;
        int m_bufferElementSize;
    };

    hkSphereRepShape() {}
    hkSphereRepShape(const Cinfo& cinfo) : hkShape(cinfo) {}

    virtual void getSpheresInfo(SpheresInfo& info) const = 0;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const = 0;
};

// A convex shape with a rounded surface.
class hkConvexShape : public hkSphereRepShape {
public:
    hkConvexShape(hkReal radius) : m_radius(radius) {}

    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const = 0;
    virtual void getVertices(const int* ids, int numIds, hkVector4* vertices) const = 0;
    virtual void getFirstVertex(hkVector4& vertex) const = 0;
    virtual int getNumVertices() const = 0;

    hkReal m_radius;
};

class hkTriangleShape : public hkConvexShape {
public:
    // The vertices come later.
    hkTriangleShape(hkReal radius) : hkConvexShape(radius) {}

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const;
    virtual void getSpheresInfo(SpheresInfo& info) const;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const;
    virtual void getVertices(const int* ids, int numIds, hkVector4* vertices) const;
    virtual void getFirstVertex(hkVector4& vertex) const;
    virtual int getNumVertices() const;

    hkVector4& getVertex(int i) { return (&m_vertexA)[i]; }

    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
    hkVector4 m_vertexC;
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_SHAPE_VIEWS_H
