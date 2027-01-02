// world_casts.h -- the members of hkWorld that cast rays and shapes at everything in the world
//
// The names in this file are invented; hkWorld is a name in the library's class table.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_WORLD_CASTS_H
#define CAMPAIGN_LIB_HAVOK_WORLD_WORLD_CASTS_H

#include "../hk_world.h"
#include "world_ray_caster.h"

// VIEW: part of hkLinearCastInput, to be joined with collision.h
class hkWorldCastInput : public hkLinearCastInput {
public:
    hkWorldCastInput() { m_maxPenetration = 1.1920929e-7f; } // 0x5523f0
};

// How a body moves through the world.
struct hkWorldLinearCastInput {
    hkVector4 m_to;
    hkReal m_maxPenetration;
    hkReal m_startTolerance;
};

// Moves a body along a path and hands everything that it meets to a collector.
class hkWorldLinearCaster : public hkBroadPhaseRayListener {
public:
    hkWorldLinearCaster() {}

    void linearCast(const hkBroadPhase& broadPhase, const hkCollidable* collidable, const hkWorldLinearCastInput& input,
                    const hkCollidablePairFilter* filter, const hkCollisionInput& collisionInput,
                    hkPointCollector& collector, hkPointCollector* startCollector); // 0x6f25c0
    virtual hkReal handleMet(const hkBroadPhaseHandle* handle, int rayIndex);

    const hkWorldLinearCastInput* m_input;
    const hkCollidablePairFilter* m_filter;
    hkPointCollector* m_collector;
    hkPointCollector* m_startCollector;
    const hkCollidable* m_collidable;
    int m_shapeType;
    hkWorldCastInput m_castInput;
};

// VIEW: part of hkWorld, to be joined with hk_world.h
class hkWorldCasts : public hkWorld {
public:
    void castRay(const hkRayCastInput& input, hkRayHitCollector& collector) const;
    void castRay(const hkRayCastInput& input, hkRayCastOutput& output) const;
    void linearCast(const hkCollidable* collidable, const hkWorldLinearCastInput& input, hkPointCollector& collector,
                    hkPointCollector* startCollector) const;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_WORLD_CASTS_H
