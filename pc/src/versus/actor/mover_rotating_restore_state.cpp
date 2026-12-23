// mover_rotating_restore_state.cpp -- AMoverRotating::RestoreState
#include "../object/script_object_types.h"

struct FActorStateRecord;

extern const FVector &GMath_UnitZ;

inline INT appTrunc(FLOAT F) { return (INT)F; }

inline UBOOL operator!=(const FVector &A, const FVector &B)
{
    return A.X != B.X || A.Y != B.Y || A.Z != B.Z;
}

// Engine.Actor: 0x2f8 bytes. SaveState and RestoreState are invented names.
class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void SaveState(FActorStateRecord *Record);
    virtual void RestoreState(FActorStateRecord *Record);
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void setPhysics(BYTE NewPhysics, AActor *NewFloor, const FVector &NewFloorV);

#include "../object/script_members_actor.inl"
};

// Engine.Mover: 0x4e8 bytes
class AMover : public AActor {
public:
#include "../object/script_members_mover.inl"
};

// Engine.MoverRotating: 0x500 bytes
class AMoverRotating : public AMover {
public:
    virtual void RestoreState(FActorStateRecord *Record);

    INT SimOldRotPitch;
    INT SimOldRotYaw;
    INT SimOldRotRoll;
    FRotator RealRotation;
};

// Engine.Actor.EPhysics
enum EPhysics { PHYS_MovingBrush = 15 };

// What an actor saves before the network update; only the members used here are named.
struct FActorStateRecord {
    BYTE unk_0[0x18];
    FVector SimInterpolate;
};

// AMoverRotating, slot 36: starts the interpolation the server has just sent.
void AMoverRotating::RestoreState(FActorStateRecord *Record)
{
    AActor::RestoreState(Record);
    if (Record->SimInterpolate != SimInterpolate) {
        OldPos = SimOldPos;
        PhysAlpha = SimInterpolate.X * 0.01f;
        PhysRate = SimInterpolate.Y * 0.01f;
        OldRot.Yaw = SimOldRotYaw;
        OldRot.Pitch = SimOldRotPitch;
        OldRot.Roll = SimOldRotRoll;
        INT Keys = appTrunc(SimInterpolate.Z);
        KeyNum = Keys;
        PrevKeyNum = Keys >> 8;
        setPhysics(PHYS_MovingBrush, 0, GMath_UnitZ);
        bInterpolating = 1;
    }
}
