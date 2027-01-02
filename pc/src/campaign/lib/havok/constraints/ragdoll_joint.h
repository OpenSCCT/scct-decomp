// ragdoll_joint.h -- a joint of a limb: it bends in a cone and twists, with or without motors
//
// The class name and the members of the construction record are names in the library's class table
// (0x1131bb58, 0x1131bb08). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_RAGDOLL_JOINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_RAGDOLL_JOINT_H

#include "constraint.h"
#include "joint_rows.h"
#include "motors.h"

// VIEW: hkRagdollConstraint with its members, to be joined with ragdoll_constraint.h
class hkRagdollConstraint : public hkRigidConstraint {
public:
    static hkClass s_class; // 0x1131bb58

    enum { NUM_RESULTS = 9 };

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkVector4 m_planeAxisInA;
        hkVector4 m_planeAxisInB;
        hkVector4 m_twistAxisInA;
        hkVector4 m_twistAxisInB;
        hkReal m_coneMinAngle;
        hkReal m_planeMinAngle;
        hkReal m_planeMaxAngle;
        hkReal m_twistMinAngle;
        hkReal m_twistMaxAngle;
        hkReal m_maxFrictionTorque;
    };

    hkRagdollConstraint(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() { return m_results; }
    virtual int getNumResults() const { return NUM_RESULTS; }
    // Whether the members make sense.
    virtual hkBool needsCallback() const;
    virtual int getType() const { return 7; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    // What the constructor and updateFromCinfo have in common.
    void setFromCinfo(const Cinfo& cinfo);
    // The axes of the joint in each body: twist, plane, and the one at right angles to both.
    void getBasisInA(hkRotation& basis) const;
    void getBasisInB(hkRotation& basis) const;
    // The limits of the cone and of the plane.
    void addConeAndPlaneLimits(const hkVector4& twistAxisA, const hkVector4& twistAxisB, const hkVector4& planeAxisB,
        const hkConstraintInput& input, hkConstraintOutput& output);

    hkVector4 m_pivotInA;
    hkVector4 m_planeAxisInA;
    hkVector4 m_twistAxisInA;
    hkVector4 m_pivotInB;
    hkVector4 m_planeAxisInB;
    hkVector4 m_twistAxisInB;
    hkReal m_coneMinAngle;
    hkReal m_planeMinAngle;
    hkReal m_planeMaxAngle;
    hkReal m_twistMinAngle;
    hkReal m_twistMaxAngle;
    hkReal m_maxFrictionTorque;
    hkConstraintResult m_results[NUM_RESULTS];
};

// A limb that motors move.
class hkPoweredRagdollConstraint : public hkRagdollConstraint {
public:
    static hkClass s_class; // 0x1131bb08

    struct Cinfo : public hkRagdollConstraint::Cinfo {
        Cinfo();

        hkMotorController* m_twistMotor;
        hkMotorController* m_coneMotor;
        hkMotorController* m_planeMotor;
        hkBool m_autoComputeTargetFrameB;
        hkRotation m_targetFrameAinB;
    };

    hkPoweredRagdollConstraint(const Cinfo& cinfo);
    virtual ~hkPoweredRagdollConstraint();
    virtual const hkClass* getClass() const;
    virtual int getType() const { return 5; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void setFromCinfo(const Cinfo& cinfo);
    hkMotorController* getTwistMotor() const;
    void setTwistMotor(hkMotorController* motor);
    hkMotorController* getConeMotor() const;
    void setConeMotor(hkMotorController* motor);
    hkMotorController* getPlaneMotor() const;
    void setPlaneMotor(hkMotorController* motor);
    void getTargetFrameAinB(hkRotation& frame) const;
    void setTargetFrameAinB(const hkRotation& frame);
    // Takes the turn from body A to body B that the motors shall bring about.
    void setTargetRotation(const hkRotation& rotation);

    hkMotorController* m_twistMotor;
    hkMotorController* m_coneMotor;
    hkMotorController* m_planeMotor;
    hkRotation m_targetFrameAinB;
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_RAGDOLL_JOINT_H
