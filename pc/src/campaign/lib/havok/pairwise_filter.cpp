// pairwise_filter.cpp -- the filter that keeps single pairs of bodies apart
//
// The names of the functions are invented.
#include "cinfo_functions.h"
#include "collidable.h"
#include "collision_filters.h"
#include "rigid_body.h"

// Sorts the two bodies.
hkPairwiseCollisionFilter::Pair::Pair(hkEntity* a, hkEntity* b)
{
    if (a > b) {
        m_a = a;
        m_b = b;
    } else {
        m_a = b;
        m_b = a;
    }
}

// The filter keeps no single shapes apart.
hkBool hkPairwiseCollisionFilter::isCollisionEnabled(const hkCollisionInput& input,
    const hkCollisionBody& a,
                                                     const hkCollisionBody& b,
                                                     const hkShapeCollection& collection,
                                                         int key) const
{
    return true;
}

// The filter keeps no ray from a shape.
hkBool hkPairwiseCollisionFilter::isCollisionEnabled(const hkShapeRayCastInput& input,
                                                     const hkShapeCollection& collection,
                                                         int key) const
{
    return true;
}

// The filter keeps no ray from a body.
hkBool hkPairwiseCollisionFilter::isCollisionEnabled(const hkRayCastInput& input,
                                                     const hkCollidable& collidable) const
{
    return true;
}

// Nothing to do: the body has left the world before.
void hkPairwiseCollisionFilter::entityDeleted(hkEntity* entity)
{
}

// Lets the two bodies collide again.
void hkPairwiseCollisionFilter::enableCollisionsBetween(hkEntity* a, hkEntity* b)
{
    int index = m_disabledPairs.indexOf(Pair(a, b));
    if (index >= 0) {
        m_disabledPairs.removeAt(index);
        if (a->m_entityListeners.indexOf(this) >= 0) {
            a->removeEntityListener(this);
        }
        if (b->m_entityListeners.indexOf(this) >= 0) {
            b->removeEntityListener(this);
        }
    }
}

// Whether the pair is not one of the list.
hkBool hkPairwiseCollisionFilter::isCollisionEnabled(const hkCollidable& a,
    const hkCollidable& b) const
{
    return m_disabledPairs.indexOf(Pair(static_cast<hkEntity*>(a.m_owner),
        static_cast<hkEntity*>(b.m_owner))) < 0;
}

// Forgets the pairs of a body that leaves the world.
void hkPairwiseCollisionFilter::entityRemoved(hkEntity* entity)
{
    int i = 0;
    while (i < m_disabledPairs.getSize()) {
        const Pair& pair = m_disabledPairs[i];
        if (pair.m_a == entity || pair.m_b == entity) {
            m_disabledPairs.removeAt(i);
        } else {
            i++;
        }
    }
    entity->removeEntityListener(this);
}

// Takes the pairs of a construction record.
void hkPairwiseCollisionFilter::updateFromCinfo(const Cinfo& cinfo)
{
    int i;
    for (i = 0; i < m_disabledPairs.getSize(); i++) {
        m_disabledPairs[i].m_a->stopListening(this);
        m_disabledPairs[i].m_b->stopListening(this);
    }
    int numPairs = cinfo.m_disabledPairA.getSize();
    m_disabledPairs.setSize(numPairs);
    for (i = 0; i < numPairs; i++) {
        Pair& pair = m_disabledPairs[i];
        if (cinfo.m_disabledPairA[i] > cinfo.m_disabledPairB[i]) {
            pair.m_a = cinfo.m_disabledPairA[i];
            pair.m_b = cinfo.m_disabledPairB[i];
        } else {
            pair.m_b = cinfo.m_disabledPairA[i];
            pair.m_a = cinfo.m_disabledPairB[i];
        }
        pair.m_a->startListening(this);
        pair.m_b->startListening(this);
    }
}

// Keeps the two bodies apart.
void hkPairwiseCollisionFilter::disableCollisionsBetween(hkEntity* a, hkEntity* b)
{
    Pair pair(a, b);
    if (m_disabledPairs.indexOf(pair) > 0) {
        return;
    }
    m_disabledPairs.pushBack(pair);
    if (a->m_entityListeners.indexOf(this) < 0) {
        a->addEntityListener(this);
    }
    if (b->m_entityListeners.indexOf(this) < 0) {
        b->addEntityListener(this);
    }
}

// Constructor.
hkPairwiseCollisionFilter::hkPairwiseCollisionFilter()
{
}

// Constructor.
hkPairwiseCollisionFilter::hkPairwiseCollisionFilter(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}

// Destructor.
hkPairwiseCollisionFilter::~hkPairwiseCollisionFilter()
{
    for (int i = 0; i < m_disabledPairs.getSize(); i++) {
        m_disabledPairs[i].m_a->stopListening(this);
        m_disabledPairs[i].m_b->stopListening(this);
    }
}

// Fills a construction record.
void hkPairwiseCollisionFilter::getCinfo(Cinfo& cinfo) const
{
    int numPairs = m_disabledPairs.getSize();
    cinfo.m_disabledPairA.setSize(numPairs);
    cinfo.m_disabledPairB.setSize(numPairs);
    for (int i = 0; i < numPairs; i++) {
        cinfo.m_disabledPairA[i] = m_disabledPairs[i].m_a;
        cinfo.m_disabledPairB[i] = m_disabledPairs[i].m_b;
    }
}

// Constructor.
hkPairwiseCollisionFilter::Cinfo::Cinfo()
{
}

template struct hkCinfoFunctionsOf<hkPairwiseCollisionFilter>;
