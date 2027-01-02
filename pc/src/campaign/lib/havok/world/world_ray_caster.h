// world_ray_caster.h -- the objects that cast rays at everything in the world
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_WORLD_RAY_CASTER_H
#define CAMPAIGN_LIB_HAVOK_WORLD_WORLD_RAY_CASTER_H

#include "../aabb_phantom.h"
#include "../collision_filters.h"
#include "broad_phase.h"

// VIEW: part of hkShapeRayCastInput, to be joined with shape_ray_cast_input.h
struct hkFilteredShapeRayCastInput {
    hkFilteredShapeRayCastInput() : m_filter(0) {}

    hkVector4 m_from;
    hkVector4 m_to;
    unsigned int m_collisionFilterInfo;
    // Asked about each part of a collection of shapes; nothing if the ray meets all parts.
    const hkRayShapeCollectionFilter* m_filter;
};

// VIEW: part of hkVector4, to be joined with hk_math.h. Takes a point from the space around a body into the space of
// the body.
__forceinline void hkSetInverseTransformed(hkVector4& result, const hkTransform& transform, const hkVector4& point)
{
    hkReal px = point.x - transform.m_translation.x;
    hkReal py = point.y - transform.m_translation.y;
    hkReal pz = point.z - transform.m_translation.z;
    hkReal* numbers = &result.x;
    numbers[0] = px * transform.m_rotation.m_column0.x + py * transform.m_rotation.m_column0.y
        + pz * transform.m_rotation.m_column0.z;
    numbers[1] = px * transform.m_rotation.m_column1.x + py * transform.m_rotation.m_column1.y
        + pz * transform.m_rotation.m_column1.z;
    numbers[2] = px * transform.m_rotation.m_column2.x + py * transform.m_rotation.m_column2.y
        + pz * transform.m_rotation.m_column2.z;
}

// Rays with a common start, for the broad phase.
struct hkBroadPhaseRayInput {
    hkBroadPhaseRayInput() : m_numRays(1), m_endStride(sizeof(hkVector4)), m_cache(0) {}

    hkVector4 m_from;
    int m_numRays;
    const hkVector4* m_ends;
    // The distance in bytes from one end to the next one.
    int m_endStride;
    // What the broad phase has already found out about the region, or nothing.
    const void* m_cache;
};

// Hears of everything whose box a ray meets.
class hkBroadPhaseRayListener {
public:
    virtual ~hkBroadPhaseRayListener() {}
    // Returns how much of the ray is still of interest.
    virtual hkReal handleMet(const hkBroadPhaseHandle* handle, int rayIndex) = 0;
};

// VIEW: part of hkBroadPhase, to be joined with broad_phase.h
class hkRayBroadPhase : public hkBroadPhase {
public:
    virtual void unk_28() = 0;
    virtual void unk_2c() = 0;
    virtual void castRay(const hkBroadPhaseRayInput& input, hkBroadPhaseRayListener* listener, int unk_08) const = 0;
    // The cache holds what lies in a box, for many rays.
    virtual int getCacheSize() const = 0;
    virtual void fillCache(const hkAabb& aabb, void* cache) const = 0;
};

// VIEW: part of hkShape, to be joined with shapes.h
class hkRayShape : public hkSerializable {
public:
    virtual int getType() const = 0;
    virtual void getAabb(const hkTransform& transform, hkReal tolerance, hkAabb& aabb) const = 0;
    virtual hkReal getMaximumProjection(const hkVector4& direction) const = 0;
    virtual hkBool castRay(const hkFilteredShapeRayCastInput& input, hkRayCastOutput& output) const = 0;
    virtual void castRayWithCollector(const hkFilteredShapeRayCastInput& input, const hkCollisionBody& body,
                                      class hkRayHitCollector& collector) const = 0;
};

// Takes the hits of a ray.
class hkRayHitCollector {
public:
    virtual void addRayHit(const hkCollisionBody& body, const hkRayCastOutput& hit) = 0;

    // A hit farther along the ray is of no use.
    hkReal m_earlyOutHitFraction;
};

// Casts rays and hands each hit to a collector.
class hkWorldRayCaster : public hkBroadPhaseRayListener {
public:
    hkWorldRayCaster() {}

    void castRay(const hkRayBroadPhase& broadPhase, const hkRayCastInput& input, const hkCollisionFilter* filter,
                 hkRayHitCollector& collector); // 0x6f13c0
    void castRay(const hkRayBroadPhase& broadPhase, const hkRayCastInput& input, const hkCollisionFilter* filter,
                 const void* cache, hkRayHitCollector& collector); // 0x6f1470
    void castRayGroup(const hkRayBroadPhase& broadPhase, const hkRayCastInput* inputs, int numInputs,
                      const hkCollisionFilter* filter, hkRayHitCollector* collectors,
                      int collectorStride); // 0x6f1520
    void castRaysFromPoint(const hkRayBroadPhase& broadPhase, const hkRayCastInput* inputs, int numInputs,
                           const hkCollisionFilter* filter, const void* cache, hkRayHitCollector* collectors,
                           int collectorStride); // 0x6f1860
    virtual hkReal handleMet(const hkBroadPhaseHandle* handle, int rayIndex); // 0x6f1900

    const hkRayCastInput* m_input;
    const hkRayCollidableFilter* m_filter;
    hkRayHitCollector* m_collector;
    // The distance in bytes from the collector of one ray to that of the next one.
    int m_collectorStride;
    hkFilteredShapeRayCastInput m_shapeInput;
};

// Casts rays and keeps the closest hit of each.
class hkClosestWorldRayCaster : public hkBroadPhaseRayListener {
public:
    hkClosestWorldRayCaster() {}

    void castRay(const hkRayBroadPhase& broadPhase, const hkRayCastInput& input, const hkCollisionFilter* filter,
                 hkRayCastOutput& output); // 0x6f1e20
    void castRay(const hkRayBroadPhase& broadPhase, const hkRayCastInput& input, const hkCollisionFilter* filter,
                 const void* cache, hkRayCastOutput& output); // 0x6f1ec0
    void castRayGroup(const hkRayBroadPhase& broadPhase, const hkRayCastInput* inputs, int numInputs,
                      const hkCollisionFilter* filter, hkRayCastOutput* outputs); // 0x6f1f60
    void castRaysFromPoint(const hkRayBroadPhase& broadPhase, const hkRayCastInput* inputs, int numInputs,
                           const hkCollisionFilter* filter, const void* cache,
                           hkRayCastOutput* outputs); // 0x6f2290
    virtual hkReal handleMet(const hkBroadPhaseHandle* handle, int rayIndex); // 0x6f2330

    const hkRayCastInput* m_input;
    const hkRayCollidableFilter* m_filter;
    hkRayCastOutput* m_output;
    hkFilteredShapeRayCastInput m_shapeInput;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_WORLD_RAY_CASTER_H
