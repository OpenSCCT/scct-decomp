// closest_world_ray_caster.cpp -- hkClosestWorldRayCaster, which casts rays at everything in the world and keeps the
// closest hits
//
// The names in this file are invented.
#include "world_ray_caster.h"

// Casts a ray and keeps its closest hit. An invented name.
void hkClosestWorldRayCaster::castRay(const hkRayBroadPhase& broadPhase, const hkRayCastInput& input,
    const hkCollisionFilter* filter, hkRayCastOutput& output)
{
    m_input = &input;
    m_output = &output;
    m_filter = filter;
    if (input.m_usesFilter) {
        m_shapeInput.m_filter = filter;
    } else {
        m_shapeInput.m_filter = 0;
    }
    hkBroadPhaseRayInput rayInput;
    rayInput.m_from = input.m_from;
    rayInput.m_ends = &input.m_to;
    broadPhase.castRay(rayInput, this, 0);
}

// The same with the region around the ray already looked up. An invented name.
void hkClosestWorldRayCaster::castRay(const hkRayBroadPhase& broadPhase, const hkRayCastInput& input,
    const hkCollisionFilter* filter, const void* cache, hkRayCastOutput& output)
{
    m_input = &input;
    m_output = &output;
    m_filter = filter;
    if (input.m_usesFilter) {
        m_shapeInput.m_filter = filter;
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
void hkClosestWorldRayCaster::castRaysFromPoint(const hkRayBroadPhase& broadPhase, const hkRayCastInput* inputs,
    int numInputs, const hkCollisionFilter* filter, const void* cache, hkRayCastOutput* outputs)
{
    m_input = inputs;
    m_output = outputs;
    m_filter = filter;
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
hkReal hkClosestWorldRayCaster::handleMet(const hkBroadPhaseHandle* handle, int rayIndex)
{
    const hkCollidable* collidable = static_cast<const hkCollidable*>(handle);
    const hkRayShape* shape = reinterpret_cast<const hkRayShape*>(collidable->m_shape);
    if (shape && m_filter->isCollisionEnabled(m_input[rayIndex], *collidable)) {
        const hkTransform& transform = collidable->m_motion->m_transform;
        hkSetInverseTransformed(m_shapeInput.m_from, transform, m_input[rayIndex].m_from);
        hkSetInverseTransformed(m_shapeInput.m_to, transform, m_input[rayIndex].m_to);
        m_shapeInput.m_collisionFilterInfo = m_input[rayIndex].m_collisionFilterInfo;
        if (shape->castRay(m_shapeInput, *m_output)) {
            m_output->m_collidable = collidable;
            m_output->m_normal.setRotatedInline(transform.m_rotation, m_output->m_normal);
        }
    }
    return m_output->m_hitFraction;
}
