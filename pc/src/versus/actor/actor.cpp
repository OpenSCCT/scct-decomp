// actor.cpp -- short AActor virtual functions with their plain calling convention
#include "actor_members.h"
#include "../math/core_math_functions.h"

class AZoneInfo : public AActor {
public:
#include "../object/script_members_zone_info.inl"
};

class ALevelInfo : public AZoneInfo {
public:
#include "../object/script_members_level_info.inl"
};

class AMover : public AActor {
public:
    virtual void SaveState(FActorStateRecord *Record);
#include "../object/script_members_mover.inl"
};

class UMeshInstance : public UObject {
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
    virtual void VirtualSlot35();
    virtual void UpdateAnimation(FLOAT DeltaSeconds);
};
class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *InOwner);
};
class ULevel : public UObject {
public:
    UBOOL FarMoveActor(AActor *Actor, const FVector &DestLocation, UBOOL bTest = 0,
                       UBOOL bNoCheck = 0, UBOOL bAttachedMove = 0);
};

template<class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

// Engine.Light
class ALight : public AActor {
public:
    virtual void ClampCoronaSize(FLOAT &Width, FLOAT &Height);
#include "../object/script_members_light.inl"
};

// What slot 35 of an actor saves for the caller; only the members used here are named.
struct FActorStateRecord {
    BYTE unk_0[0x18];
    FVector SimInterpolate;
};

// ALight, slot 77: limits both values to the light's corona size range. Its name is invented.
void ALight::ClampCoronaSize(FLOAT &Width, FLOAT &Height)
{
    Width = Clamp(Width, MinCoronaSize, MaxCoronaSize);
    Height = Clamp(Height, MinCoronaSize, MaxCoronaSize);
}

// AActor::UpdateAnimation
void AActor::UpdateAnimation(FLOAT DeltaSeconds)
{
    if (Mesh)
        Mesh->MeshGetInstance(this)->UpdateAnimation(DeltaSeconds);
}

// AActor::NotifyAnimEnd
void AActor::NotifyAnimEnd(INT Channel)
{
    if (IsProbing(NAME_AnimEnd)) {
        INT Parms = Channel;
        ProcessEvent(FindFunctionChecked(NAME_AnimEnd), &Parms);
    }
}

// AActor::GetNetPriority
FLOAT AActor::GetNetPriority(AActor *Sent, FLOAT Time, FLOAT Lag)
{
    if (bAlwaysRelevant)
        return Min(NetUpdateFrequency * 0.1f, 1.f) * NetPriority * Time;
    return Time * NetPriority;
}

// AMover, slot 35: adds the interpolation target to what every actor saves.
void AMover::SaveState(FActorStateRecord *Record)
{
    Record->SimInterpolate = SimInterpolate;
    AActor::SaveState(Record);
}

// AActor, slot 37: moves the actor without a collision check.
void AActor::MoveTo(const FVector &NewLocation)
{
    XLevel->FarMoveActor(this, NewLocation, 0, 1, 1);
}

// AActor::ProcessEvent: script events run once the level has begun play.
void AActor::ProcessEvent(UFunction *Function, void *Parms, void *Result)
{
    if (Level->bBegunPlay)
        UObject::ProcessEvent(Function, Parms, Result);
}
