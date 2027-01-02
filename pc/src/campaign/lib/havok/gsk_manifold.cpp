// gsk_manifold.cpp -- the points in which two convex shapes touch
//
// The names of the functions are invented.
#include "gsk_manifold.h"

// Forgets all points.
void hkRemoveManifoldPoints(hkManifoldPoint* points, int& numPoints, hkContactManager* manager)
{
    while (numPoints != 0) {
        numPoints--;
        manager->removeContactPoint(points[numPoints].getContactId());
    }
}

// Adds a point or moves the one it replaces.
void hkAddManifoldPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                        const hkGskContact& contact, hkContactManager* manager, hkManifoldPoint* points,
                        int& numPoints)
{
    hkReal nearest = input.m_settings->m_pointTolerance;
    nearest *= nearest;
    int replaced = -1;
    int i;
    for (i = 0; i < numPoints; i++) {
        hkVector4 offset;
        offset.setSub(points[i].m_pointInA, contact.m_pointInA);
        hkReal distance = offset.lengthSquared3();
        if (distance < nearest) {
            hkVector4 turn;
            turn.setSub(points[i].m_normal, contact.m_normal);
            if (turn.lengthSquared3() < 0.1f * 0.1f) {
                replaced = i;
                nearest = distance;
            }
        }
    }
    if (replaced >= 0) {
        hkManifoldPoint& point = points[replaced];
        hkReal id = point.m_pointInB.w;
        point.m_pointInA = contact.m_pointInA;
        point.m_pointInB = contact.m_pointInB;
        point.m_normal = contact.m_normal;
        point.m_normal.w = contact.m_distance;
        point.m_pointInA.w = contact.m_weight;
        point.m_pointInB.w = id;
        return;
    }

    hkManifoldPoint fifthPoint;
    hkManifoldPoint* point;
    if (i < 4) {
        point = &points[i];
    } else {
        point = &fifthPoint;
    }
    point->set(contact);

    const hkTransform& transformB = bodyB.m_motion->m_transform;
    hkVector4 pointA;
    pointA.setTransformedPoint(bodyA.m_motion->m_transform, point->m_pointInA);
    hkVector4 pointB;
    pointB.setTransformedPoint(transformB, point->m_pointInB);
    hkProcessPoint processPoint;
    hkVector4 middle;
    middle.setInterpolated(pointB, pointA, contact.m_weight);
    processPoint.m_contact.m_position = middle;
    processPoint.m_contact.m_normal = point->m_normal;
    processPoint.m_contact.m_position.w = point->m_normal.w;
    unsigned short id = manager->addContactPoint(bodyA, bodyB, input, processPoint);
    if (id != 0xffff) {
        point->setContactId(id);
        numPoints++;
        if (numPoints > 4) {
            hkManifoldPoint* allPoints[5];
            allPoints[0] = &points[0];
            allPoints[1] = &points[1];
            allPoints[2] = &points[2];
            allPoints[3] = &points[3];
            allPoints[4] = point;
            numPoints = hkReduceManifold(allPoints, bodyA, bodyB, manager);
        }
    }
}

// Gives the points on. Drops those whose sides are too far from each other or have slid apart.
void hkProcessManifold(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                       hkReal minDistance, hkManifoldPoint* points, int& numPoints, hkProcessResult& result,
                       hkContactManager* manager)
{
    hkReal maxSlide = input.m_settings->m_maxSlide;
    hkReal maxSlideSquared = maxSlide * maxSlide;
    int i = 0;
    hkProcessPoint* processPoint = result.m_points->expandBy(numPoints);
    while (i < numPoints) {
        hkManifoldPoint* point = &points[i];
        const hkTransform& transformA = bodyA.m_motion->m_transform;
        const hkTransform& transformB = bodyB.m_motion->m_transform;
        hkVector4 pointA;
        pointA.setTransformed(transformA, point->m_pointInA);
        hkVector4 pointB;
        pointB.setTransformed(transformB, point->m_pointInB);
        hkVector4 offset;
        offset.setSub(pointA, pointB);
        hkReal distance = offset.y * point->m_normal.y;
        distance += offset.x * point->m_normal.x;
        distance += offset.z * point->m_normal.z;
        hkVector4 above;
        above.setAddMul(pointB, point->m_normal, distance);
        hkVector4 slide;
        slide.setSub(pointA, above);
        if (distance < input.m_tolerance && distance > minDistance && slide.lengthSquared3() < maxSlideSquared) {
            hkVector4 middle;
            middle.setInterpolated(pointB, pointA, point->m_pointInA.w);
            processPoint->m_contact.m_position = middle;
            processPoint->m_contact.m_normal = point->m_normal;
            processPoint->m_contact.m_position.w = distance;
            processPoint->m_contactId = point->getContactId();
            i++;
            processPoint++;
        } else {
            manager->removeContactPoint(point->getContactId());
            numPoints--;
            *point = points[numPoints];
            result.m_points->popBack();
        }
    }
}

// Leaves four of five points: the first, the one farthest from it, the one farthest from that, the one that
// makes the largest triangle with those two and the one farthest from that.
int hkReduceManifold(hkManifoldPoint** points, const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                     hkContactManager* manager)
{
    int numPoints = 5;
    bool isKept[5];
    {
        for (int i = 0; i < 5; i++) {
            isKept[i] = false;
        }
    }

    int best = 0;
    {
        const hkVector4& from = points[0]->m_pointInA;
        hkReal largest = 0.0f;
        for (int i = 1; i < 5; i++) {
            if (!isKept[i] && i != best) {
                hkVector4 offset;
                offset.setSub(from, points[i]->m_pointInA);
                hkReal distance = offset.lengthSquared3();
                if (distance > largest) {
                    best = i;
                    largest = distance;
                }
            }
        }
    }
    isKept[best] = true;
    int first = best;

    {
        const hkVector4& from = points[first]->m_pointInA;
        hkReal largest = 0.0f;
        for (int i = 0; i < 5; i++) {
            if (!isKept[i]) {
                hkVector4 offset;
                offset.setSub(from, points[i]->m_pointInA);
                hkReal distance = offset.lengthSquared3();
                if (distance > largest) {
                    best = i;
                    largest = distance;
                }
            }
        }
    }
    isKept[best] = true;

    {
        const hkVector4& from = points[best]->m_pointInA;
        hkVector4 edge;
        edge.setSub(points[first]->m_pointInA, from);
        hkReal largest = 0.0f;
        for (int i = 0; i < 5; i++) {
            if (!isKept[i]) {
                hkVector4 offset;
                offset.setSub(from, points[i]->m_pointInA);
                hkVector4 cross;
                cross.setCross(offset, edge);
                hkReal area = cross.lengthSquared3();
                if (area > largest) {
                    best = i;
                    largest = area;
                }
            }
        }
    }
    isKept[best] = true;

    {
        hkReal largest = 0.0f;
        const hkVector4& from = points[best]->m_pointInA;
        for (int i = 0; i < 5; i++) {
            if (!isKept[i]) {
                hkVector4 offset;
                offset.setSub(from, points[i]->m_pointInA);
                hkReal distance = offset.lengthSquared3();
                if (distance > largest) {
                    best = i;
                    largest = distance;
                }
            }
        }
    }
    isKept[best] = true;

    int i = 0;
    while (i < numPoints) {
        if (!isKept[i]) {
            manager->removeContactPoint(points[i]->getContactId());
            *points[i] = *points[numPoints - 1];
            isKept[i] = isKept[numPoints - 1];
            numPoints--;
        } else {
            i++;
        }
    }
    return numPoints;
}
