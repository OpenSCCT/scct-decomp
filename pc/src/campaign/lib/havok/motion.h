// motion.h -- hkMotion: how a body moves, its mass, velocities and place, and the kinds of motion
//
// The names are invented unless something else is said.
#ifndef CAMPAIGN_LIB_HAVOK_MOTION_H
#define CAMPAIGN_LIB_HAVOK_MOTION_H

#include "collision.h"
#include "hk_math.h"
#include "solver_body.h"
#include "step_info.h"

// The turn of b followed by that of a.
inline void hkQuaternion::setMul(const hkQuaternion& a, const hkQuaternion& b)
{
    m_vector.setCross(a.m_vector, b.m_vector);
    m_vector.addMul(a.m_vector(3), b.m_vector);
    m_vector.addMul(b.m_vector(3), a.m_vector);
    m_vector(3) = a.m_vector(3) * b.m_vector(3) - a.m_vector.dot3(b.m_vector);
}

inline void hkQuaternion::renormalize()
{
    normalize();
}

// What the memory manager counts a motion as.
enum { HK_USE_MOTION = 0x29 };

class hkMotion : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_MOTION)

    enum Type {
        TYPE_DYNAMIC = 1, // Stands for a sphere or a box, whichever the inertia asks for.
        TYPE_SPHERE = 2,
        TYPE_STABILIZED_SPHERE = 3,
        TYPE_BOX = 4,
        TYPE_STABILIZED_BOX = 5,
        TYPE_KEYFRAMED = 6, // It moves with its velocities, but nothing changes them.
        TYPE_FIXED = 7
    };

    hkMotion(const hkVector4& position, const hkQuaternion& rotation); // 0x559e50

    virtual void step(const hkStepInfo& stepInfo) = 0;
    virtual void applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity) = 0;
    // Both return where the next body stands.
    virtual hkSolverBody* buildSolverBody(const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body) = 0;
    virtual hkSolvedBody* readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body) = 0;
    virtual int getSizeOfSolverBody() const = 0;
    virtual int getType() const = 0;
    virtual void setMass(hkReal mass);
    virtual void setInverseMass(hkReal invMass);
    virtual void getInertiaLocal(hkMatrix3& inertia) const = 0;
    virtual void getInertiaWorld(hkMatrix3& inertia) const = 0;
    virtual void setInertiaLocal(const hkMatrix3& inertia) = 0;
    virtual void setInverseInertiaLocal(const hkMatrix3& invInertia) = 0;
    virtual void getInverseInertiaLocal(hkMatrix3& invInertia) const = 0;
    virtual void getInverseInertiaWorld(hkMatrix3& invInertia) const = 0;
    virtual void setCenterOfMassLocal(const hkVector4& center);
    virtual void setPosition(const hkVector4& position);
    virtual void setRotation(const hkQuaternion& rotation);
    virtual void setPositionAndRotation(const hkVector4& position, const hkQuaternion& rotation);
    virtual void setTransform(const hkTransform& transform);
    virtual void setLinearVelocity(const hkVector4& velocity);
    virtual void setAngularVelocity(const hkVector4& velocity);
    virtual void getPointVelocity(const hkVector4& point, hkVector4& velocity) const;
    virtual void applyLinearImpulse(const hkVector4& impulse);
    virtual void applyPointImpulse(const hkVector4& impulse, const hkVector4& point) = 0;
    virtual void applyAngularImpulse(const hkVector4& impulse) = 0;
    virtual void applyForce(const hkVector4& force, const hkVector4& point) = 0;
    virtual void applyLinearForce(const hkVector4& force) = 0;
    virtual void applyTorque(const hkVector4& torque) = 0;
    // Goes back to the part time of the last step and on with the old velocities.
    virtual void moveToTime(hkReal time, hkReal deltaTime) = 0;
    virtual void copyTo(hkMotion& motion) const;

    const hkVector4& getPosition() const { return m_state.m_transform.m_translation; }
    hkReal getMass() const
    {
        hkReal invMass = m_centerOfMassLocal(3);
        if (invMass == 0.0f) {
            return 0.0f;
        }
        return 1.0f / invMass;
    }

    int unk_08;
    hkReal m_objectRadius; // how far the shape reaches from the centre of mass
    hkReal m_inverseInertia; // the same about every axis, or -1 for a box
    hkReal m_linearDamping;
    hkReal m_angularDamping;
    int unk_1c;
    hkVector4 m_centerOfMassLocal; // w is the inverse of the mass.
    hkQuaternion m_rotation;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    // Its first centre has the way of the farthest point in the last step in w, the second one has the part of the step
    // that is done.
    hkMotionState m_state;

