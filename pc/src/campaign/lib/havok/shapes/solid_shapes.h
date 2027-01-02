// solid_shapes.h -- the basic shapes of the Havok library with their construction records
//
// The class names and the members of the construction records are those of the library's class descriptions (0x1131b544
// to 0x1131b700). The names of the functions are invented, except castRay, getCinfo and updateFromCinfo.
//
// VIEW: full declarations of hkShapeRayCastInput, hkShape, hkShapeCollection, hkSphereRepShape, hkConvexShape, hkTriangleShape, hkBoxShape,
// hkConvexVerticesShape, hkCapsuleShape, hkSphereShape, hkTransformShape, hkListShape, hkBvTreeShape and
// hkMoppBvTreeShape, to be joined with shapes.h, shapes/shape_views.h and shapes/shape_descriptions.h.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_SOLID_SHAPES_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_SOLID_SHAPES_H

#include <float.h>
#include "../aabb.h"
#include "../cinfo_functions.h"
#include "../hk_array.h"
#include "../hk_inline_array.h"
#include "../hk_serializable.h"

class hkMotionState;
class hkRayShapeCollectionFilter;
struct hkMoppCode;

// The number of a shape in a collection.
typedef unsigned int hkShapeKey;
// The number of a vertex of a convex shape.
typedef unsigned short hkVertexId;

enum { HK_INVALID_SHAPE_KEY = -1 };

// A ray in the space of a shape.
struct hkShapeRayCastInput {
    hkVector4 m_from;
    hkVector4 m_to;
    unsigned int m_collisionFilterInfo;
    const hkRayShapeCollectionFilter* m_shapeFilter;
};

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
    hkCollisionBody(const hkCollisionBody* parent, const hkMotionState* motion)
    {
        m_parent = parent;
        m_motion = motion;
    }

    const class hkShape* m_shape;
    hkShapeKey m_shapeKey;
    const hkMotionState* m_motion;
    const hkCollisionBody* m_parent;
};

class hkShapeCollection;

// Says which shapes of a collection a ray can meet.
class hkRayShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& collection,
                                      hkShapeKey key) const = 0;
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

    // What getType returns.
    enum Type {
        TYPE_CONVEX = 1,
        TYPE_COLLECTION = 2,
        TYPE_BV_TREE = 3,
        TYPE_SPHERE = 4,
        TYPE_TRIANGLE = 5,
        TYPE_BOX = 6,
        TYPE_CAPSULE = 7,
        TYPE_CONVEX_VERTICES = 8,
        TYPE_LIST = 10,
        TYPE_MESH = 11,
        TYPE_MOPP = 19,
        TYPE_TRANSFORM = 21
    };

    hkShape() : m_userData(0) {}
    hkShape(const Cinfo& cinfo) : m_userData(cinfo.m_userData) {}

    void getCinfo(Cinfo& cinfo) const;        // 0x50f570
    void updateFromCinfo(const Cinfo& cinfo); // 0x50f560

    virtual int getType() const = 0;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const = 0;
    virtual hkReal getMaximumProjection(const hkVector4& direction) const; // 0x50f580
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const = 0;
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

    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkReal getMaximumProjection(const hkVector4& direction) const; // 0x5117c0
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const; // 0x5114b0
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const; // 0x511890
    virtual int getNumChildShapes() const;                                 // 0x511460
    virtual hkShapeKey getFirstKey() const = 0;
    virtual hkShapeKey getNextKey(hkShapeKey key) const = 0; // HK_INVALID_SHAPE_KEY after the last one
    virtual const hkShape* getChildShape(hkShapeKey key, hkShapeBuffer& buffer) const = 0;
    virtual unsigned int getFilterInfo(hkShapeKey key) const;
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
    struct Cinfo : public hkSphereRepShape::Cinfo {
        Cinfo(); // 0x511a10

        hkReal m_radius;
    };

    hkConvexShape(hkReal radius) : m_radius(radius) {}
    hkConvexShape(const Cinfo& cinfo) : hkSphereRepShape(cinfo), m_radius(cinfo.m_radius) {}

    void getCinfo(Cinfo& cinfo) const;

    virtual int getType() const;
    virtual hkReal getMaximumProjection(const hkVector4& direction) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const = 0;
    virtual void getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const = 0;
    virtual void getFirstVertex(hkVector4& vertex) const = 0;
    virtual int getNumVertices() const;

    hkReal m_radius;

    // 0x111cf3fc: the radius of a shape whose maker does not say one.
    static hkReal s_defaultRadius;
};

// The last number of a vertex tells which vertex it is; the exponent makes it a proper number.
inline void hkSetVertexId(hkVector4& vertex, int id)
{
    *reinterpret_cast<int*>(&vertex(3)) = id | 0x3f000000;
}

class hkTriangleShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
        Cinfo(); // 0x5123e0

        hkVector4 m_vertexA;
        hkVector4 m_vertexB;
        hkVector4 m_vertexC;
    };

    // The vertices come later.
    hkTriangleShape(hkReal radius) : hkConvexShape(radius) {}
    hkTriangleShape(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void getSpheresInfo(SpheresInfo& info) const;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const;
    virtual void getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const;
    virtual void getFirstVertex(hkVector4& vertex) const;
    virtual int getNumVertices() const;

    hkVector4& getVertex(int i) { return (&m_vertexA)[i]; }
    const hkVector4& getVertex(int i) const { return (&m_vertexA)[i]; }
    void setVertex(int i, const hkVector4& vertex) { (&m_vertexA)[i] = vertex; }

    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
    hkVector4 m_vertexC;
};

