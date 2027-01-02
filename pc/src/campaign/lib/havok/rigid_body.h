// rigid_body.h -- hkEntity and hkRigidBody, the bodies of the world
//
// hkRigidBody is a name in the library's type table (class description at 0x1131b928). The names of
// the members are taken from its construction record where that has them, the others are invented.
#ifndef CAMPAIGN_LIB_HAVOK_RIGID_BODY_H
#define CAMPAIGN_LIB_HAVOK_RIGID_BODY_H

#include "deactivator.h"
#include "hk_array.h"
#include "hk_inline_array.h"
#include "hk_math.h"
#include "motion.h"
#include "world_object.h"

class hkAction;
class hkConstraint;
class hkContactListener;
class hkEntity;
class hkEntityActivationListener;
class hkEntityListener;
class hkShape;
class hkSimulationIsland;
class hkWorld;

// How a body meets others.
class hkMaterial {
public:
    hkMaterial() // 0x5501d0
    {
        m_friction = 0.5f;
        m_restitution = 0.4f;
    }

    int getQuality() const { return m_quality; }                        // 0x550200
    void setQuality(int quality) { m_quality = (char)quality; }         // 0x5501f0

    char m_quality;
    hkReal m_friction;
    hkReal m_restitution;
};

class hkEntityCinfo : public hkWorldObjectCinfo {
public:
    hkEntityCinfo(); // 0x563560

    char m_quality;
    short unk_1a;
};

// Tells the listeners, constraints and actions of a body that it goes away.
void tellEntityDeleted(hkEntity* entity); // 0x563600

// A body in the world. hkEntity is a name in the library's class table.
class hkEntity : public hkWorldObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_ENTITY)

    hkEntity(const hkEntityCinfo& info); // 0x5505e0
    virtual ~hkEntity();                 // 0x550680
    virtual const hkClass* getClass() const { return &s_class; } // 0x563550

    void getCinfo(hkEntityCinfo& info) const;        // 0x550240
    void updateFromCinfo(const hkEntityCinfo& info); // 0x550530

    // Whether the group of bodies to which this one belongs is simulated.
    hkBool isActive() const; // 0x54fa30
    void activate();         // 0x54fa50
    void deactivate();       // 0x54fa80
    void addAction(hkAction* action);
    void removeAction(hkAction* action); // 0x54fe00
    void addEntityListener(hkEntityListener* listener);    // 0x550310
    void removeEntityListener(hkEntityListener* listener); // 0x54fea0
    // The same for a listener that may be in the list already, or may not be there.
    __forceinline void startListening(hkEntityListener* listener)
    {
        if (m_entityListeners.indexOf(listener) < 0) {
            addEntityListener(listener);
        }
    }
    __forceinline void stopListening(hkEntityListener* listener)
    {
        if (m_entityListeners.indexOf(listener) >= 0) {
            removeEntityListener(listener);
        }
    }

    // A push wakes the body. Retail has both a copy of applyForce and applyTorque and their text in
    // other callers.
    void activateIfNeeded()
    {
        if (!isActive() && m_simulationIsland) {
            activate();
        }
    }
    void applyPointImpulse(const hkVector4& impulse, const hkVector4& point)
    {
        activateIfNeeded();
        m_motion->applyPointImpulse(impulse, point);
    }
    void applyAngularImpulse(const hkVector4& impulse)
    {
        activateIfNeeded();
        m_motion->applyAngularImpulse(impulse);
    }
    void applyForce(const hkVector4& force, const hkVector4& point) // 0x57a740
    {
        activateIfNeeded();
        m_motion->applyForce(force, point);
    }
    void applyTorque(const hkVector4& torque) // 0x571850
    {
        activateIfNeeded();
        m_motion->applyTorque(torque);
    }
    // A fixed body in a world stays where it is.
    void setPositionAndRotation(const hkVector4& position, const hkQuaternion& rotation)
    {
        activateIfNeeded();
        if (!m_isFixed || !m_world) {
            m_motion->setPositionAndRotation(position, rotation);
        }
    }
    void setLinearVelocity(const hkVector4& velocity)
    {
        activateIfNeeded();
        m_motion->setLinearVelocity(velocity);
    }
    void setAngularVelocity(const hkVector4& velocity)
    {
        activateIfNeeded();
        m_motion->setAngularVelocity(velocity);
    }
    hkReal getMass() const { return m_motion->getMass(); }
    const hkTransform& getTransform() const { return m_motion->m_state.m_transform; }
    const hkQuaternion& getRotation() const { return m_motion->m_rotation; }
    hkBool isFixed() const { return m_isFixed; }
    void getPointVelocity(const hkVector4& point, hkVector4& velocity) const
    {
        m_motion->getPointVelocity(point, velocity);
    }

    // Drops the empty places in the lists of listeners, constraints and actions.
    void compactLists();       // 0x554c70
    void compactConstraints(); // 0x554b90
    void compactActions();     // 0x554c00

    static hkClass s_class;  // 0x1131bc48

    hkMotion* m_motion;
    hkBool m_isFixed;
    hkSimulationIsland* m_simulationIsland;
    hkMaterial m_material;
    hkRigidBodyDeactivator* m_deactivator;
    int m_indexInIsland;
    short unk_5c;
    hkInlineArray<hkContactListener*, 1> m_contactListeners;
    hkArray<hkEntityActivationListener*> m_activationListeners;
    hkArray<hkEntityListener*> m_entityListeners;
    hkArray<hkConstraint*> m_constraints;
    hkArray<hkAction*> m_actions;
};

