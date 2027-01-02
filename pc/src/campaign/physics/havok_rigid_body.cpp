// havok_rigid_body.cpp -- UEHkRigidBody, and how an actor leaves the physics world

#include "havok_bodies.h"

#include "../lib/havok/keyframe_functions.h"
#include "../lib/havok/world/simulation_island.h"

// An archive keeps the address of a body. The name is invented.
FArchive &operator<<(FArchive &Ar, hkRigidBody *&Body);                                     // 0x8c110

// UEHkRigidBody::UEHkRigidBody: there is no body yet. The vtable of the class is stored here.
// UEHkRigidBody::InternalConstructor: constructs the object over memory that holds its defaults. It is the function that
// the registration of the class names.
void UEHkRigidBody::InternalConstructor(void *Place)
{
    new(Place) UEHkRigidBody;
}

// UEHkRigidBody::Serialize: the object and its body. Slot 10 of the vtable.
void UEHkRigidBody::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << hkEntityPtr;
}

// UEHkRigidBody::PostLoad: a body that was loaded gets its actor and a listener. Slot 8 of the vtable.
void UEHkRigidBody::PostLoad()
{
    UObject::PostLoad();
    if (!GIsEditor) {
        hkRigidBody *Body = hkEntityPtr;
        if (Body) {
            SetShapeOwner(Body, Owner);
            new(L"UnrealEntityListener") UnrealEntityListener(Body, Owner);
        }
    }
}

// AActor::HavokQuitActor: takes the body or the ragdoll of the actor out of the physics world. Slot 35 of the vtable.
void AActor::HavokQuitActor()
{
    if (!GIsEditor && HavokData) {
        UEHkRigidBody *RigidBody = Cast<UEHkRigidBody>(HavokData);
        if (RigidBody && RigidBody->hkEntityPtr) {
            hkRigidBody *Body = RigidBody->hkEntityPtr;
            if (!Body->m_simulationIsland->isActive()) {
                Body->activate();
            }
            ULevel *Level = GetLevel();
            if (Level && HAVOK_DATA(Level)) {
                if (HAVOK_DATA(Level)->World) {
                    HAVOK_DATA(Level)->World->removeEntity(Body);
                }
                HAVOK_DATA(Level)->RemoveDynamicActor(this);
            }
            Body->removeReference();
            RigidBody->hkEntityPtr = 0;
        } else {
            UEHkSkeletalSystem *System = Cast<UEHkSkeletalSystem>(HavokData);
            if (System && System->RigidBodySystemNumber > 0) {
                VirtualSlot36();
            }
        }
        if (HavokData->hkInitCalled) {
            HavokData->hkInitCalled = 0;
        }
    }
}

// AActor::VirtualSlot34: moves a body that follows its actor to where the actor is. Slot 34 of the vtable.
void AActor::VirtualSlot34()
{
    if (!GIsEditor && HavokData) {
        UEHkRigidBody *RigidBody = Cast<UEHkRigidBody>(HavokData);
        if (!RigidBody) {
            Cast<UEHkSkeletalSystem>(HavokData);
            return;
        }
        hkRigidBody *Body = RigidBody->hkEntityPtr;
        if (Body && !Body->isFixed()) {
            hkTransform Place;
            if (Base) {
                FCoords BaseCoords = Base->ToLocal();
                FCoords RelativeCoords = GMath.UnitCoords * RelativeRotation * RelativeLocation;
                FCoords Coords = RelativeCoords * BaseCoords;
                GetHavokTransform(Coords.Origin, Coords.OrthoRotation(), HAVOK_SCALE, Place);
            } else {
                GetHavokTransform(Location, Rotation, HAVOK_SCALE, Place);
            }
            hkQuaternion Turn;
            Turn.setFromRotation(Place.m_rotation);
            hkMoveToKeyframe(Place.m_translation, Turn, 60.0f, Body);
            HAVOK_DATA(GetLevel())->AddMovedActor(this);
        }
    }
}

// AActor::StopRigidBody: puts the body of the actor into the layer of things that stand still. The name is that of the
// script function.
void AActor::StopRigidBody()
{
    UEHkRigidBody *RigidBody = Cast<UEHkRigidBody>(HavokData);
    if (RigidBody && RigidBody->hkEntityPtr) {
        hkRigidBody *Body = RigidBody->hkEntityPtr;
        hkCollidable *Collidable = Body->getCollidable();
        if (Collidable && GetLevel() && HAVOK_DATA(GetLevel()) && HAVOK_DATA(GetLevel())->World) {
            Body->m_collidable.m_collisionFilterInfo = 11;
            HAVOK_DATA(GetLevel())->World->updateEntityContacts(Body);
        }
    }
}
