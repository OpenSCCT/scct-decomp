// base_door.h -- AEBaseDoor
#ifndef CAMPAIGN_GAME_OBJECTS_BASE_DOOR_H
#define CAMPAIGN_GAME_OBJECTS_BASE_DOOR_H

#include "gameplay_object.h"
#include "../event_names.h"

class AActor;
class ABrush;
class AEDoorOpener;
class AEInteractObject;
class AEPawn;
class APawn;
class AZoneInfo;
class USound;

enum eDoorSide {
    eSide_None,
    eSide_Front,
    eSide_Back,
    eSide_Both,
};

enum eDoorStatus {
    DST_Closed,
    DST_Opened,
    DST_Opening,
    DST_Closing,
};

enum eDoorType {
    DTY_NotDefine,
    DTY_Swinging,
    DTY_Sliding,
};

enum eGlideType {
    GLIDE_Smooth,
    GLIDE_Linear,
};

enum eInterpolateTo {
    EIT_OpenedPosition,
    EIT_ClosedPosition,
};

// Echelon.EBaseDoor: 0x564 bytes, 196 virtual functions
class AEBaseDoor : public AEGameplayObject {
public:
    // What a character can do with the door: whether it can, the action and the text that offers it.
    struct stDoorAction {
        UBOOL bDoAction;
        BYTE eAction;  // eDoorActions
        FString sAction;

        stDoorAction(const BYTE &action, const FString &str) : bDoAction(0), eAction(action), sAction(str) {}
    };

    DWORD Usable : 1;
    BYTE eLocked;  // eDoorSide
    AEDoorOpener *FrontOpener;
    AEDoorOpener *BackOpener;
    AEBaseDoor *LinkedDoor;
    FLOAT MoveTime;
    FLOAT StayOpenTime;
    DWORD ClosableByNpc : 1;
    BYTE eStatus;  // eDoorStatus
    BYTE eStartSide;  // eDoorSide
    BYTE GlideType;  // eGlideType
    ABrush *Portal;
    BYTE TriggingType;  // ETriggingType
    FName PatternID;
    FName JumpLabel;
    USound *OpeningSound;
    USound *OpenedSound;
    USound *OpeningStealthSound;
    USound *ClosedSound;
    USound *ClosingSound;
    USound *LockedSound;
    USound *BashSound;
    DWORD NoisyDoor : 1;
    DWORD DontPlaySound : 1;
    DWORD SoundAmbianceSplitter : 1;
    TArrayNoInit<AZoneInfo *> ZonesA;
    TArrayNoInit<AZoneInfo *> ZonesB;
    FLOAT AmbianceRadiusA;
    FLOAT AmbianceRadiusB;
    FLOAT FadeInTimeA;
    BYTE FadeInCurveA;  // ESoundFadeType
    FLOAT FadeOutTimeA;
    BYTE FadeOutCurveA;  // ESoundFadeType
    FLOAT Minimum_dBValueA;
    FLOAT MinimumDoor_dBValueA;
    FLOAT FadeInTimeB;
    BYTE FadeInCurveB;  // ESoundFadeType
    FLOAT FadeOutTimeB;
    BYTE FadeOutCurveB;  // ESoundFadeType
    FLOAT Minimum_dBValueB;
    FLOAT MinimumDoor_dBValueB;
    FLOAT Door_dBPad;
    BYTE SplitterType;  // ESplitterType
    DWORD VolumeSplitter : 1;
    BYTE AmbianceFilterPreset;  // ESoundOccluderType
    AActor *LinkedGlass;
    AActor *OcclusionLinkedDoor;
    DWORD bSlave : 1;
    DWORD bBrokenLock : 1;
    DWORD UsedByPlayer : 1;
    DWORD GlassBroken : 1;
    FVector ClosedPosition;
    FVector OpenedPosition;
    FVector TargetPosition;
    FVector RelativeClosedPosition;
    FVector OldPos;
    FVector MiddleFramePosition;
    FRotator ClosedRotation;
    FRotator OpenedRotation;
    FRotator TargetRotation;
    FRotator OldRot;
    FLOAT PhysAlpha;
    FLOAT PhysRate;
    AActor *SavedTrigger;
    FLOAT ForcedOpeningFactor;
    FLOAT LastBumpTime;
    INT NumBump;
    BYTE DoorType;  // eDoorType
    AEBaseDoor *Leader;
    AEBaseDoor *Follower;
    DWORD beeingBashed : 1;
    DWORD bLockedToNPC : 1;
    FLOAT LastTimePlayerEncroach;
    AEPawn *EncroachedPawn;