protected:
    __forceinline void setPositionAndRotationInline(const hkVector4& position, const hkQuaternion& rotation)
    {
        m_state.m_centerBefore(3) += 1000000.0f;
        m_rotation = rotation;
        hkTransform& transform = m_state.m_transform;
        transform.m_rotation.set(m_rotation);
        transform.m_translation = position;
        m_state.m_centerAfter.setTransformedPoint(m_state.m_transform, m_centerOfMassLocal);
        m_state.m_centerAfter(3) = 0.0f;
    }
    // Adds a part of the velocities to the place. The transform is not yet touched.
    __forceinline void moveCenterAndRotation(const hkReal& time, const hkVector4& linear, const hkVector4& angular)
    {
        m_state.m_centerBefore = m_state.m_centerAfter;
        m_state.m_centerAfter.addMul(time, linear);
        {
            hkReal speed = (hkReal)sqrt(angular.dot3(angular));
            m_state.m_centerBefore(3) = speed * m_objectRadius * time;
        }
        {
            hkQuaternion halfTurn;
            halfTurn.m_vector.set(angular(0) * 0.5f, angular(1) * 0.5f, angular(2) * 0.5f);
            hkQuaternion change;
            change.setMul(halfTurn, m_rotation);
            m_rotation.m_vector.addMul(time, change.m_vector);
            m_rotation.renormalize();
        }
        m_state.m_transform.m_rotation.set(m_rotation);
    }
    __forceinline void integrate(const hkReal& time, const hkVector4& linear, const hkVector4& angular)
    {
        moveCenterAndRotation(time, linear, angular);
        {
            hkVector4 position;
            hkVector4 shift;
            shift.setRotated(m_rotation, m_centerOfMassLocal);
            position.setSub(m_state.m_centerAfter, shift);
            m_state.m_transform.m_translation = position;
        }
        m_state.m_centerAfter(3) = 1.0f;
    }
    // The same with the turn written out.
    __forceinline void integrateInline(const hkReal& time, const hkVector4& linear, const hkVector4& angular)
    {
        moveCenterAndRotation(time, linear, angular);
        {
            hkVector4 position;
            hkVector4 shift;
            const hkTransform& transform = m_state.m_transform;
            shift.setRotatedInline(transform.m_rotation, m_centerOfMassLocal);
            position.setSub3(m_state.m_centerAfter, shift);
            m_state.m_transform.m_translation = position;
        }
        m_state.m_centerAfter(3) = 1.0f;
    }
    __forceinline void integrateInline(const hkStepInfo& stepInfo)
    {
        integrateInline(stepInfo.m_deltaTime, m_linearVelocity, m_angularVelocity);
    }
};

// Moves with its velocities as if its mass had no end.
class hkKeyframedMotion : public hkMotion {
public:
    hkKeyframedMotion(const hkVector4& position, const hkQuaternion& rotation);

    void stepAlone(const hkStepInfo& stepInfo); // 0x5688d0
    hkMotion* getSavedMotion() const; // 0x568500

    virtual void step(const hkStepInfo& stepInfo);
    virtual void applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity);
    virtual hkSolverBody* buildSolverBody(const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body);
    virtual hkSolvedBody* readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body);
    virtual int getSizeOfSolverBody() const;
    virtual int getType() const;
    virtual void getInertiaLocal(hkMatrix3& inertia) const;
    virtual void getInertiaWorld(hkMatrix3& inertia) const;
    virtual void setInertiaLocal(const hkMatrix3& inertia);
    virtual void setInverseInertiaLocal(const hkMatrix3& invInertia);
    virtual void getInverseInertiaLocal(hkMatrix3& invInertia) const;
    virtual void getInverseInertiaWorld(hkMatrix3& invInertia) const;
    virtual void applyLinearImpulse(const hkVector4& impulse);
    virtual void applyPointImpulse(const hkVector4& impulse, const hkVector4& point);
    virtual void applyAngularImpulse(const hkVector4& impulse);
    virtual void applyForce(const hkVector4& force, const hkVector4& point);
    virtual void applyLinearForce(const hkVector4& force);
    virtual void applyTorque(const hkVector4& torque);
    virtual void moveToTime(hkReal time, hkReal deltaTime);
    // Keeps the motion that the body has when it is free again.
    virtual void setSavedMotion(hkMotion* motion);

    hkMotion* m_savedMotion;
    int unk_c4[3];
};

