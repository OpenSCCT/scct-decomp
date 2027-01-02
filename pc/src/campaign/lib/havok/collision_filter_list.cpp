// collision_filter_list.cpp -- hkCollisionFilterList, which lets things collide when all of its filters do
//
// The names of the functions are invented.
#include "collision_filter_list.h"
#include "cinfo_functions.h"

// Whether two bodies may collide.
hkBool hkCollisionFilterList::isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const
{
    for (int i = m_collisionFilters.getSize() - 1; i >= 0; i--) {
        if (!m_collisionFilters[i]->isCollisionEnabled(a, b)) {
            return false;
        }
    }
    return true;
}

// Whether a ray may meet a body.
hkBool hkCollisionFilterList::isCollisionEnabled(const hkRayCastInput& input, const hkCollidable& collidable) const
{
    for (int i = m_collisionFilters.getSize() - 1; i >= 0; i--) {
        if (!m_collisionFilters[i]->isCollisionEnabled(input, collidable)) {
            return false;
        }
    }
    return true;
}

// Takes other filters in place of its own.
void hkCollisionFilterList::updateFromCinfo(const Cinfo& cinfo)
{
    int i;
    int numNew = cinfo.m_collisionFilters.getSize();
    for (i = 0; i < numNew; i++) {
        cinfo.m_collisionFilters[i]->addReference();
    }
    int numOld = m_collisionFilters.getSize();
    for (i = 0; i < numOld; i++) {
        m_collisionFilters[i]->removeReference();
    }
    m_collisionFilters.clear();
    m_collisionFilters.insertAt(0, cinfo.m_collisionFilters);
}

// Takes its filters from a construction record.
hkCollisionFilterList::hkCollisionFilterList(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}

// Lets its filters go.
hkCollisionFilterList::~hkCollisionFilterList()
{
    for (int i = 0; i < m_collisionFilters.getSize(); i++) {
        m_collisionFilters[i]->removeReference();
    }
}

template struct hkCinfoFunctionsOf<hkCollisionFilterList>;
