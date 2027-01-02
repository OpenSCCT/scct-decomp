// system_group_filter.cpp -- hkGroupFilter, which decides by the numbers that two bodies carry
//
// The names of the functions are invented.
#include "system_group_filter.h"
#include "aabb_phantom.h"
#include "collidable.h"
#include "collision_dispatcher.h"
#include "shape_ray_cast_input.h"
#include "shapes.h"

// Whether a ray may meet one shape of a collection.
hkBool hkGroupFilter::isCollisionEnabled(const hkShapeRayCastInput& input,
    const hkShapeCollection& collection, int key) const
{
    unsigned int shapeInfo = collection.getFilterInfo(key);
    return isInfoEnabled(input.m_collisionFilterInfo, shapeInfo);
}

// Lets two layers collide.
void hkGroupFilter::enableLayers(int layerA, int layerB)
{
    m_collisionLookupTable[layerA] |= 1 << layerB;
    m_collisionLookupTable[layerB] |= 1 << layerA;
}

// Whether two bodies may collide.
hkBool hkGroupFilter::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const
{
    return isInfoEnabled(a.m_collisionFilterInfo, b.m_collisionFilterInfo);
}

// Whether a shape of a type also counts as one of another type.
static inline hkBool isAlsoType(const hkCollisionDispatcher* dispatcher, int type, int otherType)
{
    return (dispatcher->unk_10c[type] & (1 << otherType)) != 0;
}

// The number of a body that may be a shape of a collection itself.
static __forceinline unsigned int getFilterInfo(const hkCollisionInput& input, const hkCollisionBody& body)
{
    if (body.m_shapeKey == -1) {
        const hkCollisionBody* root = &body;
        while (root->m_parent) {
            root = root->m_parent;
        }
        return static_cast<const hkCollidable*>(root)->m_collisionFilterInfo;
    }
    const hkCollisionBody* parent = body.m_parent;
    do {
        if (isAlsoType(input.m_dispatcher, parent->m_shape->getType(), HK_SHAPE_COLLECTION)) {
            const hkShapeCollection* collection = static_cast<const hkShapeCollection*>(parent->m_shape);
            int shapeKey = body.m_shapeKey;
            return collection->getFilterInfo(shapeKey);
        }
        parent = parent->m_parent;
    } while (parent);
    return 0;
}

// Whether a body may collide with one shape of a collection.
hkBool hkGroupFilter::isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
    const hkCollisionBody& b, const hkShapeCollection& collection, int key) const
{
    unsigned int shapeInfo = collection.getFilterInfo(key);
    return isInfoEnabled(::getFilterInfo(input, a), shapeInfo);
}

// Whether a ray may meet a body.
hkBool hkGroupFilter::isCollisionEnabled(const hkRayCastInput& input, const hkCollidable& collidable) const
{
    return isInfoEnabled(input.m_collisionFilterInfo, collidable.m_collisionFilterInfo);
}

// Takes the values of a construction record.
hkGroupFilter::hkGroupFilter(const Cinfo& cinfo)
{
    for (int i = 0; i < 32; i++) {
        m_collisionLookupTable[i] = cinfo.m_collisionLookupTable[i];
    }
    m_nextFreeSystemGroup = cinfo.m_nextFreeSystemGroup;
}

// At first every layer collides with every other.
hkGroupFilter::hkGroupFilter()
{
    for (int i = 0; i < 32; i++) {
        m_collisionLookupTable[i] = 0xffffffff;
    }
    m_nextFreeSystemGroup = 0;
}
