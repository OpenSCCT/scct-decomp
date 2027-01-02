// convex_welder_shape.h -- hkConvexWelderShape, a shape around a convex one whose contacts are
// smoothed
//
// The class name comes from the library's class description. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_CONVEX_WELDER_SHAPE_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_CONVEX_WELDER_SHAPE_H

#include "shape_views.h"

class hkConvexWelderShape : public hkShape {
public:
    HK_COUNTED_ALLOCATION(HK_USE_SHAPE)

    struct Cinfo : public hkShape::Cinfo {
        Cinfo() {}

        const hkShape* m_childShape;
    };

    hkConvexWelderShape(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;        // 0x6fe020
    void updateFromCinfo(const Cinfo& cinfo); // 0x50f560

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const;

    const hkShape* m_childShape;
};

// The description of the class.
extern const hkClass hkConvexWelderShapeClass;

inline hkConvexWelderShape::hkConvexWelderShape(const Cinfo& cinfo) : hkShape(cinfo),
    m_childShape(cinfo.m_childShape)
{
    const_cast<hkShape*>(m_childShape)->addReference();
}

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_CONVEX_WELDER_SHAPE_H
