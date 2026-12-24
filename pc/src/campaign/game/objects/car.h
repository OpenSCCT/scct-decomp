// car.h -- AECar
#ifndef CAMPAIGN_GAME_OBJECTS_CAR_H
#define CAMPAIGN_GAME_OBJECTS_CAR_H

#include "gameplay_object.h"

class UStaticMesh;
class AEGameplayObject;
class AActor;

// EchelonIngredient.ECar: 0x72c bytes, 180 virtual functions
class AECar : public AEGameplayObject {
public:
    FsPartInfo FL_Wheel;
    FsPartInfo FR_Wheel;
    FsPartInfo RL_Wheel;
    FsPartInfo RR_Wheel;
    FsPartInfo FL_Door;
    FsPartInfo FR_Door;
    FsPartInfo RL_Door;
    FsPartInfo RR_Door;
    FsPartInfo Rear_Door;
    FsPartInfo FL_Window;
    FsPartInfo FR_Window;
    FsPartInfo RL_Window;
    FsPartInfo RR_Window;
    FsPartInfo Front_Window;
    FsPartInfo Rear_Window;
    FsPartInfo L_Mirror;
    FsPartInfo R_Mirror;
    FsPartInfo FL_Light;
    FsPartInfo FR_Light;
    FsPartInfo RL_Light;
    FsPartInfo RR_Light;
    FsPartInfo Hood;
    TArrayNoInit<FsPartInfo> MoreParts;
    AEGameplayObject *goFL_Wheel;
    AEGameplayObject *goFR_Wheel;
    AEGameplayObject *goRL_Wheel;
    AEGameplayObject *goRR_Wheel;
    AEGameplayObject *goFL_Door;
    AEGameplayObject *goFR_Door;
    AEGameplayObject *goRL_Door;
    AEGameplayObject *goRR_Door;
    AEGameplayObject *goRear_Door;
    AEGameplayObject *goFL_Window;
    AEGameplayObject *goFR_Window;
    AEGameplayObject *goRL_Window;
    AEGameplayObject *goRR_Window;
    AEGameplayObject *goFront_Window;
    AEGameplayObject *goRear_Window;
    AEGameplayObject *goL_Mirror;
    AEGameplayObject *goR_Mirror;
    AEGameplayObject *goFL_Light;
    AEGameplayObject *goFR_Light;
    AEGameplayObject *goRL_Light;
    AEGameplayObject *goRR_Light;
    AEGameplayObject *goHood;
    TArrayNoInit<AEGameplayObject *> goMoreParts;

    virtual ~AECar() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostScriptDestroyed();
    virtual void SelectLinked(TArray<AActor *> &LinkedActors);
    virtual void RefreshAllParts();
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &sm, const FZoneBits *_zonebits);

    void UpdatePart(AEGameplayObject **part, const FsPartInfo &info, AEGameplayObject *partBase,
        UBOOL bGlass = 0);

    DECLARE_LAZY_CLASS_IN(AECar, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CAR_H
