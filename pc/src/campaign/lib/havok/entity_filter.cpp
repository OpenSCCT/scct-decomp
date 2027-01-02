// entity_filter.cpp -- the filter that takes single bodies out of all collisions
//
// The names of the functions are invented.
#include "cinfo_functions.h"
#include "collidable.h"
#include "collision_filters.h"
#include "rigid_body.h"

// Constructor.
hkDisableEntityCollisionFilter::Cinfo::Cinfo()
{
}

template struct hkCinfoFunctionsOf<hkDisableEntityCollisionFilter>;

// The filter keeps no single shapes apart.
hkBool hkDisableEntityCollisionFilter::isCollisionEnabled(const hkCollisionInput& input,
                                                          const hkCollisionBody& a,
                                                              const hkCollisionBody& b,
                                                          const hkShapeCollection& collection,
                                                              int key) const
{
    return true;
}

// The filter keeps no ray from a shape.
hkBool hkDisableEntityCollisionFilter::isCollisionEnabled(const hkShapeRayCastInput& input,
                                                          const hkShapeCollection& collection,
                                                              int key) const
{
    return true;
}

// The filter keeps no ray from a body.
hkBool hkDisableEntityCollisionFilter::isCollisionEnabled(const hkRayCastInput& input,
                                                          const hkCollidable& collidable) const
{
    return true;
}

// Nothing to do: the body has left the world before.
void hkDisableEntityCollisionFilter::entityDeleted(hkEntity* entity)
{
}

// Whether neither of the two is one of the list.
hkBool hkDisableEntityCollisionFilter::isCollisionEnabled(const hkCollidable& a,
    const hkCollidable& b) const
{
    for (int i = 0; i < m_disabledEntities.getSize(); i++) {
        const hkCollidable* collidable = m_disabledEntities[i]->getCollidable();
        if (collidable == &a || collidable == &b) {
            return false;
        }
    }
    return true;
}

// Lets a body collide again.
hkBool hkDisableEntityCollisionFilter::enableEntity(hkEntity* entity)
{
    if (!entity) {
        return false;
    }
    for (int i = 0; i < m_disabledEntities.getSize(); i++) {
        if (m_disabledEntities[i] == entity) {
            m_disabledEntities.removeAt(i);
            return true;
        }
    }
    return false;
}

// Forgets a body that leaves the world.
void hkDisableEntityCollisionFilter::entityRemoved(hkEntity* entity)
{
    if (entity) {
        enableEntity(entity);
        entity->removeEntityListener(this);
    }
}

// Takes the bodies of a construction record.
void hkDisableEntityCollisionFilter::updateFromCinfo(const Cinfo& cinfo)
{
    int i;
    for (i = 0; i < m_disabledEntities.getSize(); i++) {
        m_disabledEntities[i]->removeEntityListener(this);
    }
    m_disabledEntities.clear();
    int numEntities = cinfo.m_disabledEntities.getSize();
    if (numEntities > 0) {
        m_disabledEntities.insertAt(0, cinfo.m_disabledEntities);
        for (i = 0; i < numEntities; i++) {
            m_disabledEntities[i]->startListening(this);
        }
    }
}

// Fills a construction record.
void hkDisableEntityCollisionFilter::getCinfo(Cinfo& cinfo) const
{
    if (m_disabledEntities.getSize() > 0) {
        cinfo.m_disabledEntities.insertAt(0, m_disabledEntities);
    }
}

// Takes a body out of all collisions.
hkBool hkDisableEntityCollisionFilter::disableEntity(hkEntity* entity)
{
    if (!entity) {
        return false;
    }
    for (int i = 0; i < m_disabledEntities.getSize(); i++) {
        if (m_disabledEntities[i] == entity) {
            return false;
        }
    }
    m_disabledEntities.pushBack(entity);
    entity->startListening(this);
    return true;
}

// Constructor.
hkDisableEntityCollisionFilter::hkDisableEntityCollisionFilter()
{
}

// Constructor.
hkDisableEntityCollisionFilter::hkDisableEntityCollisionFilter(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}

// Destructor.
hkDisableEntityCollisionFilter::~hkDisableEntityCollisionFilter()
{
    for (int i = 0; i < m_disabledEntities.getSize(); i++) {
        m_disabledEntities[i]->stopListening(this);
    }
}
