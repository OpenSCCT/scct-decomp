// movers.h -- AMover
#ifndef CAMPAIGN_ACTOR_MOVERS_H
#define CAMPAIGN_ACTOR_MOVERS_H

#include "actor.h"
#include "../engine/event_names.h"

class AActor;
class ALight;
class ANavigationPoint;
class USound;
class UTexture;

enum EBumpType {
    BT_PlayerBump,
    BT_PawnBump,
    BT_AnyBump,
};

enum EMoverGlideType {
    MV_MoveByTime,
    MV_GlideByTime,
};

enum EMoverEncroachType {
    ME_StopWhenEncroach,
    ME_ReturnWhenEncroach,
    ME_CrushWhenEncroach,
    ME_IgnoreWhenEncroach,
};

// Engine.Mover: 0x450 bytes, 168 virtual functions
class AMover : public AActor {
public:
    BYTE MoverEncroachType;  // EMoverEncroachType
    BYTE MoverGlideType;  // EMoverGlideType
    BYTE BumpType;  // EBumpType
    BYTE KeyNum;
    BYTE PrevKeyNum;
    BYTE NumKeys;
    BYTE WorldRaytraceKey;
    BYTE BrushRaytraceKey;
    FLOAT MoveTime;
    FLOAT StayOpenTime;
    FLOAT OtherTime;
    INT EncroachDamage;
    DWORD bTriggerOnceOnly : 1;
    DWORD bSlave : 1;
    DWORD bUseTriggered : 1;
    DWORD bDamageTriggered : 1;
    FName PlayerBumpEvent;
    FName BumpEvent;
    AActor *SavedTrigger;
    FLOAT DamageThreshold;
    INT numTriggerEvents;
    AMover *Leader;
    AMover *Follower;
    FLOAT DelayTime;
    USound *OpeningSound;
    USound *OpenedSound;
    USound *OpeningStealthSound;
    USound *ClosedSound;
    USound *ClosingSound;
    USound *LockedSound;
    DWORD bQuietMover : 1;
    FVector KeyPos[8];
    FRotator KeyRot[8];
    FVector BasePos;
    FVector OldPos;
    FVector SavedPos;
    FRotator BaseRot;
    FRotator OldRot;
    FRotator SavedRot;
    FLOAT PhysAlpha;
    FLOAT PhysRate;
    ALight *PerPixelLightsList[4];
    DWORD bDisablePerPixelLights : 1;
    UTexture *Environment;
    BYTE EnvironmentBrightness;
    BYTE HDRBrightness;
    ANavigationPoint *myMarker;
    DWORD bOpening : 1;
    DWORD bDelaying : 1;
    DWORD bClosed : 1;
    DWORD bNoLooping : 1;
    BYTE TriggingType;  // ETriggingType
    FName DynamicEventName;
    DWORD bAddToChangedActorList : 1;
    AActor *GoToActorToInvestigate;

    virtual ~AMover() { ConditionalDestroy(); }
    virtual void performPhysics(FLOAT DeltaSeconds);  // 83: 0x192cc0
    virtual void VirtualSlot166();  // 166
    virtual void VirtualSlot167();  // 167

    void physMover(FLOAT DeltaTime);  // 0x17fb50, the name is that of Versus

    // Events that the scripts define.
    void eventKeyFrameReached()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_KeyFrameReached), 0);
    }
    FVector eventGetBasePos()
    {
        struct {
            FVector ReturnValue;
        } Parms;
        Parms.ReturnValue = FVector(0, 0, 0);
        ProcessEvent(FindFunctionChecked(ENGINE_GetBasePos), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(AMover, L"Engine")
};

#endif // CAMPAIGN_ACTOR_MOVERS_H
