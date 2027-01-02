// capsule_capsule_agent.cpp -- contacts of two capsules. The timers of these functions are called
// TtCapsCaps.
#include "collision_dispatcher.h"

// The two ends of a capsule in the world. The name is invented.
class hkCapsuleEnds {
public:
    hkVector4 m_start;
    hkVector4 m_end;
};

// Some direction at a right angle to another one. The name is invented.
__forceinline void hkSetPerpendicularTo(hkVector4& result, const hkVector4& direction)
{
    int smallest = 0;
    int second = 1;
    int third = 2;
    hkReal smallestSize = fabsf(direction(0));
    hkReal sizeY = fabsf(direction(1));
    hkReal sizeZ = fabsf(direction(2));
    if (sizeY < smallestSize) {
        second = 0;
        smallestSize = sizeY;
        smallest = 1;
    }
    if (sizeZ < smallestSize) {
        third = smallest;
        smallest = 2;
    }
    result(smallest) = 0.0f;
    result(second) = direction(third);
    result(third) = -direction(second);
}

// Finds the contacts of two capsules. The name follows the timers.
class hkCapsuleCapsuleAgent : public hkCollisionAgent {
public:
    static void findManifold(const hkCollisionBody& bodyA, const hkVector4* endsB, hkReal radiusB,
                             hkProcessPoint* points);
};

