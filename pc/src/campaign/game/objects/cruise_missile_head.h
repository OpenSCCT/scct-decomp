// cruise_missile_head.h -- AECruiseMissileHead
#ifndef CAMPAIGN_GAME_OBJECTS_CRUISE_MISSILE_HEAD_H
#define CAMPAIGN_GAME_OBJECTS_CRUISE_MISSILE_HEAD_H

#include "gameplay_object.h"

class AEGameplayObject;
class AECruiseMissile;
class AEMissileInteraction;
class AEPlayerController;
class UMaterial;
class USound;
class UStaticMesh;
class UTexture;

// EchelonIngredient.ECruiseMissileHead: 0x42c bytes, 180 virtual functions
class AECruiseMissileHead : public AEGameplayObject {
public:
    AECruiseMissile *Missile;
    AEPlayerController *Defuser;
    TArrayNoInit<AEGameplayObject *> Wires;
    TArrayNoInit<UStaticMesh *> WireMeshes;
    UMaterial *selMaterial;
    USound *CutWireSound;
    INT iSelectedWire;
    DWORD bInverted : 1;

    virtual ~AECruiseMissileHead() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    void LinkToMissile(AECruiseMissile *missile, AEMissileInteraction *missileInt,
        AEPlayerController *epc);
    void InitAll();
    void CreateWire(AEGameplayObject **wire, INT i);
    void SelectWire(const UBOOL &bNext);
    void RefreshWires();

    DECLARE_LAZY_CLASS_IN(AECruiseMissileHead, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CRUISE_MISSILE_HEAD_H
