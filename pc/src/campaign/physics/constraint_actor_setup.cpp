// constraint_actor_setup.cpp -- how AEHkConstraint finds the places of its joint and joins its two
// bodies
#include "constraint_actors.h"

// VIEW: part of FCoords, to be joined with math/core_math.h. 0x9fbd0
inline FCoords::FCoords(const FVector &InOrigin)
    : Origin(InOrigin), XAxis(1.f, 0.f, 0.f), YAxis(0.f, 1.f, 0.f), ZAxis(0.f, 0.f, 1.f)
{
}

// Whether the place where the constraint actor stands counts. The name is invented.
inline UBOOL IsComputedFromActor(BYTE Mode)
{
    return Mode == HKC_AutoComputeBothFromC || Mode == HKC_AutoComputeAFromC
        || Mode == HKC_AutoComputeBFromC;
}

// AEHkConstraint::ComputeLocals: finds the places of the joint in the two bodies from where the
// actor stands, or the place in one body from that in the other. Slot 169 of the vtable. The name
// is invented.
void AEHkConstraint::ComputeLocals()
{
    if (AutoComputeLocals == HKC_DontAutoCompute)
        return;
    hkRigidBody *BodyA = GetBodyA();
    hkRigidBody *BodyB = GetBodyB();
    if (!BodyA || !BodyB)
        return;

    hkTransform Transform;
    hkVector4 PosA, AxisA, PerpAxisA, PosB, AxisB, PerpAxisB;
    if (IsComputedFromActor(AutoComputeLocals)) {
        hkVector4 Pos, Axis, PerpAxis;
        SetHavokVector(Pos, Location, HAVOK_SCALE);
        FCoords Coords(FVector(0, 0, 0));
        Coords *= Rotation;
        SetHavokVector(Axis, Coords.XAxis, 1.0f);
        SetHavokVector(PerpAxis, Coords.YAxis, 1.0f);
        if (AutoComputeLocals == HKC_AutoComputeBothFromC
            || AutoComputeLocals == HKC_AutoComputeAFromC) {
            Transform.setInverse(BodyA->getTransform());
            PosA.setTransformedPoint(Transform, Pos);
            AxisA.setRotated(Transform.m_rotation, Axis);
            PerpAxisA.setRotated(Transform.m_rotation, PerpAxis);
            GetHavokVector(LocalPosA, PosA, HAVOK_INVERSE_SCALE);
            GetHavokVector(LocalAxisA, AxisA, 1.0f);
            GetHavokVector(LocalPerpAxisA, PerpAxisA, 1.0f);
        }
        if (AutoComputeLocals == HKC_AutoComputeBothFromC
            || AutoComputeLocals == HKC_AutoComputeBFromC) {
            hkTransform WorldToB;
            WorldToB.setInverse(BodyB->getTransform());
            PosB.setTransformedPoint(WorldToB, Pos);
            AxisB.setRotated(WorldToB.m_rotation, Axis);
            PerpAxisB.setRotated(WorldToB.m_rotation, PerpAxis);
            GetHavokVector(LocalPosB, PosB, HAVOK_INVERSE_SCALE);
            GetHavokVector(LocalAxisB, AxisB, 1.0f);
            GetHavokVector(LocalPerpAxisB, PerpAxisB, 1.0f);
        }
    } else if (AutoComputeLocals == HKC_AutoComputeAFromB) {
        ToHavokVector(LocalPosB, HAVOK_SCALE, PosB);
        ToHavokVector(LocalAxisB, 1.0f, AxisB);
        ToHavokVector(LocalPerpAxisB, 1.0f, PerpAxisB);
        Transform.setMulInverseMul(BodyA->getTransform(), BodyB->getTransform());
        PosA.setTransformedPoint(Transform, PosB);
        AxisA.setRotated(Transform.m_rotation, AxisB);
        PerpAxisA.setRotated(Transform.m_rotation, PerpAxisB);
        FromHavokVector(PosA, HAVOK_INVERSE_SCALE, LocalPosA);
        FromHavokVector(AxisA, 1.0f, LocalAxisA);
        FromHavokVector(PerpAxisA, 1.0f, LocalPerpAxisA);
    } else {
        ToHavokVector(LocalPosA, HAVOK_SCALE, PosA);
        ToHavokVector(LocalAxisA, 1.0f, AxisA);
        ToHavokVector(LocalPerpAxisA, 1.0f, PerpAxisA);
        Transform.setMulInverseMul(BodyB->getTransform(), BodyA->getTransform());
        PosB.setTransformedPoint(Transform, PosA);
        AxisB.setRotated(Transform.m_rotation, AxisA);
        PerpAxisB.setRotated(Transform.m_rotation, PerpAxisA);
        FromHavokVector(PosB, HAVOK_INVERSE_SCALE, LocalPosB);
        FromHavokVector(AxisB, 1.0f, LocalAxisB);
        FromHavokVector(PerpAxisB, 1.0f, LocalPerpAxisB);
    }
}

// VIEW: FMatrix::TransformNormal of math/core_math.h, which the compiler writes out here at every
// call
__forceinline FPlane TransformDirection(const FMatrix &Matrix, const FVector &V)
{
    return Matrix.TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.f));
}