// Finds the points where two capsules touch: the nearest one, then those at their ends when they
// are nearly parallel. The ends of the second capsule stand in the world already. A point that is
// farther away than the number in its w stays as it is. Nothing in retail calls this copy. The name
// is invented.
void hkCapsuleCapsuleAgent::findManifold(const hkCollisionBody& bodyA, const hkVector4* endsB,
                                         hkReal radiusB, hkProcessPoint* points)
{
    const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(bodyA.m_shape);
    const hkTransform& transform = bodyA.m_motion->m_transform;
    hkCapsuleEnds endsA;
    hkVector4& startA = endsA.m_start;
    hkVector4& endA = endsA.m_end;
    startA.setTransformed(transform, capsule->m_vertexA);
    endA.setTransformed(transform, capsule->m_vertexB);
    hkVector4 directionA;
    directionA.setSub(endA, startA);
    hkVector4 directionB;
    directionB.setSub(endsB[1], endsB[0]);
    hkReal dotAB = directionB.dot3(directionA);
    if (dotAB < 0.0f) {
        dotAB = -dotAB;
        directionA.setNeg4(directionA);
        hkVector4 swapped = startA;
        startA = endA;
        endA = swapped;
    }

    // The nearest points of the two segments, as in hkClosestPointsOfSegments.
    hkVector4 startDifference;
    startDifference.setSub(endsB[0], startA);
    hkReal dotA = startDifference.dot3(directionA);
    hkReal dotB = startDifference.dot3(directionB);
    hkReal lengthSquaredA = directionA.lengthSquared3();
    hkReal lengthSquaredB = directionB.lengthSquared3();
    hkReal t;
    hkReal u;
    int ends;
    hkReal product = lengthSquaredA * lengthSquaredB;
    hkReal dotSquared = dotAB * dotAB;
    hkReal determinant = (hkReal)fabs(product - dotSquared);
    hkReal numerator = lengthSquaredB * dotA - dotB * dotAB;
    if (numerator * determinant >= determinant * determinant) {
        t = 1.0f;
        ends = 1;
    } else if (numerator <= 0.0f) {
        t = 0.0f;
        ends = 2;
    } else if (determinant > ((hkReal)fabs(product) + dotSquared) * 9.5367432e-7f) {
        t = numerator / determinant;
        ends = 0;
    } else {
        t = 1.0f;
        ends = 1;
    }
    u = t * dotAB - dotB;
    if (u >= lengthSquaredB) {
        u = 1.0f;
        ends = 4;
        goto atEnd;
    } else if (u <= 0.0f) {
        u = 0.0f;
        ends = 8;
    atEnd:
        numerator = u * dotAB + dotA;
        if (numerator <= 0.0f) {
            ends |= 2;
            t = 0.0f;
        } else if (numerator >= lengthSquaredA) {
            ends |= 1;
            t = 1.0f;
        } else {
            t = numerator / lengthSquaredA;
        }
    } else {
        u /= lengthSquaredB;
    }
    hkVector4 pointA;
    pointA.setAddMul(startA, directionA, t);
    hkVector4 pointB;
    pointB.setAddMul(endsB[0], directionB, u);
    hkVector4 difference;
    difference.x = pointA.x - pointB.x;
    difference.y = pointA.y - pointB.y;
    difference.z = pointA.z - pointB.z;
    difference.w = pointA.w - pointB.w;

    hkReal radiusSum = radiusB + capsule->m_radius;
    hkReal limit = radiusSum + points[0].m_contact.m_position.w;
    hkReal distanceSquared = difference.lengthSquared3();
    if (distanceSquared < limit * limit) {
        hkReal distance = (hkReal)sqrt(distanceSquared);
        hkContactPoint& first = points[0].m_contact;
        first.m_normal = difference;
        if (distanceSquared < FLT_EPSILON) {
            hkSetPerpendicularTo(first.m_normal, directionA);
        }
        first.m_normal.normalize3();
        first.m_position.setAddMul(pointA, first.m_normal, radiusB - distance);
        first.m_position(3) = distance - radiusSum;
        if (determinant > product * 0.2f) {
            return;
        }

        // Nearly parallel: one more point for each pair of ends that lie beside the other segment.
        hkReal inverse = 1.0f / product;
        hkReal scaleA = lengthSquaredB * inverse;
        hkReal scaleB = inverse * lengthSquaredA;
        hkVector4 cornerA = startA;
        hkVector4 cornerB = endsB[0];
        hkReal alongB = -dotB;
        hkReal alongA = dotA;
        int i = 0;
        int mask = 10;
        hkProcessPoint* point = points + 1;
        for (;;) {
            if ((mask & ends) == 0) {
                if (alongB > 0.0f) {
                    if (alongB > lengthSquaredB) {
                        goto next;
                    }
                    if (alongA > 0.0f) {
                        if (alongA > lengthSquaredA) {
                            goto next;
                        }
                        if (alongB * alongB * scaleB > alongA * alongA * scaleA) {
                            cornerA.addMul(alongA * scaleA, directionA);
                        } else {
                            cornerB.addMul(alongB * scaleB, directionB);
                        }
                    } else {
                        cornerB.addMul(alongB * scaleB, directionB);
                    }
                } else if (alongA > 0.0f) {
                    if (alongA > lengthSquaredA) {
                        goto next;
                    }
                    cornerA.addMul(alongA * scaleA, directionA);
                }
                hkVector4 way;
                way.setSub(cornerA, cornerB);
                hkReal cornerRadiusSum = radiusB + capsule->m_radius;
                hkReal cornerLimit = cornerRadiusSum + point->m_contact.m_position.w;
                hkReal waySquared = way.dot3(way);
                if (waySquared < cornerLimit * cornerLimit) {
                    hkReal length = (hkReal)sqrt(waySquared);
                    point->m_contact.m_normal = way;
                    if (waySquared > FLT_EPSILON) {
                        point->m_contact.m_normal.normalize3();
                    } else {
                        point->m_contact.m_normal = first.m_normal;
                    }
                    point->m_contact.m_position = cornerA;
                    point->m_contact.m_position.addMul(radiusB - length, point->m_contact.m_normal);
                    point->m_contact.m_position(3) = length - cornerRadiusSum;
                }
            }
        next:
            if (i == 1) {
                break;
            }
            point++;
            cornerA = endA;
            cornerB = endsB[1];
            alongB = lengthSquaredB - alongB - dotAB;
            alongA = lengthSquaredA - alongA - dotAB;
            i++;
            mask = 5;
            directionA.setNeg4(directionA);
            directionB.setNeg4(directionB);
        }
    }
}
