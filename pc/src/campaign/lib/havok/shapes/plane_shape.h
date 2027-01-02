// plane_shape.h -- hkHeightFieldShape and hkPlaneShape, the part of a plane that lies in a box
//
// The class names come from the library's class descriptions. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_PLANE_SHAPE_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_PLANE_SHAPE_H

#include "shape_views.h"

// Spheres whose distance from a surface is wanted.
struct hkSphereList {
    const hkVector4* m_spheres;
    int m_numSpheres;
};

// A sphere that moves along a ray.
struct hkSphereCastInput : public hkShapeRayCastInput {
    hkReal m_radius;
    hkReal m_maximumFraction;
};

// A surface that can tell how deep a sphere lies below it.
class hkHeightFieldShape : public hkShape {
public:
    struct Cinfo : public hkShape::Cinfo {
    };

    hkHeightFieldShape();
    hkHeightFieldShape(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void collideSpheres(const hkSphereList& spheres, hkVector4* planes) const = 0;
    virtual void castSphere(const hkSphereCastInput& input, const hkCollisionBody& body,
                            hkRayHitCollector& collector) const = 0;
};

class hkPlaneShape : public hkHeightFieldShape {
public:
    HK_SIZED_ALLOCATION(hkPlaneShape, HK_USE_SHAPE)

    struct Cinfo : public hkHeightFieldShape::Cinfo {
        hkVector4 m_plane;
        hkVector4 m_aabbHalfExtents;
        hkVector4 m_aabbCenter;
    };

    hkPlaneShape(const hkVector4& plane, const hkAabb& aabb);
    hkPlaneShape(const hkVector4& normal, const hkVector4& center, const hkVector4& halfExtents);
    hkPlaneShape(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo); // 0x50f560

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const;
    virtual void collideSpheres(const hkSphereList& spheres, hkVector4* planes) const;
    virtual void castSphere(const hkSphereCastInput& input, const hkCollisionBody& body,
                            hkRayHitCollector& collector) const;

    // The distance of a point from the plane.
    hkReal getDistance(const hkVector4& point) const { return m_plane.dot3(point) + m_plane.w; }
    // Whether a point with this offset from the middle of the box lies in the box. Drops the signs
    // of the offset.
    __forceinline hkBool isInside(hkVector4& offset) const
    {
        offset.setAbs(offset);
        bool insideX = offset.x <= m_aabbHalfExtents.x;
        bool insideY = offset.y <= m_aabbHalfExtents.y;
        bool insideZ = offset.z <= m_aabbHalfExtents.z;
        bool insideW = offset.w <= m_aabbHalfExtents.w;
        return (((insideX * -8) | (insideY * 4) | (insideZ * 2) | insideW) & 0xe) == 0xe;
    }

    hkVector4 m_plane;
    hkVector4 m_aabbCenter;
    hkVector4 m_aabbHalfExtents;
};

// The box around a turned box (0x50adf0). The name is invented.
void hkCalcBoxAabb(const hkTransform& transform, const hkVector4& halfExtents,
                   const hkVector4& center, hkReal tolerance,
                   hkAabb& aabb);

// The descriptions of the classes.
extern const hkClass hkHeightFieldShapeClass;
extern const hkClass hkPlaneShapeClass;

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_PLANE_SHAPE_H
