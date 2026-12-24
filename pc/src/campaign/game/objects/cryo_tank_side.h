// cryo_tank_side.h -- AECryoTankSide
#ifndef CAMPAIGN_GAME_OBJECTS_CRYO_TANK_SIDE_H
#define CAMPAIGN_GAME_OBJECTS_CRYO_TANK_SIDE_H

#include "gameplay_object.h"
#include "cryo_tank.h"

class AECryoTank;
class AECryoTankInteraction;
class AEPlayerController;
class UMaterial;
class UStaticMesh;
class UTexture;

// EchelonIngredient.ECryoTankSide: 0x440 bytes, 180 virtual functions
class AECryoTankSide : public AEGameplayObject {
public:
    FstVialInfo TestTube;
    TArrayNoInit<FstVialInfo> VialInfos;
    INT iSelectedVial;
    INT iSelMin;
    INT iSelMax;
    AEPlayerController *Mixer;
    AECryoTank *MainCryoTank;
    UStaticMesh *VialLiquidMesh;
    UStaticMesh *TestTubeLiquidMesh;
    UMaterial *selMaterial;

    virtual ~AECryoTankSide() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits = 0);

    void CreatePart(FstVialInfo *info);
    void LinkToTank(AECryoTank *mainTank, AECryoTankInteraction *cryoInt, AEPlayerController *epc);
    void InitAll();
    void SelectVial(const UBOOL &bNext);
    void RefreshVials();
    void MixVial();
    void MixAntidote();

    DECLARE_LAZY_CLASS_IN(AECryoTankSide, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CRYO_TANK_SIDE_H