// A box around the origin.
class hkBoxShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
        Cinfo();

        hkVector4 m_halfExtents;
    };

    hkBoxShape(const hkVector4& halfExtents, hkReal radius);
    hkBoxShape(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;
    void setHalfExtents(const hkVector4& halfExtents);

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void getSpheresInfo(SpheresInfo& info) const;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const;
    virtual void getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const;
    virtual void getFirstVertex(hkVector4& vertex) const;

    // The last number is the smallest of the other three.
    hkVector4 m_halfExtents;
};

// Two points and a radius.
class hkCapsuleShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
        Cinfo();

        hkVector4 m_vertexA;
        hkVector4 m_vertexB;
    };

    hkCapsuleShape(const hkVector4& vertexA, const hkVector4& vertexB, hkReal radius);
    hkCapsuleShape(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void getSpheresInfo(SpheresInfo& info) const;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const;
    virtual void getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const;
    virtual void getFirstVertex(hkVector4& vertex) const;
    virtual int getNumVertices() const;

    const hkVector4& getVertex(int i) const { return (&m_vertexA)[i]; }

    // The last number of each is the radius.
    hkVector4 m_vertexA;
    hkVector4 m_vertexB;
};

class hkSphereShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
    };

    hkSphereShape(hkReal radius); // 0x50cce0
    hkSphereShape(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void getSpheresInfo(SpheresInfo& info) const;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const;
    virtual void getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const;
    virtual void getFirstVertex(hkVector4& vertex) const;
};

// A shape in another place.
class hkTransformShape : public hkShape {
public:
    struct Cinfo : public hkShape::Cinfo {
        Cinfo();

        hkShape* m_childShape;
        hkTransform m_transform;
    };

    hkTransformShape(const hkShape* childShape);
    hkTransformShape(const Cinfo& cinfo);
    virtual ~hkTransformShape();

    void getCinfo(Cinfo& cinfo) const;

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkReal getMaximumProjection(const hkVector4& direction) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const;

    const hkShape* m_childShape;
    hkTransform m_transform;
};

// A tree of boxes over the shapes of a collection.
class hkBvTreeShape : public hkShape {
public:
    struct Cinfo : public hkShape::Cinfo {
        Cinfo(); // 0x50f5d0

        const hkShapeCollection* m_shapeCollection;
    };

    hkBvTreeShape(const hkShapeCollection* collection) : m_collection(collection)
    {
        const_cast<hkShapeCollection*>(m_collection)->addReference();
    }
    hkBvTreeShape(const Cinfo& cinfo) : hkShape(cinfo), m_collection(cinfo.m_shapeCollection)
    {
        const_cast<hkShapeCollection*>(m_collection)->addReference();
    }
    virtual ~hkBvTreeShape() { const_cast<hkShapeCollection*>(m_collection)->removeReference(); }

    void getCinfo(Cinfo& cinfo) const; // 0x50df00

    // The numbers of the shapes whose boxes meet something else. The names are invented.
    virtual void getKeysNearSphere(const hkVector4& sphere, hkArray<hkShapeKey>& keys) const = 0;
    virtual void getKeysInObb(const hkTransform& transform, const hkVector4& halfExtents, hkReal tolerance,
                              hkArray<hkShapeKey>& keys) const = 0;
    virtual void getKeysInBox(const hkAabb& box, hkArray<hkShapeKey>& keys) const = 0;

    const hkShapeCollection* m_collection;
};

// Points with the same distance in bytes from one to the next. Invented name.
struct hkStridedPoints {
    const hkReal* m_points;
    int m_numPoints;
    int m_stride;
};

// The smallest convex shape around some points.
class hkConvexVerticesShape : public hkConvexShape {
public:
    struct Cinfo : public hkConvexShape::Cinfo {
        hkArray<hkVector4> m_vertices;
        hkArray<hkVector4> m_planeEquations;
    };

    // Four vertices, one in each column. Invented name.
    struct FourVertices {
        hkVector4 m_x;
        hkVector4 m_y;
        hkVector4 m_z;
    };

    hkConvexVerticesShape(hkStridedPoints points, const hkArray<hkVector4>& planeEquations);
    hkConvexVerticesShape(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;
    // The distance of the vertices is in bytes.
    void setVertices(const hkReal* vertices, int stride, int numVertices);

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void getSpheresInfo(SpheresInfo& info) const;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const;
    virtual void getSupportingVertex(const hkVector4& direction, hkVector4& vertex) const;
    virtual void getVertices(const hkVertexId* ids, int numIds, hkVector4* vertices) const;
    virtual void getFirstVertex(hkVector4& vertex) const;

    hkVector4 m_aabbHalfExtents;
    hkVector4 m_aabbCenter;
    hkInlineArray<FourVertices, 3> m_rotatedVertices;
    int m_numVertices;
    hkArray<hkVector4> m_planeEquations;
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_SOLID_SHAPES_H
