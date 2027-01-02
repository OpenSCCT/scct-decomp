// world_ray_caster.cpp -- hkWorldRayCaster, which casts rays at everything in the world and collects all hits
//
// The names in this file are invented.
#include "world_ray_caster.h"

// Casts a ray and hands its hits to a collector. An invented name.
void hkWorldRayCaster::castRay(const hkRayBroadPhase& broadPhase, const hkRayCastInput& input,
    const hkCollisionFilter* filter, hkRayHitCollector& collector)
{
    m_input = &input;
    m_collector = &collector;
    m_collectorStride = 0;
    m_filter = filter;
    if (input.m_usesFilter) {
        m_shapeInput.m_filter = filter;
        m_shapeInput.m_collisionFilterInfo = input.m_collisionFilterInfo;
    } else {
        m_shapeInput.m_filter = 0;
    }
    hkBroadPhaseRayInput rayInput;
    rayInput.m_from = input.m_from;
    rayInput.m_ends = &input.m_to;
    broadPhase.castRay(rayInput, this, 0);
}

// The same with the region around the ray already looked up. An invented name.
void hkWorldRayCaster::castRay(const hkRayBroadPhase& broadPhase, const hkRayCastInput& input,
    const hkCollisionFilter* filter, const void* cache, hkRayHitCollector& collector)
{
    m_input = &input;
    m_collector = &collector;
    m_collectorStride = 0;
    m_filter = filter;
    if (input.m_usesFilter) {
        m_shapeInput.m_filter = filter;
        m_shapeInput.m_collisionFilterInfo = input.m_collisionFilterInfo;
    } else {
        m_shapeInput.m_filter = 0;
    }
    hkBroadPhaseRayInput rayInput;
    rayInput.m_from = input.m_from;
    rayInput.m_ends = &input.m_to;
    rayInput.m_cache = cache;
    broadPhase.castRay(rayInput, this, 0);
}

// Casts rays that start at the same point. An invented name.
void hkWorldRayCaster::castRaysFromPoint(const hkRayBroadPhase& broadPhase, const hkRayCastInput* inputs,
    int numInputs, const hkCollisionFilter* filter, const void* cache, hkRayHitCollector* collectors,
    int collectorStride)
{
    m_input = inputs;
    m_filter = filter;
    m_collector = collectors;
    m_collectorStride = collectorStride;
    if (inputs->m_usesFilter) {
        m_shapeInput.m_filter = filter;
    } else {
        m_shapeInput.m_filter = 0;
    }
    hkBroadPhaseRayInput rayInput;
    rayInput.m_from = inputs->m_from;
    rayInput.m_numRays = numInputs;
    rayInput.m_ends = &inputs->m_to;
    rayInput.m_endStride = sizeof(hkRayCastInput);
    rayInput.m_cache = cache;
    broadPhase.castRay(rayInput, this, 0);
}

// Casts the ray at the shape of a thing whose box it meets. An invented name.
hkReal hkWorldRayCaster::handleMet(const hkBroadPhaseHandle* handle, int rayIndex)
{
    const hkCollidable* collidable = static_cast<const hkCollidable*>(handle);
    hkRayHitCollector* collector = reinterpret_cast<hkRayHitCollector*>(reinterpret_cast<char*>(m_collector)
        + m_collectorStride * rayIndex);
    const hkRayShape* shape = reinterpret_cast<const hkRayShape*>(collidable->m_shape);
    if (shape && m_filter->isCollisionEnabled(*m_input, *collidable)) {
        const hkTransform& transform = collidable->m_motion->m_transform;
        const hkRayCastInput& ray = m_input[rayIndex];
        hkSetInverseTransformed(m_shapeInput.m_from, transform, m_input->m_from);
        hkSetInverseTransformed(m_shapeInput.m_to, transform, ray.m_to);
        shape->castRayWithCollector(m_shapeInput, *collidable, *collector);
    }
    return collector->m_earlyOutHitFraction;
}
