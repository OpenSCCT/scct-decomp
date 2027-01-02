// mopp_ray_keys.cpp -- what a ray does with a shape the program of a tree of boxes names
//
// The names are invented.
#include "mopp_machines.h"

// Casts the ray against a shape that was found, unless the filter leaves the shape out.
void hkMoppRayMachine::addKey(hkShapeKey key, int property)
{
    if (m_input.m_shapeFilter && !m_input.m_shapeFilter->isCollisionEnabled(m_input, *m_collection, key)) {
        return;
    }
    hkShapeBuffer buffer;
    const hkShape* shape = m_collection->getChildShape(key, buffer);
    if (m_output) {
        if (shape->castRay(m_input, *m_output)) {
            m_hit = true;
            m_earlyOutHitFraction = m_output->m_hitFraction;
            m_output->m_shapeKey = key;
        }
    } else {
        hkCollisionBody body;
        body.m_parent = m_body;
        body.m_motion = m_body->m_motion;
        body.m_shape = shape;
        body.m_shapeKey = key;
        shape->castRayWithCollector(m_input, body, *m_collector);
        m_earlyOutHitFraction = m_collector->m_earlyOutHitFraction;
    }
}
