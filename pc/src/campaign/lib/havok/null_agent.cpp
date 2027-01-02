// null_agent.cpp -- hkNullAgent, which stands where two shapes do not collide
//
// The names are invented.
#include "null_agent.h"

// The one agent of this class.
hkNullAgent* hkNullAgent::getInstance()
{
    return &s_instance;
}

hkCollisionAgent* hkNullAgent::create(const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&,
                                      hkContactManager*)
{
    return &s_instance;
}

// There is nothing to find.
void hkNullAgent::getPenetrations(const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&,
                                  hkPenetrationCollector&)
{
}

// There is nothing to find.
void hkNullAgent::getClosestPoints(const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&,
                                   hkPointCollector&)
{
}

// There is nothing to find.
void hkNullAgent::linearCast(const hkCollisionBody&, const hkCollisionBody&, const hkLinearCastInput&,
                             hkPointCollector&, hkPointCollector*)
{
}

// There is nothing to do.
void hkNullAgent::processCollision(const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&,
                                   hkProcessResult&)
{
}

// The one agent stays.
void hkNullAgent::cleanup()
{
}
