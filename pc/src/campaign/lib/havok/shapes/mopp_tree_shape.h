// mopp_tree_shape.h -- hkMoppBvTreeShape, a tree of boxes over the shapes of a collection
#ifndef CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_TREE_SHAPE_H
#define CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_TREE_SHAPE_H

#include "../mopp_code.h"
#include "solid_shapes.h"

// The tree is the program of a small machine.
// VIEW: part of hkMoppBvTreeShape, to be joined with bounding_volume_shape.h
class hkMoppBvTreeShape : public hkBvTreeShape {
public:
    struct Cinfo : public hkBvTreeShape::Cinfo {
        hkMoppCode* m_code;
    };

    hkMoppBvTreeShape(const hkShapeCollection* collection, hkMoppCode* code); // 0x507930
    explicit hkMoppBvTreeShape(const Cinfo& cinfo);                           // 0x5079c0
    virtual ~hkMoppBvTreeShape();                                             // 0x507710

    void getCinfo(Cinfo& cinfo) const; // 0x5075d0

    virtual const hkClass* getClass() const;
    virtual int getType() const;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const;
    virtual hkBool castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const; // 0x507770
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                      hkRayHitCollector& collector) const; // 0x5077b0
    virtual void getKeysNearSphere(const hkVector4& sphere, hkArray<hkShapeKey>& keys) const; // 0x507610
    virtual void getKeysInObb(const hkTransform& transform, const hkVector4& halfExtents, hkReal tolerance,
                              hkArray<hkShapeKey>& keys) const;                 // 0x507640
    virtual void getKeysInBox(const hkAabb& box, hkArray<hkShapeKey>& keys) const; // 0x507670

    hkMoppCode* m_code; // 0x10
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPES_MOPP_TREE_SHAPE_H
