// joint_views.h -- the joints of the physics library with all that the actors of the game use of
// them
//
// The names of the members are those of the library's class table. setInBodySpace, getCinfo and
// updateFromCinfo have the names that lib/havok/constraints gives them.
#ifndef CAMPAIGN_PHYSICS_JOINT_VIEWS_H
#define CAMPAIGN_PHYSICS_JOINT_VIEWS_H

#include "../lib/havok/constraints/limited_hinge_constraint.h"
#include "../lib/havok/constraints/motors.h"

// Core.Object.HavokPointer: a pointer of the script classes to an object of the physics library,
// which starts at 0. The script gives the structure one number; that it knows what it points to is
// invented.
template<class T> struct THavokPointer {
    T *Object;

    THavokPointer() : Object(0) {}
    T *operator=(T *InObject) { return Object = InObject; }
    operator T *() const { return Object; }
    T *operator->() const { return Object; }
    T *&GetReference() { return Object; }
};

// VIEW: part of hkPrismaticConstraint, to be joined with lib/havok/constraints/prismatic_joint.h
class hkPrismaticConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();                                                // 0x55dbe0

        // Takes the rail as it lies in the bodies. 0xa2bb0
        void setInBodySpace(hkRigidBody *bodyA, hkRigidBody *bodyB, const hkVector4 &pivotA,
            const hkVector4 &pivotB, const hkVector4 &shaftA, const hkVector4 &shaftB,
            const hkVector4 &perpToShaftA, const hkVector4 &perpToShaftB);

        hkVector4  m_pivotInA;
        hkVector4  m_pivotInB;
        hkVector4  m_shaftInA;
        hkVector4  m_shaftInB;
        hkVector4  m_perpToShaftInB;
        hkRotation m_BtoAoffsetRotation;
        hkReal     m_minLimit;
        hkReal     m_maxLimit;
        hkReal     m_maxFrictionForce;
    };

    hkPrismaticConstraint(const Cinfo &cinfo);                  // 0x55d5d0
    virtual ~hkPrismaticConstraint();
    virtual const hkClass *getClass() const;
    virtual hkConstraintResult *getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput &input, hkConstraintOutput &output);
    virtual void getInfo(hkConstraintInfo &info) const;

    void getCinfo(Cinfo &cinfo) const;                          // 0x55d3a0
    void updateFromCinfo(const Cinfo &cinfo);                   // 0x55d680

    unsigned char unk_20[0xd0];
};

// VIEW: part of hkStiffSpringConstraint, to be joined with
// lib/havok/constraints/stiff_spring_joint.h
class hkStiffSpringConstraint : public hkRigidConstraint {
public:
    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();                                                // 0x55e040

        // Takes the points as they lie in the bodies, and the length from where the bodies are.
        // 0xa33e0
        void setInBodySpace(hkRigidBody *bodyA, hkRigidBody *bodyB, const hkVector4 &pivotA,
            const hkVector4 &pivotB);

        hkVector4 m_pivotInA;
        hkVector4 m_pivotInB;
        hkReal    m_springLength;
    };

    hkStiffSpringConstraint(const Cinfo &cinfo);                // 0x55df10
    virtual ~hkStiffSpringConstraint();
    virtual const hkClass *getClass() const;
    virtual hkConstraintResult *getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput &input, hkConstraintOutput &output);
    virtual void getInfo(hkConstraintInfo &info) const;

    unsigned char unk_20[0x30];
};

// VIEW: part of hkPoweredHingeConstraint, to be joined with
// lib/havok/constraints/limited_hinge_joint.h
class hkPoweredHingeConstraint : public hkLimitedHingeConstraint {
public:
    struct Cinfo : public hkLimitedHingeConstraint::Cinfo {
        Cinfo();                                                // 0x55d140

        hkMotorController *m_motor;
        hkBool             m_ignoreLimits;
        hkBool             m_motorActive;
    };

    hkPoweredHingeConstraint(const Cinfo &cinfo);               // 0x55c720
    virtual ~hkPoweredHingeConstraint();
    virtual const hkClass *getClass() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput &input, hkConstraintOutput &output);
    virtual void getInfo(hkConstraintInfo &info) const;

    void getCinfo(Cinfo &cinfo) const;                          // 0x55c6b0
    void updateFromCinfo(const Cinfo &cinfo);                   // 0x55c7c0

    void setMotorActive(hkBool isActive) { m_motorActive = isActive; }  // the name is invented

    hkBool             m_motorActive;                           // 0xe0
    hkReal             m_numTurns;
    hkMotorController *m_motor;
    hkBool             m_ignoreLimits;
};

#endif // CAMPAIGN_PHYSICS_JOINT_VIEWS_H
