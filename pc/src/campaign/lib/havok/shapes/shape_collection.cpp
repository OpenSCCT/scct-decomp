// shape_collection.cpp -- hkShapeCollection, a shape made of numbered shapes
//
// The names of the functions are those of the library's own timer texts.
#include "../timer_stream.h"
#include "solid_shapes.h"

// Where a ray meets one of the shapes. A filter can leave shapes out.
hkBool hkShapeCollection::castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const
{
    HK_TIMER_BEGIN("hkShapeCollection::castRay");
    hkBool hit = false;
    if (input.m_shapeFilter == 0) {
        for (hkShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key)) {
            hkShapeBuffer buffer;
            const hkShape* shape = getChildShape(key, buffer);
            if (shape->castRay(input, output)) {
                hit = true;
                output.m_shapeKey = key;
            }
        }
    } else {
        for (hkShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key)) {
            if (input.m_shapeFilter->isCollisionEnabled(input, *this, key)) {
                hkShapeBuffer buffer;
                const hkShape* shape = getChildShape(key, buffer);
                if (shape->castRay(input, output)) {
                    hit = true;
                    output.m_shapeKey = key;
                }
            }
        }
    }
    HK_TIMER_END();
    return hit;
}

// The box around the boxes of the shapes.
void hkShapeCollection::getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const
{
    HK_TIMER_BEGIN("hkShapeCollection::getAabb");
    aabb.m_min.setZero();
    aabb.m_max.setZero();
    hkShapeKey key = getFirstKey();
    if (key != HK_INVALID_SHAPE_KEY) {
        hkShapeBuffer buffer;
        getChildShape(key, buffer)->getAabb(transform, tolerance, aabb);
        do {
            hkAabb child;
            getChildShape(key, buffer)->getAabb(transform, tolerance, child);
            aabb.m_min.setMin(aabb.m_min, child.m_min);
            aabb.m_max.setMax(aabb.m_max, child.m_max);
            key = getNextKey(key);
        } while (key != HK_INVALID_SHAPE_KEY);
    }
    HK_TIMER_END();
}

// How far the shapes reach in a direction.
hkReal hkShapeCollection::getMaximumProjection(const hkVector4& direction) const
{
    HK_TIMER_BEGIN("hkShapeCollection::getMaximumProjection");
    hkReal largest = -FLT_MAX;
    for (hkShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key)) {
        hkShapeBuffer buffer;
        const hkShape* shape = getChildShape(key, buffer);
        hkReal projection = shape->getMaximumProjection(direction);
        largest = hkMax(largest, projection);
    }
    HK_TIMER_END();
    return largest;
}

// Tells the collector where a ray meets the shapes. A filter can leave shapes out.
void hkShapeCollection::castRayWithCollector(const hkShapeRayCastInput& input, const hkCollisionBody& body,
                                             hkRayHitCollector& collector) const
{
    HK_TIMER_BEGIN("hkShapeCollection::castRay");
    if (input.m_shapeFilter == 0) {
        for (hkShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key)) {
            hkShapeBuffer buffer;
            const hkShape* shape = getChildShape(key, buffer);
            hkCollisionBody child;
            child.m_parent = &body;
            child.m_motion = body.m_motion;
            child.m_shape = shape;
            child.m_shapeKey = key;
            shape->castRayWithCollector(input, child, collector);
        }
    } else {
        for (hkShapeKey key = getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = getNextKey(key)) {
            if (input.m_shapeFilter->isCollisionEnabled(input, *this, key)) {
                hkShapeBuffer buffer;
                const hkShape* shape = getChildShape(key, buffer);
                hkCollisionBody child;
                child.m_parent = &body;
                child.m_motion = body.m_motion;
                child.m_shape = shape;
                child.m_shapeKey = key;
                shape->castRayWithCollector(input, child, collector);
            }
        }
    }
    HK_TIMER_END();
}