    virtual ~AEBaseDoor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostPropEditChange(FName ChangedProp);
    virtual void performPhysics(FLOAT DeltaSeconds);
    virtual void SetBase(AActor *NewBase, FVector NewFloor = FVector(0, 0, 1),
        INT bNotifyActor = 1);
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);
    virtual FVector GetChangedActorLocation(APawn *aAPawn);
    virtual INT IsBlockedBy(const AActor *Other, DWORD TraceFlags) const;
    virtual FVector GetVisualLocation();

    // New virtual functions, with their slots.
    virtual void physTrailer(FLOAT DeltaTime) {}  // 180
    virtual void Unlock();  // 181
    virtual void TurnHandle(AEPawn *pawn, UBOOL bOpen) {}  // 182
    virtual void OpenerChanged(UBOOL bFrontOpener);  // 183
    virtual void Close(AEPawn *pawn);  // 184
    virtual void ForceStatus(const eDoorStatus &status, const eDoorSide &side = eSide_None);  // 185
    virtual void ResetStatus();  // 186
    virtual FRotator GetOpenedRotation(const eDoorSide &side);  // 187
    virtual void DoOpen();  // 188
    virtual void DoClose();  // 189
    virtual void FinishedClosing();  // 190
    virtual AEInteractObject *GetInteraction(APawn *pawn);  // 191
    virtual void GetActions(APawn *pawn, stDoorAction &op, stDoorAction &st, stDoorAction &ba,
        stDoorAction &br, stDoorAction &cl, stDoorAction &pi, stDoorAction &opt) {}  // 192
    virtual void Toggle(UBOOL b);  // 193
    virtual void OpenerTrigger(AEDoorOpener *other, APawn *instigator);  // 194
    virtual UBOOL CanDoTrigger(AActor *other, APawn *instigator);  // 195
    virtual UBOOL CanGetInteraction(APawn *pawn);  // 196

    void physMovingBrush(FLOAT DeltaTime);
    void InterpolateTo(eInterpolateTo it);
    FVector GetClosedPos();
    UBOOL IsLocked(AEPawn *pawn);
    eDoorSide GetLocationSide(const FVector &pt, UBOOL bUseClosedDoor = 0);
    UBOOL IsInsideDoor(const FVector &pt);

    // Functions that scripts call.
    void execCanDoTrigger(FFrame &Stack, void *const Result);
    void execGetInteraction(FFrame &Stack, void *const Result);
    void execGetLocationSide(FFrame &Stack, void *const Result);
    void execDoOpen(FFrame &Stack, void *const Result);
    void execFinishedOpening(FFrame &Stack, void *const Result);
    void execDoClose(FFrame &Stack, void *const Result);
    void execFinishedClosing(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventHavokBump(AActor *Other, FVector hitVelocity, FVector HitLocation)
    {
        struct {
            AActor *Other;
            FVector hitVelocity;
            FVector HitLocation;
        } Parms;
        Parms.Other = Other;
        Parms.hitVelocity = hitVelocity;
        Parms.HitLocation = HitLocation;
        ProcessEvent(FindFunctionChecked(ECHELON_HavokBump), &Parms);
    }
    void eventMakeGroupReturn(AActor *Other)
    {
        struct {
            AActor *Other;
        } Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(ECHELON_MakeGroupReturn), &Parms);
    }
    void eventStayOpen()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_StayOpen), 0);
    }
    void eventClose()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_Close), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEBaseDoor, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_BASE_DOOR_H
