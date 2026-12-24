// cruise_missile.h -- AECruiseMissile
#ifndef CAMPAIGN_GAME_OBJECTS_CRUISE_MISSILE_H
#define CAMPAIGN_GAME_OBJECTS_CRUISE_MISSILE_H

#include "gameplay_object.h"

class UStaticMesh;
class UClass;
class AEGameplayObject;
class AActor;
class AECruiseMissileHead;
class AEGameplayObjectPickup;
class AEKeyPad;
class AEMissileInteraction;
class USound;

enum eMissileState {
    CMIS_Closed,
    CMIS_Opening,
    CMIS_Opened,
    CMIS_Closing,
    CMIS_Exploding,
    CMIS_ExtractingTube,
};

// EchelonIngredient.ECruiseMissile: 0x488 bytes, 180 virtual functions
class AECruiseMissile : public AEGameplayObject {
public:
    FsPartInfo HeadInfo;
    FsPartInfo TubeInfo;
    AEGameplayObject *Head;
    AEGameplayObjectPickup *Tube;
    AEKeyPad *KeyPad;
    AECruiseMissileHead *MissileHeadA;
    AECruiseMissileHead *MissileHeadB;
    AEMissileInteraction *MissileIntA;
    AEMissileInteraction *MissileIntB;
    INT iChosenWireA;
    INT iChosenWireB;
    DWORD bPendingCut : 1;
    FLOAT fCutTimer;
    DWORD bDefused : 1;
    BYTE eState;  // eMissileState
    FLOAT CapOpenedOffset;
    FLOAT TubeExtractedOffset;
    FLOAT CurrentOffset;
    USound *OpeningSound;
    USound *CutWireSound;
    USound *BumpSound;

    virtual ~AECruiseMissile() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void RefreshAllParts();
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);
    virtual void NotifyBump(AActor *Other, INT Pill);

    void UpdatePart(AEGameplayObject **part, UClass *objClass, const FsPartInfo &info,
        AEGameplayObject *objBase);
    void SetInteraction(AEMissileInteraction **missileInt, UBOOL bInverted);
    void SwitchState(eMissileState newState);
    INT GetChosenWire(AECruiseMissileHead *missileHead);
    void CutSuccess(AActor *missileHead);
    void Defuse(AECruiseMissileHead *head);
    void Detonate();

    // Functions that scripts call.
    void execSwitchState(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AECruiseMissile, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CRUISE_MISSILE_H
