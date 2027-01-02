// group_filter.cpp -- the filter that lets groups of bodies collide or not
//
// The names of the functions are invented.
#include "aabb_phantom.h"
#include "cinfo_functions.h"
#include "collidable.h"
#include "collision_filters.h"
#include "shape_ray_cast_input.h"
#include "shapes.h"
#include "text_string.h"

// No group collides with another at first.
static const unsigned int noCollisions[32] = {0};

// Constructor.
hkGroupCollisionFilter::Cinfo::Cinfo()
{
    m_noGroupCollisionEnabled = true;
    hkString::copyMemory(m_collisionGroups, noCollisions, sizeof(m_collisionGroups));
}

template struct hkCinfoFunctionsOf<hkGroupCollisionFilter>;

// Takes the values of a construction record.
void hkGroupCollisionFilter::updateFromCinfo(const Cinfo& cinfo)
{
    m_noGroupCollisionEnabled = cinfo.m_noGroupCollisionEnabled;
    for (int i = 0; i < 32; i++) {
        m_collisionGroups[i] = cinfo.m_collisionGroups[i];
    }
}

// Fills a construction record.
void hkGroupCollisionFilter::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_noGroupCollisionEnabled = m_noGroupCollisionEnabled;
    for (int i = 0; i < 32; i++) {
        cinfo.m_collisionGroups[i] = m_collisionGroups[i];
    }
}

// Whether any of the groups on one side collides with any on the other.
hkBool hkGroupCollisionFilter::isGroupCollisionEnabled(unsigned int groupsA,
    unsigned int groupsB) const
{
    if (groupsA && groupsB) {
        unsigned int enabled = 0;
        int i;
        if (groupsA & 0xff) {
            for (i = 0; i < 8; i++) {
                enabled |= groupsA & (1 << i) ? m_collisionGroups[i] : 0;
            }
        }
        if (groupsA & 0xff00) {
            for (i = 8; i < 16; i++) {
                enabled |= groupsA & (1 << i) ? m_collisionGroups[i] : 0;
            }
        }
        if (groupsA & 0xff0000) {
            for (i = 16; i < 24; i++) {
                enabled |= groupsA & (1 << i) ? m_collisionGroups[i] : 0;
            }
        }
        if (groupsA & 0xff000000) {
            for (i = 24; i < 32; i++) {
                enabled |= groupsA & (1 << i) ? m_collisionGroups[i] : 0;
            }
        }
        return (enabled & groupsB) != 0;
    }
    return m_noGroupCollisionEnabled;
}

// Whether two bodies may collide.
hkBool hkGroupCollisionFilter::isCollisionEnabled(const hkCollidable& a,
    const hkCollidable& b) const
{
    return isGroupCollisionEnabled(a.m_collisionFilterInfo, b.m_collisionFilterInfo);
}

// Whether a body may collide with one shape of a collection.
hkBool hkGroupCollisionFilter::isCollisionEnabled(const hkCollisionInput& input,
    const hkCollisionBody& a,
                                                  const hkCollisionBody& b,
                                                      const hkShapeCollection& collection,
                                                  int key) const
{
    unsigned int shapeInfo = collection.getFilterInfo(key);
    const hkCollisionBody* root = &a;
    while (root->m_parent) {
        root = root->m_parent;
    }
    return isGroupCollisionEnabled(static_cast<const hkCollidable*>(root)->m_collisionFilterInfo,
        shapeInfo);
}

// Whether a ray may meet one shape of a collection.
hkBool hkGroupCollisionFilter::isCollisionEnabled(const hkShapeRayCastInput& input,
                                                  const hkShapeCollection& collection,
                                                      int key) const
{
    return isGroupCollisionEnabled(input.m_collisionFilterInfo, collection.getFilterInfo(key));
}

// Whether a ray may meet a body.
hkBool hkGroupCollisionFilter::isCollisionEnabled(const hkRayCastInput& input,
                                                  const hkCollidable& collidable) const
{
    return isGroupCollisionEnabled(input.m_collisionFilterInfo, collidable.m_collisionFilterInfo);
}

// Lets all groups of the one side collide with those of the other. Without a group on either side,
// bodies outside all groups collide.
void hkGroupCollisionFilter::enableCollisionGroups(unsigned int groupsA, unsigned int groupsB)
{
    if (!groupsA && !groupsB) {
        m_noGroupCollisionEnabled = true;
        return;
    }
    for (int i = 0; i < 32; i++) {
        unsigned int group = 1 << i;
        if (groupsA & group) {
            m_collisionGroups[i] |= groupsB;
        }
        if (groupsB & group) {
            m_collisionGroups[i] |= groupsA;
        }
    }
}

// Keeps all groups of the one side from those of the other. Without a group on either side, bodies
// outside all groups do not collide.
void hkGroupCollisionFilter::disableCollisionGroups(unsigned int groupsA, unsigned int groupsB)
{
    if (!groupsA && !groupsB) {
        m_noGroupCollisionEnabled = false;
        return;
    }
    for (int i = 0; i < 32; i++) {
        unsigned int group = 1 << i;
        if (groupsA & group) {
            m_collisionGroups[i] &= ~groupsB;
        }
        if (groupsB & group) {
            m_collisionGroups[i] &= ~groupsA;
        }
    }
}

// Constructor.
hkGroupCollisionFilter::hkGroupCollisionFilter(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}

// Constructor.
hkGroupCollisionFilter::hkGroupCollisionFilter()
{
    for (int i = 0; i < 32; i++) {
        m_collisionGroups[i] = 0;
    }
    m_noGroupCollisionEnabled = true;
}
