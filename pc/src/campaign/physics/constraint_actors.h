// constraint_actors.h -- actors that hold two bodies together: AEHkConstraint and the classes that
// derive from it
//
// The names of the classes and of their members are those of the script classes, the names of the
// members of the library's records come from its class table. The other names are invented.
#ifndef CAMPAIGN_PHYSICS_CONSTRAINT_ACTORS_H
#define CAMPAIGN_PHYSICS_CONSTRAINT_ACTORS_H

#include "havok_bodies.h"

#include "../lib/havok/collision_filters.h"
#include "../lib/havok/constraints/ball_and_socket_joint.h"
#include "../lib/havok/constraints/breakable_constraint.h"
#include "joint_views.h"

// How an actor finds the places of its joint in the two bodies.
enum EAutoComputeConstraint {
    HKC_DontAutoCompute,
    HKC_AutoComputeBothFromC,
    HKC_AutoComputeAFromC,
    HKC_AutoComputeBFromC,
    HKC_AutoComputeAFromB,
    HKC_AutoComputeBFromA
};

// Engine.EHkConstraint: 0x328 bytes
class AEHkConstraint : public AActor {
public:
    THavokPointer<hkConstraint> hkConstraintPtr;    // 0x2b4
    DWORD         hkInitCalled : 1;         // 0x2b8
    AActor       *hkAttachedActorA;         // 0x2bc
    FName         hkAttachedSubPartA;       // 0x2c0
    AActor       *hkAttachedActorB;         // 0x2c4
    FName         hkAttachedSubPartB;       // 0x2c8
    DWORD         bDisableCollisions : 1;   // 0x2cc
    FLOAT         fMaxForceToBreak;         // 0x2d0
    FLOAT         fSpecificStrength;        // 0x2d4
    FLOAT         fSpecificDamping;         // 0x2d8
    BYTE          AutoComputeLocals;        // 0x2dc EAutoComputeConstraint
    FVector       LocalPosA;                // 0x2e0
    FVector       LocalAxisA;               // 0x2ec
    FVector       LocalPerpAxisA;           // 0x2f8
    FVector       LocalPosB;                // 0x304
    FVector       LocalAxisB;               // 0x310
    FVector       LocalPerpAxisB;           // 0x31c

    AEHkConstraint();                                           // 0xa1360

    virtual void Serialize(FArchive &Ar);                       // 10: 0x9fb20
    virtual void PostEditChange();                              // 16: 0x9faf0
    virtual void HavokQuitActor();                              // 35: 0xa0280
    virtual void PostEditMove();                                // 45: 0xa0bd0
    virtual UBOOL CheckOwnerUpdated();                          // 73: 0xa0570

    virtual void RestartConstraint();                           // 166: 0x9fab0
    virtual void UpdateConstraintDetails();                     // 167, the script native calls it
    virtual void WakeBodies();                                  // 168: 0xa06a0
    virtual void ComputeLocals();                               // 169: 0xa06e0
    virtual void AddConstraint();                               // 170: 0xa0320
    virtual void UpdateStrength();                              // 171: 0xa0470
    virtual hkRigidBody *GetBodyA();                            // 172: 0xa1210
    virtual hkRigidBody *GetBodyB();                            // 173: 0xa1280
    virtual hkConstraint *GetJoint();                           // 174: 0x9fa70

    // VIEW: slot 31, which the shared header declares as HavokInitActor with another result. Retail
    // sets one byte.
    bool InitConstraint(UBOOL bForceEditor);                    // 0xa0fe0

    DECLARE_LAZY_CLASS_IN(AEHkConstraint, L"Engine")
};

// Engine.EHkBallAndSocketConstraint: 0x328 bytes
class AEHkBallAndSocketConstraint : public AEHkConstraint {
public:
    virtual void UpdateConstraintDetails();                     // 167: 0xa18a0

    bool InitConstraint(UBOOL bForceEditor);                    // 31: 0xa17a0

    DECLARE_LAZY_CLASS_IN(AEHkBallAndSocketConstraint, L"Engine")
};

// What turns the hinge: EHkHingeConstraint.EHavokHingeType of the script
enum EHavokHingeType {
    HKHT_Normal,
    HKHT_Motorized,         // to a speed
    HKHT_Controlled         // to an angle
};

// Engine.EHkHingeConstraint: 0x358 bytes
class AEHkHingeConstraint : public AEHkConstraint {
public:
    BYTE  hkHingeType;                      // 0x328 EHavokHingeType
    BYTE  hkHingeMotorType;                 // 0x329 EHavokHingeMotorType
    DWORD hkMotorActive : 1;                // 0x32c
    FLOAT hkDesiredAngVel;                  // 0x330
    FLOAT hkMaxForce;                       // 0x334
    FLOAT hkMotorDamping;                   // 0x338
    INT   hkMinAngle;                       // 0x33c
    INT   hkMaxAngle;                       // 0x340
    FLOAT hkMaxFrictionTorque;              // 0x344
    FLOAT hkDesiredAngleA;                  // 0x348
    FLOAT hkDesiredAngleB;                  // 0x34c
    DWORD hkUseDesiredAngleB : 1;           // 0x350
    FLOAT hkCurrentAngle;                   // 0x354

