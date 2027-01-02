// multi_ray_shape.h -- hkMultiRayShape, rays that act as a shape
//
// The class name and the members of the construction record come from the library's class
// description. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_MULTI_RAY_SHAPE_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_MULTI_RAY_SHAPE_H

#include "shape_views.h"

class hkMultiRayShape : public hkShape {
public:
    HK_SIZED_ALLOCATION(hkMultiRayShape, HK_USE_SHAPE)

    struct Ray {
        hkVector4 m_start; // the length of the ray is the last number
        hkVector4 m_end;
    };

    struct Cinfo : public hkShape::Cinfo {
        hkArray<hkVector4> m_rays; // the start and the end of each ray
    };

    hkMultiRayShape(const Ray* rays, int numRays);
    hkMultiRayShape(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;        // 0x6fff90
    void updateFromCinfo(const Cinfo& cinfo); // 0x50f560

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const;

    hkReal m_rayPenetrationDistance;
    hkInplaceArray<Ray, 4> m_rays;
};

// The description of the class.
extern const hkClass hkMultiRayShapeClass;

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_MULTI_RAY_SHAPE_H
