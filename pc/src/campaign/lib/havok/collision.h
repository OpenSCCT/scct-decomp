// collision.h -- what the collision agents of the Havok library take and give
//
// The names in this file are invented; the class descriptions of the library do not cover these types.
#ifndef CAMPAIGN_LIB_HAVOK_COLLISION_H
#define CAMPAIGN_LIB_HAVOK_COLLISION_H

#include <float.h>
#include "shapes.h"
#include "hk_array.h"
#include "timer_stream.h"

class hkCollisionDispatcher;
class hkShapeCollectionFilter;

class hkMotionState {
public:
    // The middle of the body before and after the step. The last number of the first one is how far a point of the body
    // can turn away in the step.
    hkVector4 m_centerBefore;
    hkVector4 m_centerAfter;
    hkTransform m_transform;
};

// A shape in the world.
class hkCollisionBody {
public:
    hkCollisionBody() {}
    // Another shape of a body.
    hkCollisionBody(const hkMotionState* motion, const hkCollisionBody* parent)
    {
        m_motion = motion;
        m_parent = parent;
    }
    // Takes a shape and the number it has in the shape of the parent.
    void setShape(const hkShape* shape, int shapeKey)
    {
        m_shape = shape;
        m_shapeKey = shapeKey;
    }
    // Takes a shape that stands for that of the parent, with the same number.
    void setShape(const hkShape* shape)
    {
        m_shapeKey = m_parent->m_shapeKey;
        m_shape = shape;
    }

    // The body itself, for a part of its shape.
    const hkCollisionBody* getRoot() const
    {
        const hkCollisionBody* body = this;
        while (body->m_parent != 0) {
            body = body->m_parent;
        }
        return body;
    }

    const hkShape* m_shape;
    // The number of the shape in the collection it is a part of.
    int m_shapeKey;
    const hkMotionState* m_motion;
    const hkCollisionBody* m_parent;
};

// The settings of the collision detection.
class hkCollisionSettings {
public:
    HK_SIZED_ALLOCATION(hkCollisionSettings, HK_USE_AGENT)

    hkCollisionSettings() // 0x550850
    {
        m_skipFarPairs = true;
        m_pointTolerance = 0.1f;
        m_maxSlide = 0.1f;
        m_weldTolerance = 0.0f;
        unk_14 = true;
        m_castTolerance = 0.01f;
        m_maxCastSteps = 20;
    }

    // Whether agents may skip a pair that cannot have met since the last search.
    hkBool m_skipFarPairs;
    // Points that are nearer to each other than this count as one.
    hkReal m_pointTolerance;
    // How far the two sides of a point may slide apart before it is dropped.
    hkReal m_maxSlide;
    // How far behind a plane a point may lie and still be left out.
    hkReal m_weldTolerance;
    // Planes with a smaller product of their normals are not taken for one another.
    hkReal m_maxWeldCosine;
    hkBool unk_14;
    hkReal m_castTolerance;
    int m_maxCastSteps;
};

class hkCollisionInput {
public:
    HK_SIZED_ALLOCATION(hkCollisionInput, HK_USE_AGENT)

    hkCollisionDispatcher* m_dispatcher;
    const hkShapeCollectionFilter* m_shapeFilter;
    hkReal m_tolerance;
    hkCollisionSettings* m_settings;
};

// The input of a cast: the first body moves along the path.
class hkLinearCastInput : public hkCollisionInput {
public:
    // The same cast with the second body moving.
    void setFlipped(const hkLinearCastInput& input)
    {
        static_cast<hkCollisionInput&>(*this) = input;
        m_path.setNeg(input.m_path);
        m_maxPenetration = input.m_maxPenetration;
        m_extraTolerance = input.m_extraTolerance;
    }

    hkVector4 m_path;
    hkReal m_maxPenetration;
    hkReal m_extraTolerance;
};

