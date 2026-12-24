// detonator.h -- AEDetonator
#ifndef CAMPAIGN_GAME_OBJECTS_DETONATOR_H
#define CAMPAIGN_GAME_OBJECTS_DETONATOR_H

#include "gameplay_object.h"

class UPrimitive;
class AEGameplayObject;
class AActor;
class AEIRSensor;
class AEPlayerController;
class UMaterial;
class USound;
class UStaticMesh;
class UTexture;

enum eDetonatorState {
    DETSTATE_Emitting,
    DETSTATE_Pause,
    DETSTATE_Defused,
    DETSTATE_Detonated,
};

enum eDetonatorParts {
    eDETONATOR_Base,
    eDETONATOR_Laser,
    eDETONATOR_SolidWire1,
    eDETONATOR_SolidWire2,
    eDETONATOR_SolidWire3,
    eDETONATOR_SolidWire4,
    eDETONATOR_CutWire1,
    eDETONATOR_CutWire2,
    eDETONATOR_CutWire3,
    eDETONATOR_CutWire4,
    eDETONATOR_Digit0,
    eDETONATOR_Digit1,
    eDETONATOR_Digit2,
    eDETONATOR_Digit3,
    eDETONATOR_Digit4,
    eDETONATOR_Digit5,
    eDETONATOR_Digit6,
    eDETONATOR_Digit7,
    eDETONATOR_Digit8,
    eDETONATOR_Digit9,
    eDETONATOR_DigitColumn,
};

enum eDetonatorDigits {
    eDIGIT_MinDecimal,
    eDIGIT_MinUnit,
    eDIGIT_Column,
    eDIGIT_SecDecimal,
    eDIGIT_SecUnit,
};

// EchelonIngredient.EDetonator: 0x488 bytes, 180 virtual functions
class AEDetonator : public AEGameplayObject {
public:
    FLOAT fWireActiveTime;
    FLOAT fWirePauseTime;
    FLOAT fDetonateTimer;
    FLOAT fCutTimer;
    FLOAT fCutAllowedDelay;
    FLOAT fElapsedTime;
    AEDetonator *LinkedDetonator;
    AEIRSensor *LinkedSensor;
    FName DetonatePatternID;
    FName DetonateJumpLabel;
    TArrayNoInit<AEGameplayObject *> Wires;
    TArrayNoInit<AEGameplayObject *> Digits;
    INT iChosenWire;
    INT iSelectedWire;
    INT iCutWire;
    INT iLastSecond;
    DWORD bPendingCut : 1;
    DWORD bCountdownStarted : 1;
    BYTE eState;  // eDetonatorState
    UMaterial *selMaterial;
    UMaterial *redLaserMaterial;
    AEPlayerController *Defuser;
    USound *CutWireSound;
    USound *BeepSecSound;
    USound *BeepLastSound;
    DWORD bHighRes : 1;
    AEGameplayObject *HighResLaser;
    AEDetonator *LinkedHighRes;
    AEDetonator *LinkedLowRes;
    TArrayNoInit<UStaticMesh *> HighResMeshes;

    virtual ~AEDetonator() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void CheckForErrors();
    virtual void RefreshAllParts();
    virtual void Destructed();
    virtual UPrimitive *ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit);
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    void InitAll();
    void CreateDigits();
    void UpdateDigits();
    void UpdatePart(AEGameplayObject **part, const BYTE &val);
    UBOOL IsCutWire(const INT &idx) const;
    void SelectWire(const UBOOL &bNext);
    void PickRandomWire();
    void RefreshWires();
    void UpdateWireEffects();
    void CutWire();
    void Detonate();
    void StartCountdown();
    void StopCountdown();
    void PendingCut();
    void LinkHighRes(AEDetonator *highRes);

    // Functions that scripts call.
    void execDetonate(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEDetonator, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_DETONATOR_H
