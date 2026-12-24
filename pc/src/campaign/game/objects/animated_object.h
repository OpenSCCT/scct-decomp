// animated_object.h -- AEAnimatedObject
#ifndef CAMPAIGN_GAME_OBJECTS_ANIMATED_OBJECT_H
#define CAMPAIGN_GAME_OBJECTS_ANIMATED_OBJECT_H

#include "gameplay_object.h"

class AActor;

// EchelonIngredient.EAnimatedObject.sAttachedActorInfo: 0x20 bytes
struct FsAttachedActorInfo {
    AActor *AttachedActor;
    FName AttachBone;
    FVector AttachRelativeLocation;
    FRotator AttachRelativeRotation;
};

// EchelonIngredient.EAnimatedObject: 0x430 bytes, 180 virtual functions
class AEAnimatedObject : public AEGameplayObject {
public:
    FName NeutralPoseAnim;
    DWORD bLoopNeutral : 1;
    DWORD bCycleAnims : 1;
    DWORD bNoRootMotionFirstAnim : 1;
    DWORD bShowAfterFirstTrigger : 1;
    DWORD bLoopAnims : 1;
    DWORD bFirstAnimOnlyOnce : 1;
    DWORD bHideAfterAnimations : 1;
    TArrayNoInit<FName> NeutralAnims;
    TArrayNoInit<FName> TriggeredAnimations;
    TArrayNoInit<FsAttachedActorInfo> AttachList;
    INT CurrentAnimIndex;
    INT TriggerBuffer;

    virtual ~AEAnimatedObject() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostPropEditChange(FName ChangedProp);
    virtual void CheckForErrors();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    DECLARE_LAZY_CLASS_IN(AEAnimatedObject, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_ANIMATED_OBJECT_H