    virtual void UpdateConstraintDetails();                     // 167: 0xa26a0
    void UpdateMotorTarget();                                   // 0xa1c90

    bool InitConstraint(UBOOL bForceEditor);                    // 31: 0xa2450

    DECLARE_LAZY_CLASS_IN(AEHkHingeConstraint, L"Engine")
};

// Engine.EHkPrismaticConstraint: 0x328 bytes
class AEHkPrismaticConstraint : public AEHkConstraint {
public:
    virtual void UpdateConstraintDetails();                     // 167: 0xa30b0

    bool InitConstraint(UBOOL bForceEditor);                    // 31: 0xa2f20

    DECLARE_LAZY_CLASS_IN(AEHkPrismaticConstraint, L"Engine")
};

// Engine.EHkStiffSpringConstraint: 0x32c bytes
class AEHkStiffSpringConstraint : public AEHkConstraint {
public:
    INT hkSpringLength;                     // 0x328

    virtual void PostEditMove();                                // 45: 0xa36e0

    bool InitConstraint(UBOOL bForceEditor);                    // 31: 0xa35b0

    DECLARE_LAZY_CLASS_IN(AEHkStiffSpringConstraint, L"Engine")
};

// VIEW: part of UHkLevelData, to be joined with havok_bodies.h. The names are invented.
class UHkLevelFilters : public UHkLevelData {
public:
    hkPairwiseCollisionFilter *GetPairwiseFilter() const;       // 0x8afa0
    hkRigidBody *FindRagdollBody(const ANSICHAR *BoneName, INT RagdollNumber);      // 0x1b91f0
    INT GetNewSystemGroup();                // 0xa00c0, negative when there is none left
};

// A constraint as strong as tau and damping say: 0x2c bytes, class table at 0x1131b9a0
class hkMalleableConstraint : public hkRigidConstraint {
public:
    static hkClass s_class;

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();                                                // 0x55b150

        hkReal        m_tau;
        hkReal        m_damping;
        hkConstraint *m_constraint;
    };

    hkMalleableConstraint(hkConstraint *constraint);            // 0x55b500
    virtual ~hkMalleableConstraint();
    virtual const hkClass *getClass() const;
    virtual hkConstraintResult *getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput &input, hkConstraintOutput &output);
    virtual void getInfo(hkConstraintInfo &info) const;

    void getCinfo(Cinfo &cinfo) const;                          // 0x55b250
    void updateFromCinfo(const Cinfo &cinfo);                   // 0x55b440
    void setTau(hkReal tau);                                    // 0x55b330
    void setDamping(hkReal damping);                            // 0x55b340

    hkConstraint *m_constraint;
    hkReal        m_tau;
    hkReal        m_damping;
};

// What a constraint that can break is made of. The names are those of the class table.
struct hkBreakableConstraintCinfo : public hkConstraint::Cinfo {
    hkBreakableConstraintCinfo();                               // 0x55b080

    hkBool        m_isBroken;
    hkReal        m_thresholdSqrd;
    hkBool        m_removeWhenBroken;
    hkWorld      *m_world;
    hkConstraint *m_constraint;
};

// VIEW: part of hkBreakableConstraint, to be joined with
// lib/havok/constraints/breakable_constraint.h
class hkBreakableJoint : public hkBreakableConstraint {
public:
    void getCinfo(hkBreakableConstraintCinfo &cinfo) const;     // 0x55b610
    void updateFromCinfo(const hkBreakableConstraintCinfo &cinfo);  // 0x55b780
};

// Lengths of the game in the units of the library and back.
void ToHavokVector(const FVector &Vector, FLOAT Scale, hkVector4 &Result);      // 0xa00e0
void FromHavokVector(const hkVector4 &Vector, FLOAT Scale, FVector &Result);    // 0x8aa50
// The same, written out at the caller.
inline void SetHavokVector(hkVector4 &Result, const FVector &Vector, FLOAT Scale)
{
    Result(0) = Vector.X * Scale;
    Result(1) = Vector.Y * Scale;
    Result(2) = Vector.Z * Scale;
    Result(3) = 0.0f;
}
inline void GetHavokVector(FVector &Result, const hkVector4 &Vector, FLOAT Scale)
{
    Result.X = Vector(0) * Scale;
    Result.Y = Vector(1) * Scale;
    Result.Z = Vector(2) * Scale;
}
// Metres in units of the game.
#define HAVOK_INVERSE_SCALE 100.0f

#endif // CAMPAIGN_PHYSICS_CONSTRAINT_ACTORS_H
