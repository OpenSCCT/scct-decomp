// solver_body.h -- what the constraint solver knows of a moving body
//
// Each motion fills one and reads the velocities back. The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SOLVER_BODY_H
#define CAMPAIGN_LIB_HAVOK_SOLVER_BODY_H

#include "hk_math.h"

struct hkSolverBody {
    enum { TYPE_MOTION = 2 };

    const hkVector4& getCenterOfMass() const { return m_centerOfMass; }      // 0x712bf0
    const hkRotation& getWorldToInertia() const { return m_worldToInertia; } // 0x712c00

    // A body that nothing moves.
    __forceinline void setFixed()
    {
        m_type = TYPE_MOTION;
        m_inverseInertia.setZero();
        m_linearVelocity.setZero();
        m_angularVelocity.setZero();
        m_centerOfMass.setZero();
        m_worldToInertia.setZero();
    }
    void setFixedBody(); // 0x56a9e0

    signed char m_type;
    int unk_04[2];
    // The inertia is the same about every axis, so directions need no turn.
    hkBool m_isInertiaRound;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity; // about the axes of the inertia
    hkVector4 m_inverseInertia;  // w is the inverse of the mass.
    hkVector4 m_centerOfMass;
    hkRotation m_worldToInertia;
};

// The same memory after the solver: the velocities that the bodies keep stand apart from those that move them.
struct hkSolvedBody {
    int unk_00[4];
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkVector4 unk_30;
    hkVector4 m_linearVelocitySum;
    hkVector4 m_angularVelocitySum;
    hkVector4 unk_60[2];
};

#endif // CAMPAIGN_LIB_HAVOK_SOLVER_BODY_H