// Never moves.
class hkFixedMotion : public hkKeyframedMotion {
public:
    hkFixedMotion(const hkVector4& position, const hkQuaternion& rotation);

    virtual void step(const hkStepInfo& stepInfo);
    virtual void applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity);
    virtual hkSolverBody* buildSolverBody(const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body);
    virtual hkSolvedBody* readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body);
    virtual int getSizeOfSolverBody() const;
    virtual int getType() const;
    virtual void getInertiaLocal(hkMatrix3& inertia) const;
    virtual void getInertiaWorld(hkMatrix3& inertia) const;
    virtual void setInertiaLocal(const hkMatrix3& inertia);
    virtual void setInverseInertiaLocal(const hkMatrix3& invInertia);
    virtual void getInverseInertiaLocal(hkMatrix3& invInertia) const;
    virtual void getInverseInertiaWorld(hkMatrix3& invInertia) const;
    virtual void applyLinearImpulse(const hkVector4& impulse);
    virtual void applyPointImpulse(const hkVector4& impulse, const hkVector4& point);
    virtual void applyAngularImpulse(const hkVector4& impulse);
    virtual void applyForce(const hkVector4& force, const hkVector4& point);
    virtual void applyLinearForce(const hkVector4& force);
    virtual void applyTorque(const hkVector4& torque);
    virtual void moveToTime(hkReal time, hkReal deltaTime);
    virtual void copyTo(hkMotion& motion) const;
    virtual void setSavedMotion(hkMotion* motion);
};

// Has the same inertia about every axis.
class hkSphereMotion : public hkMotion {
public:
    hkSphereMotion(const hkVector4& position, const hkQuaternion& rotation);

    void applyGravityAlone(const hkStepInfo& stepInfo, const hkVector4& gravity); // 0x569420
    void stepAlone(const hkStepInfo& stepInfo);                                   // 0x569a60
    void moveBy(hkReal time);                                                     // 0x56a0d0

    virtual void step(const hkStepInfo& stepInfo);
    virtual void applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity);
    virtual hkSolverBody* buildSolverBody(const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body);
    virtual hkSolvedBody* readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body);
    virtual int getSizeOfSolverBody() const;
    virtual int getType() const;
    virtual void getInertiaLocal(hkMatrix3& inertia) const;
    virtual void getInertiaWorld(hkMatrix3& inertia) const;
    virtual void setInertiaLocal(const hkMatrix3& inertia);
    virtual void setInverseInertiaLocal(const hkMatrix3& invInertia);
    virtual void getInverseInertiaLocal(hkMatrix3& invInertia) const;
    virtual void getInverseInertiaWorld(hkMatrix3& invInertia) const;
    virtual void applyPointImpulse(const hkVector4& impulse, const hkVector4& point);
    virtual void applyAngularImpulse(const hkVector4& impulse);
    virtual void applyForce(const hkVector4& force, const hkVector4& point);
    virtual void applyLinearForce(const hkVector4& force);
    virtual void applyTorque(const hkVector4& torque);
    virtual void moveToTime(hkReal time, hkReal deltaTime);

    hkVector4 m_force;
    hkVector4 m_torque;
    // The velocities of the last step.
    hkVector4 m_stepLinearVelocity;
    hkVector4 m_stepAngularVelocity;

protected:
    __forceinline void keepVelocities()
    {
        m_stepLinearVelocity = m_linearVelocity;
        m_stepAngularVelocity = m_angularVelocity;
    }
    __forceinline void applyGravityInline(const hkStepInfo& stepInfo, const hkVector4& gravity)
    {
        hkReal time = stepInfo.m_deltaTime;
        m_linearVelocity.addMul(time * m_centerOfMassLocal(3), m_force);
        m_linearVelocity.addMul(time, gravity);
        m_linearVelocity.setMul(hkMax(0.0f, 1.0f - time * m_linearDamping));
        m_force.setZero();
        m_angularVelocity.addMul(time * m_inverseInertia, m_torque);
        m_torque.setZero();
        m_angularVelocity.setMul(hkMax(0.0f, 1.0f - time * m_angularDamping));
    }
    __forceinline void moveByInline(hkReal time)
    {
        integrate(time, m_stepLinearVelocity, m_stepAngularVelocity);
    }
};

