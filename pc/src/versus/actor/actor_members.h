// actor_members.h -- Engine.Actor with its script members and the virtual functions of its own
//
// Names of the virtual functions are the engine's where another build's symbols give the role;
// SaveState, RestoreState and MoveTo are invented.
#ifndef VERSUS_ACTOR_ACTOR_MEMBERS_H
#define VERSUS_ACTOR_ACTOR_MEMBERS_H

#include "../object/script_object_types.h"

struct FActorStateRecord;
struct FCheckResult;
class ULevel;

class AActor : public UObject {
public:
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void Serialize(FArchive &Ar);
    virtual void VirtualSlot22();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual UBOOL IsBlockedBy(const AActor *Other) const;
    virtual FLOAT GetNetPriority(AActor *Sent, FLOAT Time, FLOAT Lag);
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void SaveState(FActorStateRecord *Record);
    virtual void RestoreState(FActorStateRecord *Record);
    virtual void MoveTo(const FVector &NewLocation);
    virtual class UMaterial *GetSkin(INT Index);
    virtual void VirtualSlot39();
    virtual FCoords ToLocal() const;
    virtual FCoords ToWorld() const;
    virtual void VirtualSlot42();
    virtual UBOOL ShouldTrace(AActor *SourceActor, DWORD TraceFlags);
    virtual class UPrimitive *GetPrimitive();
    virtual UBOOL IsOverlapping(AActor *Other, FCheckResult *Hit = 0);
    virtual void VirtualSlot46();
    virtual void SetBase(AActor *NewBase, const FVector &NewFloor, UBOOL bNotifyActor = 1);
    virtual void NotifyAnimEnd(INT Channel);
    virtual void UpdateAnimation(FLOAT DeltaSeconds);
    virtual void FinishAnim();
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
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ULevel *GetLevel() const { return XLevel; }
    void SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers);
    void BeginTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    void EndTouch(AActor *Other, UBOOL bNoNotifySelf);
    void eventTouch(AActor *Other, FVector HitLocation, FVector HitNormal);
    void eventUnTouch(AActor *Other);
    void eventUnTouchInline(AActor *Other);
    void eventDetach(AActor *Other);
    void eventAttach(AActor *Other);
    void eventBaseChange();
    void UpdateRelativeRotation();
    UBOOL HasUnsortedMaterials();
    AActor *SpawnTagged(UClass *SpawnClass, AActor *SpawnOwner, FName SpawnTag,
                        FVector SpawnLocation, FRotator SpawnRotation);
    UBOOL AttachToBone(AActor *Attachment, FName BoneName);

#include "../object/script_members_actor.inl"
};

#endif
