// gameplay_object_natives.cpp -- script natives of AEGameplayObject
#include "../../script/script_frame.h"
#include "../../actor/actor.h"
#include "../../math/core_math.h"
#include "../../object/object_enums.h"
#include "../../softbody/soft_body_actor.h"
#include "gameplay_object.h"

// AEGameplayObject::execProcessDamage: script native. Damages the object.
void AEGameplayObject::execProcessDamage(FFrame &Stack, void *const Result)
{
    P_GET_INT(Damage);
    P_GET_BYTE(DamageType);
    P_GET_VECTOR(HitLocation);
    P_GET_VECTOR(HitNormal);
    P_FINISH;

    ProcessDamage(Damage, (EDamageType)DamageType, HitLocation, HitNormal);
}

// AEGameplayObject::execAddForce: script native. Lets the physics engine move the object when a
// force acts on it.
void AEGameplayObject::execAddForce(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Force);
    P_GET_VECTOR(ForcePt);
    P_FINISH;

    if (bUsePhysic && Force != GDefaultVector)
        SetPhysics(PHYS_Havok, 0, FVector(0, 0, 1), 0);
}

// AEGameplayObject::execAddTorque: script native. Lets the physics engine move the object when a
// torque acts on it.
void AEGameplayObject::execAddTorque(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Torque);
    P_FINISH;

    if (bUsePhysic && Torque != GDefaultVector)
        SetPhysics(PHYS_Havok, 0, FVector(0, 0, 1), 0);
}

// AEGameplayObject::execCheckSBOwner: script native. Tells the soft body that carries the object
// about a push.
void AEGameplayObject::execCheckSBOwner(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Momentum);
    P_FINISH;

    if (Base && Base->bIsSoftBody && Momentum != GDefaultVector)
        ((AESoftBodyActor *)Base)->VirtualSlot167(this, Momentum);
}

// AEGameplayObject::execHasPower: script native. Whether the object has electricity.
void AEGameplayObject::execHasPower(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(UBOOL *)Result = HasPower();
}

// AEGameplayObject::execGetFirstTriggeredObject: script native. The object that this one switches.
void AEGameplayObject::execGetFirstTriggeredObject(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(AActor **)Result = GetFirstTriggeredObject();
}

// AEGameplayObject::execSendPattern: script native. Starts the patterns that wait for an event of
// the object.
void AEGameplayObject::execSendPattern(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Event);
    P_GET_OBJECT(APawn, Instigator);
    P_FINISH;

    SendPattern((eGOMsgEvent)Event, Instigator);
}
