// rigid_body.h -- hkRigidBody and its motion, as far as the vehicles use them
//
// hkRigidBody is a name in the library's type table (class description at 0x1131b928). The names of the members are
// taken from its construction record where that has them, the others are invented.
#ifndef CAMPAIGN_LIB_HAVOK_RIGID_BODY_H
#define CAMPAIGN_LIB_HAVOK_RIGID_BODY_H

#include "hk_math.h"
#include "hk_serializable.h"

class hkAction;

// How a body moves: its mass, velocities and place.
class hkMotion : public hkSerializable {
public:
    // The names of the virtual functions are guesses from what their callers pass and do with the result.
    virtual void unk_14() = 0;
    virtual void unk_18() = 0;
    virtual void unk_1c() = 0;
    virtual void unk_20() = 0;
    virtual void getInertiaLocal(hkMatrix3& inertia) const = 0;
    virtual void unk_28() = 0;
    virtual void unk_2c() = 0;
    virtual void unk_30() = 0;
    virtual void unk_34() = 0;
    virtual void unk_38() = 0;
    virtual void unk_3c() = 0;
    virtual void unk_40() = 0;
    virtual void unk_44() = 0;
    virtual void unk_48() = 0;
    virtual void unk_4c() = 0;
    virtual void unk_50() = 0;
    virtual void unk_54() = 0;
    virtual void getPointVelocity(const hkVector4& point, hkVector4& velocity) const = 0;
    virtual void unk_5c() = 0;
    virtual void applyPointImpulse(const hkVector4& impulse, const hkVector4& point) = 0;
    virtual void applyAngularImpulse(const hkVector4& impulse) = 0;
    virtual void applyForce(const hkVector4& force, const hkVector4& point) = 0;
    virtual void unk_6c() = 0;
    virtual void applyTorque(const hkVector4& torque) = 0;

    hkReal getMass() const
    {
        hkReal invMass = m_invMass;
        if (invMass == 0.0f) {
            return 0.0f;
        }
        return 1.0f / invMass;
    }

    int unk_08[9];
    hkReal m_invMass;
    hkQuaternion m_rotation;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    int unk_60[8];
    hkTransform m_transform;
};

// A body in the world. hkEntity is a name in the library's class table.
class hkEntity : public hkSerializable {
public:
    // Whether the group of bodies to which this one belongs is simulated.
    hkBool isActive() const; // 0x54fa30
    void activate();         // 0x54fa50
    void deactivate();       // 0x54fa80
    void addAction(hkAction* action);
    void removeAction(hkAction* action); // 0x54fe00

    // A push wakes the body. Retail has both a copy of applyForce and applyTorque and their text in other callers.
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
    const hkTransform& getTransform() const { return m_motion->m_transform; }
    const hkQuaternion& getRotation() const { return m_motion->m_rotation; }
    hkBool isFixed() const { return m_isFixed; }
    void getPointVelocity(const hkVector4& point, hkVector4& velocity) const
    {
        m_motion->getPointVelocity(point, velocity);
    }

    int unk_08[13];
    hkMotion* m_motion;
    hkBool m_isFixed;
    void* m_simulationIsland;
};

class hkRigidBody : public hkEntity {
};

#endif // CAMPAIGN_LIB_HAVOK_RIGID_BODY_H
