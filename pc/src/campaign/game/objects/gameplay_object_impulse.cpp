// gameplay_object_impulse.cpp -- AEGameplayObject: the body the physics moves, and what hits it
// The names are those of the script class and of the virtual functions of AActor that these methods replace.


#include "../../physics/havok_bodies.h"

#include "../../engine/engine.h"
#include "../../object/checked_cast.h"
#include "contact_event.h"
#include "gameplay_object.h"

// VIEW: part of hkEntity, to be joined with lib/havok/rigid_body.h.
class hkEntityView : public hkEntity {
public:
    void applyLinearImpulse(const hkVector4 &impulse);
};

// AEGameplayObject::getHavokRigidBodyPtr (0x2ec190) -- the body of an actor, if the physics moves it as one.
hkRigidBody *AEGameplayObject::getHavokRigidBodyPtr(AActor *a)
{
    UEHkRigidBody *Body = Cast<UEHkRigidBody>(a->HavokData);
    if (!Body)
        return 0;
    return Body->hkEntityPtr;
}

// AEGameplayObject::HavokListenerContactAdded (0x2ec1b0) -- two bodies touch: each of them that is a gameplay object
// hears of it. A hard contact makes the noise of a bounce once.
void AEGameplayObject::HavokListenerContactAdded(hkContactPointAddedEvent &event)
{
    AActor::HavokListenerContactAdded(event);
    AActor *First = event.First->Owner->Actor;
    AActor *Second = event.Second->Owner->Actor;
    FVector Speed;  // BUG: only one of its parts is set.
    Speed.X = event.Speed * 100.0f;
    FVector Point(0, 0, 0);
    if (event.Point) {
        Point.X = event.Point[0] * 100.0f;
        Point.Y = event.Point[1] * 100.0f;
        Point.Z = event.Point[2] * 100.0f;
    }
    if (First && First->bIsGamePlayObject)
        ((AEGameplayObject *)First)->eventHavokBump(Second, Speed, Point);
    if (Second && Second->bIsGamePlayObject)
        ((AEGameplayObject *)Second)->eventHavokBump(First, -Speed, Point);
    if (XLevel->Engine->Audio && event.Speed > 3.0f && BounceSound) {
        PlayActorSound(BounceSound, 8, 0.0f, 0, 0.0f, 0);
        BounceSound = 0;
    }
}

// AEGameplayObject::ApplyDamageImpulse (0x2ece20) -- a hit pushes the body, at a point if one is given.
void AEGameplayObject::ApplyDamageImpulse(BYTE DamageType, INT PillIndex, const FVector &Impulse, const FVector &Center,
    UBOOL HighImpact, UBOOL SemiHighImpact)
{
    if (bUsePhysic && Impulse != GDefaultVector) {
        SetPhysics(10, 0, FVector(0, 0, 1), 0);
        UEHkRigidBody *Body = Cast<UEHkRigidBody>(HavokData);
        if (Body) {
            hkRigidBody *Entity = Body->hkEntityPtr;
            if (Entity && Entity->m_motion->getType() != 6) {
                hkVector4 Point(Center.X * HAVOK_SCALE, Center.Y * HAVOK_SCALE, Center.Z * HAVOK_SCALE);
                hkVector4 Push(Impulse.X, Impulse.Y, Impulse.Z);
                Entity->activate();
                if (Center != GDefaultVector)
                    Entity->applyPointImpulse(Push, Point);
                else
                    ((hkEntityView *)Entity)->applyLinearImpulse(Push);
            }
        }
    }
}
