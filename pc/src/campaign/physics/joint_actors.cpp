// joint_actors.cpp -- the actors that hold two bodies together by a point, a rail or a spring
//
// Each of them describes its joint to the physics library when the game starts and again when the
// script changes a value. Members carry the names of the script classes. InitConstraint is an
// invented name: it is slot 31 of the vtable.
#include "constraint_actors.h"

// The C runtime's own, written out by the compiler
extern "C" int __cdecl abs(int Value);
#pragma intrinsic(abs)

// AEHkBallAndSocketConstraint::InitConstraint: makes a joint around one point.
bool AEHkBallAndSocketConstraint::InitConstraint(UBOOL bForceEditor)
{
    if (!AEHkConstraint::InitConstraint(0))
        return false;
    if (!GIsEditor && !hkConstraintPtr) {
        hkBallAndSocketConstraint::Cinfo Info;
        Info.m_bodyA = GetBodyA();
        Info.m_bodyB = GetBodyB();
        if (!Info.m_bodyA || !Info.m_bodyB || Info.m_bodyA == Info.m_bodyB)
            return false;
        if (AutoComputeLocals)
            ComputeLocals();
        ToHavokVector(LocalPosA, HAVOK_SCALE, Info.m_pivotInA);
        ToHavokVector(LocalPosB, HAVOK_SCALE, Info.m_pivotInB);
        hkConstraintPtr = new hkBallAndSocketConstraint(Info);
        AddConstraint();
    }
    return true;
}

// AEHkBallAndSocketConstraint::UpdateConstraintDetails: gives the values of the script to the
// joint.
void AEHkBallAndSocketConstraint::UpdateConstraintDetails()
{
    WakeBodies();
    if (AutoComputeLocals)
        ComputeLocals();
    hkBallAndSocketConstraint::Cinfo Info;
    hkBallAndSocketConstraint *Joint = (hkBallAndSocketConstraint *)GetJoint();
    if (Joint) {
        Joint->getCinfo(Info);
        SetHavokVector(Info.m_pivotInA, LocalPosA, HAVOK_SCALE);
        SetHavokVector(Info.m_pivotInB, LocalPosB, HAVOK_SCALE);
        Joint->updateFromCinfo(Info);
        UpdateStrength();
    }
}

// AEHkPrismaticConstraint::InitConstraint: makes a joint along a rail.
bool AEHkPrismaticConstraint::InitConstraint(UBOOL bForceEditor)
{
    if (!AEHkConstraint::InitConstraint(0))
        return false;
    if (!GIsEditor && !hkConstraintPtr) {
        hkPrismaticConstraint::Cinfo Info;
        Info.m_bodyA = GetBodyA();
        Info.m_bodyB = GetBodyB();
        if (!Info.m_bodyA || !Info.m_bodyB || Info.m_bodyA == Info.m_bodyB)
            return false;
        if (AutoComputeLocals)
            ComputeLocals();
        hkVector4 PerpB, PerpA;
        ToHavokVector(LocalPosA, HAVOK_SCALE, Info.m_pivotInA);
        ToHavokVector(LocalPosB, HAVOK_SCALE, Info.m_pivotInB);
        ToHavokVector(LocalAxisA, 1.0f, Info.m_shaftInA);
        ToHavokVector(LocalAxisB, 1.0f, Info.m_shaftInB);
        ToHavokVector(LocalPerpAxisA, 1.0f, PerpA);
        ToHavokVector(LocalPerpAxisB, 1.0f, PerpB);
        Info.setInBodySpace((hkRigidBody *)Info.m_bodyA, (hkRigidBody *)Info.m_bodyB,
            Info.m_pivotInA, Info.m_pivotInB,
            Info.m_shaftInA, Info.m_shaftInB, PerpA, PerpB);
        hkConstraintPtr = new hkPrismaticConstraint(Info);
        AddConstraint();
    }
    return true;
}

// AEHkPrismaticConstraint::UpdateConstraintDetails: gives the values of the script to the joint.
void AEHkPrismaticConstraint::UpdateConstraintDetails()
{
    WakeBodies();
    if (AutoComputeLocals)
        ComputeLocals();
    hkPrismaticConstraint::Cinfo Info;
    hkPrismaticConstraint *Joint = (hkPrismaticConstraint *)GetJoint();
    if (Joint) {
        Joint->getCinfo(Info);
        hkVector4 PerpA, PerpB;
        SetHavokVector(Info.m_pivotInA, LocalPosA, HAVOK_SCALE);
        SetHavokVector(Info.m_pivotInB, LocalPosB, HAVOK_SCALE);
        SetHavokVector(Info.m_shaftInA, LocalAxisA, 1.0f);
        SetHavokVector(Info.m_shaftInB, LocalAxisB, 1.0f);
        SetHavokVector(PerpA, LocalPerpAxisA, 1.0f);
        SetHavokVector(PerpB, LocalPerpAxisB, 1.0f);
        Info.setInBodySpace((hkRigidBody *)Info.m_bodyA, (hkRigidBody *)Info.m_bodyB,
            Info.m_pivotInA, Info.m_pivotInB,
            Info.m_shaftInA, Info.m_shaftInB, PerpA, PerpB);
        Joint->updateFromCinfo(Info);
        UpdateStrength();
    }
}

// AEHkStiffSpringConstraint::InitConstraint: makes a rod of a given length between two points.
bool AEHkStiffSpringConstraint::InitConstraint(UBOOL bForceEditor)
{
    if (!AEHkConstraint::InitConstraint(0))
        return false;
    if (!GIsEditor && !hkConstraintPtr) {
        hkStiffSpringConstraint::Cinfo Info;
        Info.m_bodyA = GetBodyA();
        Info.m_bodyB = GetBodyB();
        if (!Info.m_bodyA || !Info.m_bodyB || Info.m_bodyA == Info.m_bodyB)
            return false;
        if (AutoComputeLocals)
            ComputeLocals();
        ToHavokVector(LocalPosA, HAVOK_SCALE, Info.m_pivotInA);
        ToHavokVector(LocalPosB, HAVOK_SCALE, Info.m_pivotInB);
        Info.m_springLength = hkSpringLength * HAVOK_SCALE;
        Info.setInBodySpace((hkRigidBody *)Info.m_bodyA, (hkRigidBody *)Info.m_bodyB,
            Info.m_pivotInA, Info.m_pivotInB);
        hkConstraintPtr = new hkStiffSpringConstraint(Info);
        AddConstraint();
    }
    return true;
}

// AEHkStiffSpringConstraint::PostEditMove: takes the length of the rod from where the actor stands.
// Slot 45 of the vtable.
void AEHkStiffSpringConstraint::PostEditMove()
{
    AEHkConstraint::PostEditMove();
    AActor *ActorA = hkAttachedActorA;
    AActor *ActorB = hkAttachedActorB;
    if (ActorA || ActorB)
        hkSpringLength = abs((INT)(Location - (ActorA ? ActorA : ActorB)->Location).Size());
}
