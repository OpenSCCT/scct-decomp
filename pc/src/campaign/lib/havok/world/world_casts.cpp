// world_casts.cpp -- hkWorld: casts rays and shapes at everything in the world
//
// The names in this file are invented.
#include "world_casts.h"

// Casts a ray and hands each hit to a collector.
void hkWorldCasts::castRay(const hkRayCastInput& input, hkRayHitCollector& collector) const
{
    hkWorldRayCaster caster;
    caster.castRay(static_cast<const hkRayBroadPhase&>(*m_broadPhase), input, m_collisionFilter, 0, collector);
}

// Casts a ray and keeps the closest hit.
void hkWorldCasts::castRay(const hkRayCastInput& input, hkRayCastOutput& output) const
{
    hkClosestWorldRayCaster caster;
    caster.castRay(static_cast<const hkRayBroadPhase&>(*m_broadPhase), input, m_collisionFilter, 0, output);
}

// Moves a body along a path and hands everything that it meets to a collector.
void hkWorldCasts::linearCast(const hkCollidable* collidable, const hkWorldLinearCastInput& input,
                              hkPointCollector& collector, hkPointCollector* startCollector) const
{
    hkWorldLinearCaster caster;
    caster.linearCast(*m_broadPhase, collidable, input, m_collisionFilter, *m_collisionInput, collector, startCollector);
}

// Objects of their own, for which the compiler writes the constructors.
hkWorldRayCaster rayCaster;
hkClosestWorldRayCaster closestRayCaster;
hkWorldLinearCaster linearCaster;
hkWorldCastInput castInput;
