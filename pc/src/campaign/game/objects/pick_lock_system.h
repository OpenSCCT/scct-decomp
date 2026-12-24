// pick_lock_system.h -- AEPickLockSystem
#ifndef CAMPAIGN_GAME_OBJECTS_PICK_LOCK_SYSTEM_H
#define CAMPAIGN_GAME_OBJECTS_PICK_LOCK_SYSTEM_H

#include "gameplay_object.h"
#include "../ingredient_event_names.h"

class AEGameplayObject;
class AActor;
class AEPlayerController;
class USound;
class UStaticMesh;

enum eTelemLedAction {
    eTELEMACT_On,
    eTELEMACT_Off,
    eTELEMACT_Toggle,
};

enum eTelemDeviceState {
    eTELEMSTATE_Idle,
    eTELEMSTATE_Transfering,
    eTELEMSTATE_Transferred,
};

// EchelonIngredient.EPickLockSystem.stLockPickMeshBone: 0xc bytes
struct FstLockPickMeshBone {
    AEGameplayObject *Object;
    FName Bone;
    UStaticMesh *Mesh;
};

// EchelonIngredient.EPickLockSystem: 0x48c bytes, 180 virtual functions
class AEPickLockSystem : public AEGameplayObject {
public:
    INT CurrentPin;
    BYTE CurrentQuadrant;  // ePickLockQuadrant
    FLOAT PrevF;
    FLOAT PrevS;
    FLOAT fTimeElapsedInQuadrant;
    INT TiltInQuadrant;
    AEPlayerController *PickLocker;
    FstPickLockInfo PickLockSetting;
    INT C_LIGHT_LINK;
    INT C_LIGHT_TRANSFER;
    INT C_LIGHT_READY;
    DWORD bUseTelemetric : 1;
    BYTE eDeviceState;  // eTelemDeviceState
    INT iBlinkTimes;
    FLOAT PickLockTimer;
    USound *StartLockPick;
    USound *ReleasePine;
    USound *FindPine;
    USound *TryLockPick;
    USound *OpenLock;
    TArrayNoInit<FstLockPickMeshBone> LinkedParts;
    FstLockPickMeshBone TelemetricBase;
    FstLockPickMeshBone TelemetricMale;
    FstLockPickMeshBone TelemetricFemale;

    virtual ~AEPickLockSystem() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot);

    void Init(AEPlayerController *instigator, const AActor *object, const FstPickLockInfo &info,
        UBOOL bTelemetric = 0);
    void CreatePart(FstLockPickMeshBone *link, UBOOL bSetMesh);

    // Events that the scripts define.
    void eventSwitchLed(INT lightID, BYTE eAction)
    {
        struct {
            INT lightID;
            BYTE eAction;
        } Parms;
        Parms.lightID = lightID;
        Parms.eAction = eAction;
        ProcessEvent(FindFunctionChecked(INGREDIENT_SwitchLed), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEPickLockSystem, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_PICK_LOCK_SYSTEM_H
