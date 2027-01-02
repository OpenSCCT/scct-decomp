// motor_actor.h -- AEHkMotor, an actor that turns the body of another one
#ifndef CAMPAIGN_PHYSICS_MOTOR_ACTOR_H
#define CAMPAIGN_PHYSICS_MOTOR_ACTOR_H

#include "havok_bodies.h"
#include "joint_views.h"

#include "../lib/havok/actions/motor_action.h"

// EHkMotor.eRigidBodyAxis of the script
enum ERigidBodyAxis {
    RBA_X,
    RBA_Y,
    RBA_Z
};

// Engine.EHkMotor: 0x2cc bytes
class AEHkMotor : public AActor {
public:
    THavokPointer<hkMotorAction> hkMotorPtr;        // 0x2b4
    AActor        *hkAttachedActor;         // 0x2b8
    BYTE           RotationAxis;            // 0x2bc ERigidBodyAxis
    FLOAT          Spin;                    // 0x2c0
    FLOAT          Gain;                    // 0x2c4
    DWORD          Active : 1;              // 0x2c8

    AEHkMotor();                                                // 0xa3ed0

    virtual void Serialize(FArchive &Ar);                       // 10: 0xa38a0
    virtual UBOOL CheckOwnerUpdated();                          // 73: 0xa3b30

    hkRigidBody *GetBody();                                     // 0xa3d60, the name is invented

    // VIEW: slot 31, which the shared header declares as HavokInitActor with another result. Retail
    // sets one byte. The name is invented.
    bool InitMotor(UBOOL bForceEditor);                         // 0xa3d80

    DECLARE_LAZY_CLASS_IN(AEHkMotor, L"Engine")
};

// Lengths and directions of the game in the units of the library
void ToHavokVector(const FVector &Vector, FLOAT Scale, hkVector4 &Result);      // 0xa00e0

#endif // CAMPAIGN_PHYSICS_MOTOR_ACTOR_H
