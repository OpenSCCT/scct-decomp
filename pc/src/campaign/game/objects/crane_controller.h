// crane_controller.h -- AECraneController
#ifndef CAMPAIGN_GAME_OBJECTS_CRANE_CONTROLLER_H
#define CAMPAIGN_GAME_OBJECTS_CRANE_CONTROLLER_H

#include "gameplay_object.h"
#include "../ingredient_event_names.h"

class AEGameplayObject;
class AECraneControllerStick;
class AECruiseMissile;
class AEPlayerController;
class AEVolumeTrigger;
class UStaticMesh;

enum eCraneState {
    CRNSTATE_Idle,
    CRNSTATE_InUse,
};

// EchelonIngredient.ECraneController: 0x454 bytes, 180 virtual functions
class AECraneController : public AEGameplayObject {
public:
    AEGameplayObject *CraneBeam;
    AEGameplayObject *CraneArm;
    AEGameplayObject *CraneClaw;
    AEGameplayObject *Chains;
    AECruiseMissile *CruiseMissile;
    AEVolumeTrigger *DetectionVolume;
    FLOAT RailHalfLength;
    FLOAT BeamHalfLength;
    FLOAT CableLengthMin;
    FLOAT CableLengthMax;
    FLOAT BeamMovementSpeed;
    FLOAT ArmMovementSpeed;
    FLOAT ClawMovementSpeed;
    AEPlayerController *User;
    AECraneControllerStick *Stick;
    BYTE eState;  // eCraneState
    FVector BeamInitialLocation;
    DWORD bAutoPositionning : 1;
    UStaticMesh *ChainMesh;
    DWORD bSimulateAlain : 1;

    virtual ~AECraneController() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void RefreshAllParts();
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    // Events that the scripts define.
    void eventPlayClaw(UBOOL bPlay)
    {
        struct {
            UBOOL bPlay;
        } Parms;
        Parms.bPlay = bPlay;
        ProcessEvent(FindFunctionChecked(INGREDIENT_PlayClaw), &Parms);
    }
    void eventPlayLilRail(UBOOL bPlay)
    {
        struct {
            UBOOL bPlay;
        } Parms;
        Parms.bPlay = bPlay;
        ProcessEvent(FindFunctionChecked(INGREDIENT_PlayLilRail), &Parms);
    }
    void eventPlayRail(UBOOL bPlay)
    {
        struct {
            UBOOL bPlay;
        } Parms;
        Parms.bPlay = bPlay;
        ProcessEvent(FindFunctionChecked(INGREDIENT_PlayRail), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AECraneController, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CRANE_CONTROLLER_H