// What a body is made of. The names of the members are invented.
class hkRigidBodyCinfo : public hkEntityCinfo {
public:
    hkRigidBodyCinfo(); // 0x55add0

    hkVector4 m_position;
    hkQuaternion m_rotation;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkMatrix3 m_inertia;
    hkVector4 m_centerOfMass;
    hkReal m_mass;
    hkReal m_linearDamping;
    hkReal m_angularDamping;
    hkReal m_friction;
    hkReal m_restitution;
    char m_motionType;      // One of hkMotion::Type.
    char m_deactivatorType; // One of hkRigidBodyDeactivator::Type.
};

class hkRigidBody : public hkEntity {
public:
    hkRigidBody(const hkRigidBodyCinfo& info); // 0x55a680
    virtual ~hkRigidBody();                    // 0x559b40
    virtual const hkClass* getClass() const { return &s_class; } // 0x55ad10

    void getCinfo(hkRigidBodyCinfo& info) const;        // 0x55a2a0
    void updateFromCinfo(const hkRigidBodyCinfo& info); // 0x55acd0
    hkRigidBodyDeactivator* getDeactivator() const { return m_deactivator; } // 0x559fe0
    int getDeactivatorType() const
    {
        return m_deactivator ? m_deactivator->getType() : hkRigidBodyDeactivator::TYPE_FAKE;
    }
    void updateMotionFromCinfo(const hkRigidBodyCinfo& info); // 0x55abc0

    // Gives a body without a shape one while it is outside of the world.
    hkBool setShape(hkShape* shape); // 0x55a7b0
    void setMotionType(int type);    // 0x55a900

    static hkClass s_class;  // 0x1131b928

private:
    void setDeactivator(hkRigidBodyDeactivator* deactivator) // 0x559fb0
    {
        if (deactivator) {
            deactivator->addReference();
        }
        if (m_deactivator) {
            m_deactivator->removeReference();
        }
        m_deactivator = deactivator;
    }
    void setDeactivatorType(int type); // 0x55a400
    void updateObjectRadius();         // 0x55a4b0
    void updateDeactivator();          // 0x55a590
};

#endif // CAMPAIGN_LIB_HAVOK_RIGID_BODY_H
