// swinging_door.h -- AESwingingDoor
#ifndef CAMPAIGN_GAME_OBJECTS_SWINGING_DOOR_H
#define CAMPAIGN_GAME_OBJECTS_SWINGING_DOOR_H

#include "base_door.h"

class AActor;
class AEDoorOpener;
class AEGameplayObject;
class AEInteractObject;
class AEKnob;
class AEPawn;
class APawn;
class UStaticMesh;

enum eHandleType {
    SWHT_Normal,
    SWHT_NormalFixed,
    SWHT_PushBar,
    SWHT_None,
};

// EchelonIngredient.ESwingingDoor: 0x5b8 bytes, 196 virtual functions
class AESwingingDoor : public AEBaseDoor {
public:
    UStaticMesh *HandleMesh;
    BYTE HandleType;  // eHandleType
    FRotator FrontRotation;
    FRotator BackRotation;
    DWORD NoOpticCable : 1;
    DWORD NoStealthOpening : 1;
    FstPickLockInfo PickLockSetting;
    BYTE LockPickRestriction;  // eDoorSide
    AEGameplayObject *PrimDockStation;
    AEGameplayObject *SecDockStation;
    AEKnob *handle;
    UStaticMesh *PrimDockMesh;
    UStaticMesh *SecDockMesh;
    DWORD ToggledByNpc : 1;

    virtual ~AESwingingDoor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual void physTrailer(FLOAT DeltaTime);
    virtual void CheckForErrors();
    virtual FLOAT GetOpeningFactor(UBOOL DontCheckOther = 0);
    virtual void Unlock();
    virtual void TurnHandle(AEPawn *pawn, UBOOL bOpen);
    virtual void OpenerChanged(UBOOL bFrontOpener);
    virtual void ForceStatus(const eDoorStatus &status, const eDoorSide &side = eSide_None);
    virtual FRotator GetOpenedRotation(const eDoorSide &side);
    virtual void DoOpen();
    virtual void DoClose();
    virtual void FinishedClosing();
    virtual AEInteractObject *GetInteraction(APawn *pawn);
    virtual void GetActions(APawn *pawn, stDoorAction &op, stDoorAction &st, stDoorAction &ba,
        stDoorAction &br, stDoorAction &cl, stDoorAction &pi, stDoorAction &opt);
    virtual void Toggle(UBOOL b);
    virtual void OpenerTrigger(AEDoorOpener *other, APawn *instigator);
    virtual UBOOL CanGetInteraction(APawn *pawn);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    UBOOL IsLinked();
    void UpdateOpeners();
    void UpdateDock(AEGameplayObject **dock, UStaticMesh *mesh, UBOOL bPrimary);
    FLOAT GetRelativeZ();
    void SetOpeningDirection(AActor *other);

    // Functions that scripts call.
    void execCheckEncroachedObject(FFrame &Stack, void *const Result);
    void execIsLinked(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AESwingingDoor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SWINGING_DOOR_H
