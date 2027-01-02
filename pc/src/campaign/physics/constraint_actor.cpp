// constraint_actor.cpp -- AEHkConstraint, an actor that holds two bodies together
#include "constraint_actors.h"

#include "../core/mem_stack.h"

extern FMemStack GEngineMem;

// An archive keeps the address of a constraint. The name is invented.
FArchive &operator<<(FArchive &Ar, hkConstraint *&Constraint);  // 0x8c110

// AEHkConstraint::GetJoint: the constraint itself, without what makes it soft or lets it break.
// Slot 174 of the vtable. The name is invented.
hkConstraint *AEHkConstraint::GetJoint()
{
    hkConstraint *Constraint = hkConstraintPtr;
    if (!Constraint)
        return 0;
    if (Constraint->getClass() == &hkMalleableConstraint::s_class)
        Constraint = ((hkMalleableConstraint *)Constraint)->m_constraint;
    if (Constraint->getClass() == &hkBreakableConstraint::s_class)
        Constraint = ((hkBreakableConstraint *)Constraint)->m_constraint;
    return Constraint;
}

// AEHkConstraint::RestartConstraint: takes the constraint out of the world and makes it again. Slot
// 166 of the vtable. The name is invented.
void AEHkConstraint::RestartConstraint()
{
    HavokQuitActor();
    HavokInitActor(0);
}

// AEHkConstraint::PostEditChange: a change during the game makes the constraint again. Slot 16 of
// the vtable.
void AEHkConstraint::PostEditChange()
{
    if (!GIsEditor)
        RestartConstraint();
}

// AEHkConstraint::Serialize: the actor and its constraint. Slot 10 of the vtable.
void AEHkConstraint::Serialize(FArchive &Ar)
{
    AActor::Serialize(Ar);
    Ar << hkConstraintPtr.GetReference();
}

// ToHavokVector: a place of the game in the units of the library. The name is invented.
void ToHavokVector(const FVector &Vector, FLOAT Scale, hkVector4 &Result)
{
    Result.set(Vector.X * Scale, Vector.Y * Scale, Vector.Z * Scale);
}

// AEHkConstraint::HavokQuitActor: takes the constraint out of the physics world. Slot 35 of the
// vtable.
void AEHkConstraint::HavokQuitActor()
{
    if (!GIsEditor) {
        ULevel *Level = GetLevel();
        if (hkConstraintPtr) {
            WakeBodies();
            hkConstraint *Constraint = hkConstraintPtr;
            if (Level && Constraint && HAVOK_DATA(Level) && HAVOK_DATA(Level)->World
                && Constraint->m_bodyA
                && Constraint->m_bodyA->m_simulationIsland)
                HAVOK_DATA(Level)->World->removeConstraint(Constraint);
            if (Constraint)
                Constraint->removeReference();
            hkConstraintPtr = 0;
            if (hkInitCalled)
                hkInitCalled = 0;
        }
    }
}

// AEHkConstraint::AddConstraint: wraps the constraint as the script values ask for it and gives it
// to the world. Slot 170 of the vtable. The name is invented.
void AEHkConstraint::AddConstraint()
{
    hkConstraint *Constraint = hkConstraintPtr;
    hkWorld *World = HAVOK_DATA(GetLevel())->World;
    if (fMaxForceToBreak > 0.0f) {
        hkBreakableConstraint *Breakable = new hkBreakableConstraint(Constraint, World);
        Breakable->setBreakingForce(fMaxForceToBreak);
        Constraint->removeReference();
        Constraint = Breakable;
    }
    if (fSpecificDamping > 0.0f || fSpecificStrength > 0.0f) {
        hkMalleableConstraint *Malleable = new hkMalleableConstraint(Constraint);
        if (fSpecificDamping <= 0.0f)
            fSpecificDamping = World->m_stepInput.m_solverInfo.m_damping;
        if (fSpecificStrength <= 0.0f || fSpecificStrength > 1.0f)
            fSpecificStrength = World->m_stepInput.m_solverInfo.m_tau;
        Malleable->setTau(fSpecificStrength);
        Malleable->setDamping(fSpecificDamping);
        Constraint->removeReference();
        Constraint = Malleable;
    }
    World->addConstraint(Constraint);
    hkConstraintPtr = Constraint;
}

