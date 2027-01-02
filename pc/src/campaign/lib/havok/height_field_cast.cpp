// height_field_cast.cpp -- casts the spheres of a shape against a height field
//
// The names are invented.
#include "height_field_agent_views.h"

// Gives the hits of one sphere to the collector of a cast.
class hkSphereCastCollector : public hkRayHitCollector {
public:
    hkSphereCastCollector(const hkCollisionBody& body, const hkVector4& path, hkPointCollector& collector);
    virtual void addRayHit(const hkCollisionBody& body, const hkShapeRayCastOutput& hit);

    // The middle of the sphere at the start, in the world.
    hkVector4 m_center;
    hkReal m_radius;
    hkVector4 m_path;
    const hkCollisionBody& m_body;
    hkPointCollector& m_collector;
};

// Takes the body of the spheres and its path. The name is invented.
hkSphereCastCollector::hkSphereCastCollector(const hkCollisionBody& body, const hkVector4& path,
                                             hkPointCollector& collector)
    : m_path(path), m_body(body), m_collector(collector)
{
}

// Makes a contact point of a hit: the surface point of the sphere where it is then. The name is invented.
void hkSphereCastCollector::addRayHit(const hkCollisionBody& body, const hkShapeRayCastOutput& hit)
{
    hkBodyContactPoint event(m_body, body);
    hkContactPoint& contact = event.m_contact;
    const hkReal& fraction = hit.m_hitFraction;
    contact.m_position = m_center;
    contact.m_position.addMul(fraction, m_path);
    contact.m_normal.setRotatedInline(body.m_motion->m_transform.m_rotation, hit.m_normal);
    contact.m_position.addMul(-m_radius, contact.m_normal);
    contact.m_position(3) = hit.m_hitFraction;
    m_collector.addPoint(event);
    hkReal nearest = m_collector.m_earlyOutDistance;
    hkReal old = m_earlyOutHitFraction;
    m_earlyOutHitFraction = nearest < old ? nearest : old;
}

// Casts all spheres along the path. The name is invented.
void hkHeightFieldAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkLinearCastInput& input, hkPointCollector& collector,
                                          hkPointCollector* startCollector)
{
    HK_TIMER_LIST_BEGIN("HeightField");
    if (startCollector) {
        findClosestPoints(bodyA, bodyB, input, *startCollector);
    }

    HK_TIMER_SPLIT("GetSpheres");
    const hkSphereRepShape* sphereShape = static_cast<const hkSphereRepShape*>(bodyA.m_shape);
    const hkHeightFieldShape* heightField = static_cast<const hkHeightFieldShape*>(bodyB.m_shape);
    hkTransform relative;
    relative.setMulInverseMul(bodyB.m_motion->m_transform, bodyA.m_motion->m_transform);
    hkSphereRepShape::SpheresInfo info;
    sphereShape->getSpheresInfo(info);
    int numSpheres = info.m_numSpheres;
    hkVector4* buffer = hkAllocateStack<hkVector4>(numSpheres);
    // FAKEMATCH: one vector; retail adds it as a part of something larger.
    hkVector4 paths[1];
    hkVector4& path = paths[0];
    path.setInverseRotatedInline(bodyB.m_motion->m_transform.m_rotation, input.m_path);
    const hkVector4* spheres = sphereShape->getSpheres(buffer);

    HK_TIMER_SPLIT("CastSpheres");
    {
        hkHeightFieldShape::SphereCastInput castInput;
        castInput.m_maxPenetration = input.m_maxPenetration;
        hkSphereCastCollector sphereCollector(bodyA, input.m_path, collector);
        for (int i = 0; i < numSpheres; ++i, ++spheres) {
            const hkVector4& sphere = *spheres;
            castInput.m_from.setTransformed(relative, sphere);
            castInput.m_radius = sphere(3);
            castInput.m_to.setAdd(castInput.m_from, path);
            sphereCollector.m_center.setTransformed(bodyA.m_motion->m_transform, sphere);
            sphereCollector.m_radius = sphere(3);
            heightField->castSphere(castInput, bodyB, sphereCollector);
        }
    }
    hkDeallocateStack(buffer, numSpheres);
    HK_TIMER_LIST_END();
}