// Takes its velocities from the solver alone.
class hkStabilizedSphereMotion : public hkSphereMotion {
public:
    hkStabilizedSphereMotion(const hkVector4& position, const hkQuaternion& rotation);

    void stepAlone(const hkStepInfo& stepInfo); // 0x56a590

    virtual hkSolvedBody* readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body);
    virtual int getType() const;
};

// Has an inertia of its own about each of the three axes.
class hkBoxMotion : public hkMotion {
public:
    hkBoxMotion(const hkVector4& position, const hkQuaternion& rotation);

    void applyGravityAlone(const hkStepInfo& stepInfo, const hkVector4& gravity); // 0x56bca0
    void stepAlone(const hkStepInfo& stepInfo);                                   // 0x56b8c0
    void moveBy(hkReal time);                                                     // 0x56c540

    virtual void step(const hkStepInfo& stepInfo);
    virtual void applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity);
    virtual hkSolverBody* buildSolverBody(const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body);
    virtual hkSolvedBody* readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body);
    virtual int getSizeOfSolverBody() const;
    virtual int getType() const;
    virtual void setMass(hkReal mass);
    virtual void setInverseMass(hkReal invMass);
    virtual void getInertiaLocal(hkMatrix3& inertia) const;
    virtual void getInertiaWorld(hkMatrix3& inertia) const;
    virtual void setInertiaLocal(const hkMatrix3& inertia);
    virtual void setInverseInertiaLocal(const hkMatrix3& invInertia);
    virtual void getInverseInertiaLocal(hkMatrix3& invInertia) const;
    virtual void getInverseInertiaWorld(hkMatrix3& invInertia) const;
    virtual void applyPointImpulse(const hkVector4& impulse, const hkVector4& point);
    virtual void applyAngularImpulse(const hkVector4& impulse);
    virtual void applyForce(const hkVector4& force, const hkVector4& point);
    virtual void applyLinearForce(const hkVector4& force);
    virtual void applyTorque(const hkVector4& torque);
    virtual void moveToTime(hkReal time, hkReal deltaTime);

    // The velocities of the last step.
    hkVector4 m_stepLinearVelocity;
    hkVector4 m_stepAngularVelocity;
    hkVector4 m_inverseInertiaDiagonal; // w is the inverse of the mass.
    hkVector4 m_force;
    hkVector4 m_torque; // w is not 0 when there is one.

protected:
    __forceinline void keepVelocities()
    {
        m_stepLinearVelocity = m_linearVelocity;
        m_stepAngularVelocity = m_angularVelocity;
    }
    // The inertia stands along the axes of the body, so the impulse is turned to them and the result back.
    __forceinline void applyAngularImpulseInline(const hkVector4& impulse)
    {
        hkVector4 local;
        local.setInverseRotatedInline(m_state.m_transform.m_rotation, impulse);
        hkVector4 scaled;
        scaled.setMul4(local, m_inverseInertiaDiagonal);
        hkVector4 change;
        change.setRotatedInline(m_state.m_transform.m_rotation, scaled);
        m_angularVelocity.add(change);
    }
    __forceinline void applyGravityInline(const hkStepInfo& stepInfo, const hkVector4& gravity)
    {
        hkReal time = stepInfo.m_deltaTime;
        m_linearVelocity.addMul(time * m_centerOfMassLocal(3), m_force);
        m_linearVelocity.addMul(time, gravity);
        m_linearVelocity.setMul(hkMax(0.0f, 1.0f - time * m_linearDamping));
        m_force.setZero();
        if (m_torque(3) != 0.0f) {
            hkVector4 impulse;
            impulse.setMul(stepInfo.m_deltaTime, m_torque);
            hkBoxMotion::applyAngularImpulse(impulse);
            m_torque.setZero();
        }
        m_angularVelocity.setMul(hkMax(0.0f, 1.0f - time * m_angularDamping));
    }
};

// Takes its velocities from the solver alone.
class hkStabilizedBoxMotion : public hkBoxMotion {
public:
    hkStabilizedBoxMotion(const hkVector4& position, const hkQuaternion& rotation);

    void stepAlone(const hkStepInfo& stepInfo); // 0x56ad40

    virtual hkSolvedBody* readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body);
    virtual int getType() const;
};

#endif // CAMPAIGN_LIB_HAVOK_MOTION_H
