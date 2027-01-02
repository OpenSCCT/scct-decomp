// height_field_agent_views.h -- a height field as its collision agent sees it, and the agent
//
// The names of the classes and their members are invented, except hkHeightFieldShape, which has a type description.
#ifndef CAMPAIGN_LIB_HAVOK_HEIGHT_FIELD_AGENT_VIEWS_H
#define CAMPAIGN_LIB_HAVOK_HEIGHT_FIELD_AGENT_VIEWS_H

#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "hk_stack_array.h"

// A hit of a ray: the normal and how far along the ray it is.
struct hkShapeRayCastOutput {
    hkVector4 m_normal;
    int m_shapeKey;
    hkReal m_hitFraction;
};

// Takes the hits of a ray.
class hkRayHitCollector {
public:
    hkRayHitCollector() : m_earlyOutHitFraction(1.0f) {}
    virtual void addRayHit(const hkCollisionBody& body, const hkShapeRayCastOutput& hit) = 0;

    // A hit farther along the ray is of no use.
    hkReal m_earlyOutHitFraction;
};

// VIEW: hkHeightFieldShape, to be joined with shapes.h
//
// A surface that is asked about many spheres at once.
class hkHeightFieldShape : public hkShape {
public:
    struct CollideSpheresInput {
        const hkVector4* m_spheres;
        int m_numSpheres;
        hkReal m_tolerance;
    };
    // The path of the middle of a sphere.
    struct SphereCastInput {
        SphereCastInput() : m_filter(0) {}

        hkVector4 m_from;
        hkVector4 m_to;
        int m_filterInfo;
        const void* m_filter;
        __declspec(align(16)) hkReal m_radius;
        hkReal m_maxPenetration;
    };

    // Gives the normal and the distance for each sphere.
    virtual void collideSpheres(const CollideSpheresInput& input, hkVector4* planes) const = 0;
    virtual void castSphere(const SphereCastInput& input, const hkCollisionBody& body,
                            hkRayHitCollector& collector) const = 0;
};

// VIEW: part of hkHeightFieldAgent, to be joined with height_field_agent.cpp
//
// The contacts of a shape made of spheres and a height field: one for each sphere.
class hkHeightFieldAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkHeightFieldAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                       hkContactManager* manager);

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector)
    {
        findPenetrations(bodyA, bodyB, input, collector);
    }
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector)
    {
        findClosestPoints(bodyA, bodyB, input, collector);
    }
    virtual void linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                            const hkLinearCastInput& input, hkPointCollector& collector,
                            hkPointCollector* startCollector)
    {
        findCastContacts(bodyA, bodyB, input, collector, startCollector);
    }
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup();

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    static void findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector);

    // For each sphere; 0xffff without a contact.
    hkArray<unsigned short> m_contactIds;
};

#endif // CAMPAIGN_LIB_HAVOK_HEIGHT_FIELD_AGENT_VIEWS_H
