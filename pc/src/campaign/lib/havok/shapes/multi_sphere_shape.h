// multi_sphere_shape.h -- hkMultiSphereShape, up to eight spheres that move as one shape
//
// The class name and the member of the construction record come from the library's class
// description (0x1131b55c). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_MULTI_SPHERE_SHAPE_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_MULTI_SPHERE_SHAPE_H

#include "shape_views.h"

class hkMultiSphereShape : public hkSphereRepShape {
public:
    HK_SIZED_ALLOCATION(hkMultiSphereShape, HK_USE_SHAPE)

    enum { MAX_SPHERES = 8 };

    struct Cinfo : public hkSphereRepShape::Cinfo {
        hkArray<hkVector4> m_spheres;
    };

    hkMultiSphereShape(const hkVector4* spheres, int numSpheres);
    hkMultiSphereShape(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;        // 0x6ff590
    void updateFromCinfo(const Cinfo& cinfo); // 0x50f560

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const;
    virtual void getSpheresInfo(SpheresInfo& info) const;
    virtual const hkVector4* getSpheres(hkVector4* buffer) const;

    int m_numSpheres;
    hkVector4 m_spheres[MAX_SPHERES]; // the radius is the last number
};

// The description of the class.
extern const hkClass hkMultiSphereShapeClass;

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_MULTI_SPHERE_SHAPE_H
