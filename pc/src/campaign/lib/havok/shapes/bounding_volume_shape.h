// bounding_volume_shape.h -- hkBvShape, a shape with a simpler one around it
//
// The class name comes from the library's class description. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_BOUNDING_VOLUME_SHAPE_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_BOUNDING_VOLUME_SHAPE_H

#include "shape_views.h"

class hkBvShape : public hkShape {
public:
    HK_SIZED_ALLOCATION(hkBvShape, HK_USE_SHAPE)

    struct Cinfo : public hkShape::Cinfo {
        const hkShape* m_boundingVolumeShape;
        const hkShape* m_childShape;
    };

    hkBvShape(const Cinfo& cinfo);
    virtual ~hkBvShape();

    void getCinfo(Cinfo& cinfo) const;        // 0x7009d0
    void updateFromCinfo(const Cinfo& cinfo); // 0x50f560

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const;

    const hkShape* m_boundingVolumeShape;
    const hkShape* m_childShape;
};

// The description of the class.
extern const hkClass hkBvShapeClass;

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_BOUNDING_VOLUME_SHAPE_H
