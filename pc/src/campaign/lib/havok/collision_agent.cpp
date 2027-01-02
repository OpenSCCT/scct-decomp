// collision_agent.cpp -- the casts that every collision agent can use
//
// The first body moves towards the second one until the two nearly touch. The names of the functions are invented.
#include "collision_dispatcher.h"
#include "point_collectors.h"

// The cast without an agent, by the function for closest points that the dispatcher has for the two shapes.
void hkCollisionAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkLinearCastInput& input, hkPointCollector& collector,
                                  hkPointCollector* startCollector)
{
    hkClosestPointCollector closest;
    hkCollisionInput pointInput = input;
    pointInput.m_tolerance += input.m_extraTolerance;
    int typeA = bodyA.m_shape->getType();
    int typeB = bodyB.m_shape->getType();
    hkClosestPointFunction findClosestPoints = input.m_dispatcher->getClosestPointFunction(typeA, typeB);
    findClosestPoints(bodyA, bodyB, pointInput, closest);
    if (!closest.m_hasHit) {
        return;
    }

    hkBodyContactPoint point(bodyA, bodyB);
    point.m_contact.m_normal = closest.m_contact.m_normal;
    point.m_contact.m_position = closest.m_contact.m_position;
    if (closest.m_contact.m_position.w < input.m_tolerance && startCollector != 0) {
        startCollector->addPoint(point);
    }

    {
        hkReal approach = closest.m_contact.m_normal.x * input.m_path.x + closest.m_contact.m_normal.y * input.m_path.y
            + closest.m_contact.m_normal.z * input.m_path.z;
        hkReal endDistance = closest.m_contact.m_position.w + approach;
        if (endDistance > 0.0f) {
            return;
        }
        if (approach + input.m_maxPenetration >= 0.0f) {
            return;
        }
        if (closest.m_contact.m_position.w <= input.m_settings->m_castTolerance) {
            if (closest.m_contact.m_position.w > 0.0f) {
                hkReal fraction = closest.m_contact.m_position.w / (closest.m_contact.m_position.w - endDistance);
                if (fraction > collector.m_earlyOutDistance) {
                    return;
                }
                point.m_contact.m_position.w = fraction;
            } else {
                point.m_contact.m_position.w = 0.0f;
            }
            collector.addPoint(point);
            return;
        }
        point.m_contact.m_position.w = closest.m_contact.m_position.w / (closest.m_contact.m_position.w - endDistance);
    }

    hkClosestPointCollector next;
    hkMotionState motion(*bodyA.m_motion);
    hkCollisionBody body(&motion, &bodyA);
    body.setShape(bodyA.m_shape);
    for (int step = input.m_settings->m_maxCastSteps - 1; step >= 0; step--) {
        next.reset();
        hkVector4 position = bodyA.m_motion->m_transform.m_translation;
        position.addMul(point.m_contact.m_position.w, input.m_path);
        motion.m_transform.m_translation = position;
        findClosestPoints(body, bodyB, pointInput, next);
        if (!next.m_hasHit) {
            return;
        }
        hkReal approach = next.m_contact.m_normal.z * input.m_path.z + next.m_contact.m_normal.y * input.m_path.y
            + next.m_contact.m_normal.x * input.m_path.x;
        if (approach >= 0.0f) {
            return;
        }
        approach = -approach;
        if (point.m_contact.m_position.w * approach + next.m_contact.m_position.w > approach) {
            return;
        }
        hkReal fraction = next.m_contact.m_position.w / approach + point.m_contact.m_position.w;
        if (fraction > collector.m_earlyOutDistance) {
            return;
        }
        point.m_contact.m_position.setXyzWithW(next.m_contact.m_position, fraction);
        point.m_contact.m_normal = next.m_contact.m_normal;
        if (next.m_contact.m_position.w <= input.m_settings->m_castTolerance) {
            break;
        }
    }
    collector.addPoint(point);
}

// The same for an agent, by its own function for closest points.
void hkCollisionAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkLinearCastInput& input, hkPointCollector& collector,
                                  hkPointCollector* startCollector)
{
    hkCollisionInput pointInput = input;
    pointInput.m_tolerance += input.m_extraTolerance;
    hkClosestPointCollector closest;
    getClosestPoints(bodyA, bodyB, pointInput, closest);
    if (!closest.m_hasHit) {
        return;
    }

    hkBodyContactPoint point(bodyA, bodyB);
    point.m_contact.m_normal = closest.m_contact.m_normal;
    point.m_contact.m_position = closest.m_contact.m_position;
    if (closest.m_contact.m_position.w < input.m_tolerance && startCollector != 0) {
        startCollector->addPoint(point);
    }

    {
        hkReal approach = closest.m_contact.m_normal.x * input.m_path.x + closest.m_contact.m_normal.y * input.m_path.y
            + closest.m_contact.m_normal.z * input.m_path.z;
        hkReal endDistance = closest.m_contact.m_position.w + approach;
        if (endDistance > 0.0f) {
            return;
        }
        if (approach + input.m_maxPenetration >= 0.0f) {
            return;
        }
        if (closest.m_contact.m_position.w <= input.m_settings->m_castTolerance) {
            if (closest.m_contact.m_position.w > 0.0f) {
                hkReal fraction = closest.m_contact.m_position.w / (closest.m_contact.m_position.w - endDistance);
                if (fraction > collector.m_earlyOutDistance) {
                    return;
                }
                point.m_contact.m_position.w = fraction;
            } else {
                point.m_contact.m_position.w = 0.0f;
            }
            collector.addPoint(point);
            return;
        }
        point.m_contact.m_position.w = closest.m_contact.m_position.w / (closest.m_contact.m_position.w - endDistance);
    }

    hkClosestPointCollector next;
    hkMotionState motion(*bodyA.m_motion);
    hkCollisionBody body(&motion, &bodyA);
    body.setShape(bodyA.m_shape);
    for (int step = input.m_settings->m_maxCastSteps - 1; step >= 0; step--) {
        next.reset();
        hkVector4 position = bodyA.m_motion->m_transform.m_translation;
        position.addMul(point.m_contact.m_position.w, input.m_path);
        motion.m_transform.m_translation = position;
        getClosestPoints(body, bodyB, pointInput, next);
        hkReal approach = next.m_contact.m_normal.z * input.m_path.z + next.m_contact.m_normal.y * input.m_path.y
            + next.m_contact.m_normal.x * input.m_path.x;
        if (approach >= 0.0f) {
            return;
        }
        approach = -approach;
        if (point.m_contact.m_position.w * approach + next.m_contact.m_position.w > approach) {
            return;
        }
        hkReal fraction = next.m_contact.m_position.w / approach + point.m_contact.m_position.w;
        if (fraction > collector.m_earlyOutDistance) {
            return;
        }
        point.m_contact.m_position.setXyzW(next.m_contact.m_position, fraction);
        point.m_contact.m_normal = next.m_contact.m_normal;
        if (next.m_contact.m_position.w <= input.m_settings->m_castTolerance) {
            break;
        }
    }
    collector.addPoint(point);
}