// AEHkConstraint::PostEditMove: shows the places of the joint while the actor is moved. Slot 45 of
// the vtable.
void AEHkConstraint::PostEditMove()
{
    AActor *ActorA = hkAttachedActorA;
    AActor *ActorB = hkAttachedActorB;
    if (!ActorA) {
        if (!ActorB)
            return;
        ActorA = ActorB;
        ActorB = 0;
    }
    if (AutoComputeLocals == HKC_DontAutoCompute)
        return;

    FCoords Coords(FVector(0, 0, 0));
    Coords *= Rotation;
    FMatrix ActorAToWorld = ActorA->LocalToWorld();
    FMatrix ToActorA = ActorAToWorld.Inverse();
    if (AutoComputeLocals == HKC_AutoComputeBothFromC
        || AutoComputeLocals == HKC_AutoComputeAFromC) {
        LocalPosA = ToActorA.TransformFVector(Location);
        LocalAxisA = TransformDirection(ToActorA, Coords.XAxis);
        LocalPerpAxisA = TransformDirection(ToActorA, Coords.YAxis);
    }
    if (AutoComputeLocals == HKC_AutoComputeBothFromC
        || AutoComputeLocals == HKC_AutoComputeBFromC) {
        if (ActorB) {
            FMatrix ActorBToWorld = ActorB->LocalToWorld();
            FMatrix ToActorB = ActorBToWorld.Inverse();
            LocalPosB = ToActorB.TransformFVector(Location);
            LocalAxisB = TransformDirection(ToActorB, Coords.XAxis);
            LocalPerpAxisB = TransformDirection(ToActorB, Coords.YAxis);
        }
    } else {
        // FAKEMATCH: a copy of Location whose source is a condition with one value left.
        LocalPosB = AutoComputeLocals ? Location : Location;
        LocalAxisB = Coords.XAxis;
        LocalPerpAxisB = Coords.YAxis;
    }
}

// What the two halves of a body's collision group have in common: the layer, the group and two
// parts of the group. The name is invented. 0xa0110
inline INT MakeFilterInfo(INT Layer, INT Group, INT Part, INT OtherPart)
{
    return ((Group << 6 | Part) << 6 | OtherPart) << 5 | Layer;
}

// AEHkConstraint::InitConstraint: makes the bodies of both actors, and keeps them from colliding if
// the script asks for it. The classes that derive from this one then make the constraint. Slot 31
// of the vtable. The name is invented.
bool AEHkConstraint::InitConstraint(UBOOL bForceEditor)
{
    if (GIsEditor)
        return true;
    if (bDeleteMe)
        return false;
    ULevel *Level = GetLevel();
    if (!Level)
        return false;
    if (hkConstraintPtr)
        return true;

    if ((!hkAttachedActorA && hkAttachedActorB) || (!hkAttachedActorA && !hkAttachedActorB)
        || hkAttachedActorA->bDeleteMe || (hkAttachedActorB && hkAttachedActorB->bDeleteMe)
        || !hkAttachedActorA->HavokData) {
        Physics = PHYS_None;
        return false;
    }
    if (hkAttachedActorB && !hkAttachedActorB->HavokData)
        hkAttachedActorB = 0;

    hkAttachedActorA->HavokInitActor(0);
    if (hkAttachedActorB)
        hkAttachedActorB->HavokInitActor(0);
    if (!hkInitCalled)
        hkInitCalled = 1;

    if (bDisableCollisions) {
        UEHkRigidBody *RigidA = Cast<UEHkRigidBody>(hkAttachedActorA->HavokData);
        UEHkRigidBody *RigidB
            = hkAttachedActorB ? Cast<UEHkRigidBody>(hkAttachedActorB->HavokData) : 0;
        if (RigidA && RigidB) {
            hkRigidBody *BodyA = RigidA->hkEntityPtr;
            hkRigidBody *BodyB = RigidB->hkEntityPtr;
            if (BodyA && BodyB) {
                INT Group = -1;
                if (!RigidA->hkCollisionSystemGroup && !RigidB->hkCollisionSystemGroup) {
                    Group = ((UHkLevelFilters *)HAVOK_DATA(Level))->GetNewSystemGroup();
                    if (Group < 0x7fff) {
                        BodyA->m_collidable.m_collisionFilterInfo
                            = MakeFilterInfo(RigidA->hkCollisionLayer, Group, 1, 2);
                        BodyB->m_collidable.m_collisionFilterInfo
                            = MakeFilterInfo(RigidB->hkCollisionLayer, Group, 2, 1);
                        RigidA->hkCollisionSystemGroup = Group;
                        RigidB->hkCollisionSystemGroup = Group;
                    }
                }
                if (Group < 0)
                    ((UHkLevelFilters *)HAVOK_DATA(Level))->GetPairwiseFilter()
                        ->disableCollisionsBetween(BodyA, BodyB);
                HAVOK_DATA(Level)->World->updateEntityContacts(BodyA);
                HAVOK_DATA(Level)->World->updateEntityContacts(BodyB);
            }
        } else {
            hkRigidBody *Body = RigidA->hkEntityPtr;
            if (Body) {
                hkRigidBody *Fixed = HAVOK_DATA(Level)->World->getFixedRigidBody();
                ((UHkLevelFilters *)HAVOK_DATA(Level))->GetPairwiseFilter()
                    ->disableCollisionsBetween(Body, Fixed);
                HAVOK_DATA(Level)->World->updateEntityContacts(Body);
            }
        }
    }
    return true;
}