// AEHkConstraint::UpdateStrength: gives the script values to the constraint. Slot 171 of the
// vtable. The name is invented.
void AEHkConstraint::UpdateStrength()
{
    hkConstraint *Constraint = hkConstraintPtr;
    if (Constraint) {
        if (Constraint->getClass() == &hkMalleableConstraint::s_class) {
            hkMalleableConstraint::Cinfo Cinfo;
            hkSolverInfo &Solver = HAVOK_DATA(GetLevel())->World->m_stepInput.m_solverInfo;
            if (fSpecificDamping <= 0.0f)
                fSpecificDamping = Solver.m_damping;
            if (fSpecificStrength <= 0.0f || fSpecificStrength > 1.0f)
                fSpecificStrength = Solver.m_tau;
            ((hkMalleableConstraint *)Constraint)->getCinfo(Cinfo);
            Cinfo.m_tau = fSpecificStrength;
            Cinfo.m_damping = fSpecificDamping;
            ((hkMalleableConstraint *)Constraint)->updateFromCinfo(Cinfo);
        }
        if (Constraint->getClass() == &hkBreakableConstraint::s_class) {
            hkBreakableConstraintCinfo Cinfo;
            ((hkBreakableJoint *)Constraint)->getCinfo(Cinfo);
            Cinfo.m_thresholdSqrd = fMaxForceToBreak * fMaxForceToBreak;
            ((hkBreakableJoint *)Constraint)->updateFromCinfo(Cinfo);
        }
    }
}

// AEHkConstraint::CheckOwnerUpdated: whether the owner and both bodies have moved already in this
// tick. If not, the constraint waits for them. Slot 73 of the vtable.
UBOOL AEHkConstraint::CheckOwnerUpdated()
{
    if (Owner && (INT)Owner->bTicked != GetLevel()->Ticked) {
        GetLevel()->NewlySpawned = new(GEngineMem) FActorLink(this, GetLevel()->NewlySpawned);
        return 0;
    }
    if (hkAttachedActorA && (INT)hkAttachedActorA->bTicked != GetLevel()->Ticked) {
        GetLevel()->NewlySpawned = new(GEngineMem) FActorLink(this, GetLevel()->NewlySpawned);
        return 0;
    }
    if (hkAttachedActorB && (INT)hkAttachedActorB->bTicked != GetLevel()->Ticked) {
        GetLevel()->NewlySpawned = new(GEngineMem) FActorLink(this, GetLevel()->NewlySpawned);
        return 0;
    }
    return 1;
}

// AEHkConstraint::WakeBodies: both bodies move again. Slot 168 of the vtable. The name is invented.
void AEHkConstraint::WakeBodies()
{
    hkRigidBody *Body = GetBodyA();
    if (Body && !Body->m_isFixed)
        Body->activate();
    Body = GetBodyB();
    if (Body && !Body->m_isFixed)
        Body->activate();
}

// The text of a name without a copy. The name is invented.
inline const ANSICHAR *NameText(FName Name)
{
    return FName::Names(Name.Index)->Name;
}

// AEHkConstraint::GetBodyA: the first body, or the named part of a ragdoll. Slot 172 of the vtable.
// The name is invented.
hkRigidBody *AEHkConstraint::GetBodyA()
{
    UEHkRigidBody *RigidBody = Cast<UEHkRigidBody>(hkAttachedActorA->HavokData);
    if (RigidBody)
        return RigidBody->hkEntityPtr;
    UEHkSkeletalSystem *System = Cast<UEHkSkeletalSystem>(hkAttachedActorA->HavokData);
    UHkLevelFilters *Data = (UHkLevelFilters *)HAVOK_DATA(GetLevel());
    if (Data && System && hkAttachedSubPartA != NAME_None) {
        const ANSICHAR *BoneName = NameText(hkAttachedSubPartA);
        if (BoneName)
            return Data->FindRagdollBody(BoneName, System->RigidBodySystemNumber);
    }
    return 0;
}

// AEHkConstraint::GetBodyB: the second body, a part of a ragdoll, or the world when there is no
// second actor. Slot 173 of the vtable. The name is invented.
hkRigidBody *AEHkConstraint::GetBodyB()
{
    UHkLevelFilters *Data = (UHkLevelFilters *)HAVOK_DATA(GetLevel());
    if (!hkAttachedActorB)
        return Data ? Data->World->getFixedRigidBody() : 0;
    UEHkRigidBody *RigidBody = Cast<UEHkRigidBody>(hkAttachedActorB->HavokData);
    if (RigidBody)
        return RigidBody->hkEntityPtr;
    UEHkSkeletalSystem *System = Cast<UEHkSkeletalSystem>(hkAttachedActorB->HavokData);
    if (Data && System && hkAttachedSubPartB != NAME_None) {
        const ANSICHAR *BoneName = NameText(hkAttachedSubPartB);
        if (BoneName)
            return Data->FindRagdollBody(BoneName, System->RigidBodySystemNumber);
    }
    return 0;
}
