// motor_actor.cpp -- AEHkMotor, an actor that turns the body of another one
#include "motor_actor.h"

#include "../core/mem_stack.h"

extern FMemStack GEngineMem;

// An archive keeps the address of a motor. The name is invented.
FArchive &operator<<(FArchive &Ar, hkMotorAction *&Motor);      // 0x8c110

// AEHkMotor::AEHkMotor: starts without a motor.
AEHkMotor::AEHkMotor()
{
}

// AEHkMotor::Serialize: keeps the address of the motor for the archives that count references.
void AEHkMotor::Serialize(FArchive &Ar)
{
    AActor::Serialize(Ar);
    Ar << hkMotorPtr.GetReference();
}

// AEHkMotor::CheckOwnerUpdated: whether the owner and the turned actor have moved already in this
// tick. If not, the motor waits for them. Slot 73 of the vtable.
UBOOL AEHkMotor::CheckOwnerUpdated()
{
    if (Owner && (INT)Owner->bTicked != GetLevel()->Ticked) {
        GetLevel()->NewlySpawned = new(GEngineMem) FActorLink(this, GetLevel()->NewlySpawned);
        return 0;
    }
    if (hkAttachedActor && (INT)hkAttachedActor->bTicked != GetLevel()->Ticked) {
        GetLevel()->NewlySpawned = new(GEngineMem) FActorLink(this, GetLevel()->NewlySpawned);
        return 0;
    }
    return 1;
}

// hkMotorAction::hkMotorAction: turns a body around an axis, which the constructor makes a unit
// vector. The class and its members are names of the library's class table.
inline hkMotorAction::hkMotorAction(
    hkRigidBody *body, const hkVector4 &axis, hkReal spinRate, hkReal gain)
    : hkUnaryAction(body), m_axis(axis), m_spinRate(spinRate), m_gain(gain), m_active(true)
{
    ((hkQuaternion &)m_axis).normalize();
}

// AEHkMotor::GetBody: the body of the actor that the motor turns. The name is invented.
hkRigidBody *AEHkMotor::GetBody()
{
    UEHkRigidBody *Rigid = Cast<UEHkRigidBody>(hkAttachedActor->HavokData);
    return Rigid ? Rigid->hkEntityPtr : 0;
}

// Starts or stops a motor. The name is invented.
inline void SetMotorActive(hkMotorAction *Motor, hkBool IsActive)
{
    Motor->m_active = IsActive;
}

// AEHkMotor::InitMotor: makes the motor and gives it to the physics world. Slot 31 of the vtable.
bool AEHkMotor::InitMotor(UBOOL bForceEditor)
{
    if (GIsEditor)
        return true;
    if (bDeleteMe)
        return false;
    ULevel *Level = GetLevel();
    if (!Level)
        return false;
    if (hkMotorPtr)
        return true;
    if (!hkAttachedActor) {
        Physics = PHYS_None;
        return false;
    }
    if (hkAttachedActor->bDeleteMe) {
        Physics = PHYS_None;
        return false;
    }
    if (!hkAttachedActor->HavokData) {
        Physics = PHYS_None;
        return false;
    }
    hkAttachedActor->HavokInitActor(0);
    hkRigidBody *Body = GetBody();
    if (!Body)
        return false;

    FCoords Coords = GMath.UnitCoords * hkAttachedActor->Rotation;
    FVector Axis;
    switch (RotationAxis) {
    case RBA_X:
        Axis = Coords.XAxis;
        break;
    case RBA_Y:
        Axis = Coords.YAxis;
        break;
    case RBA_Z:
        Axis = Coords.ZAxis;
        break;
    }
    hkVector4 HavokAxis;
    ToHavokVector(Axis, 1.0f, HavokAxis);
    hkMotorAction *Motor = new hkMotorAction(Body, HavokAxis, Spin, Gain);
    SetMotorActive(Motor, Active);
    hkMotorPtr = Motor;
    HAVOK_DATA(Level)->World->addAction(Motor);
    return true;
}