// A point on the second body with the distance in w, and the normal from there to the first body.
class hkContactPoint {
public:
    // The same contact with the two bodies the other way round. The point moves along the given direction.
    __forceinline void setFlipped(const hkContactPoint& contact, const hkVector4& direction)
    {
        const hkReal& distance = contact.m_position(3);
        m_position = contact.m_position;
        m_position.addMul(distance, direction);
        m_position(3) = distance;
        m_normal.setNeg(contact.m_normal);
    }

    hkVector4 m_position;
    hkVector4 m_normal;
};

// A contact point and its two bodies.
class hkBodyContactPoint {
public:
    hkBodyContactPoint() {}
    hkBodyContactPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB)
    {
        m_bodyA = &bodyA;
        m_bodyB = &bodyB;
    }
    hkBodyContactPoint(const hkContactPoint& contact, const hkCollisionBody& bodyA, const hkCollisionBody& bodyB)
    {
        m_contact = contact;
        m_bodyA = &bodyA;
        m_bodyB = &bodyB;
    }

    hkContactPoint m_contact;
    const hkCollisionBody* m_bodyA;
    const hkCollisionBody* m_bodyB;
};

// Takes the closest points of two bodies.
class hkPointCollector {
public:
    hkPointCollector() : m_earlyOutDistance(FLT_MAX) {}
    virtual ~hkPointCollector() {}
    virtual void addPoint(const hkBodyContactPoint& point) = 0;

    HK_SIZED_ALLOCATION(hkPointCollector, HK_USE_AGENT)

    // Points farther away than this are of no use.
    hkReal m_earlyOutDistance;
};

// Takes pairs of bodies that penetrate each other.
class hkPenetrationCollector {
public:
    hkPenetrationCollector() : m_earlyOut(false) {}
    virtual ~hkPenetrationCollector() {}
    virtual void addPair(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB) = 0;

    HK_SIZED_ALLOCATION(hkPenetrationCollector, HK_USE_AGENT)

    // No more pairs are needed.
    hkBool m_earlyOut;
};

// A contact point of a collision and the number the contact manager gave it.
class hkProcessPoint {
public:
    hkContactPoint m_contact;
    unsigned short m_contactId;
};

// What one step of the collision detection found.
class hkProcessResult {
public:
    hkArray<hkProcessPoint>* m_points;
};

class hkContactPointProperties;

// Keeps the contact points of a pair of bodies from step to step.
class hkContactManager : public hkBaseObject {
public:
    virtual unsigned short addContactPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkProcessPoint& point) = 0;
    virtual void removeContactPoint(unsigned short id) = 0;
    // Works on the contact points that a step has found.
    virtual void processContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                const hkCollisionInput& input, hkProcessResult& result) = 0;
    virtual void cleanup() = 0;
    // What is known of a point, or 0 when the manager keeps no points.
    virtual hkContactPointProperties* getProperties(unsigned short id) { return 0; } // 0x567280
    virtual hkContactPoint* getContactPoint(unsigned short id) { return 0; }         // 0x567290
    virtual void getAllIds(hkArray<unsigned short>& ids) {}                           // 0x5672a0
};

// Finds the contacts of one pair of bodies; one class for each pair of shape types.
class hkCollisionAgent : public hkBaseObject {
public:
    hkCollisionAgent(hkContactManager* manager) : m_manager(manager) {}

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector) = 0;
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector) = 0;
    virtual void linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                            const hkLinearCastInput& input, hkPointCollector& collector,
                            hkPointCollector* startCollector); // 0x541b70
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result) = 0;

    // Forgets the contact points and deletes the agent.
    virtual void cleanup() = 0;
    // True when linearCast exchanges the bodies. The name is invented.
    virtual hkBool flipsCast() { return false; } // 0x540820
    // Makes and deletes the agents for parts of the shapes after the collision filter changed. The name is invented.
    virtual void updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                              const hkCollisionInput& input) {} // 0x5174d0

    hkContactManager* m_manager;

    // The cast of two convex shapes, by the function for closest points the dispatcher has for them (0x541760).
    static void findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector);
};

#endif // CAMPAIGN_LIB_HAVOK_COLLISION_H
