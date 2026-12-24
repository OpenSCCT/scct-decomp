// crane_controller_stick.h -- AECraneControllerStick
#ifndef CAMPAIGN_GAME_OBJECTS_CRANE_CONTROLLER_STICK_H
#define CAMPAIGN_GAME_OBJECTS_CRANE_CONTROLLER_STICK_H

#include "gameplay_object.h"

class UStaticMesh;
class AEGameplayObject;
class AECraneController;
class AEPlayerController;

// EchelonIngredient.ECraneControllerStick: 0x44c bytes, 180 virtual functions
class AECraneControllerStick : public AEGameplayObject {
public:
    AECraneController *CraneController;
    AEPlayerController *User;
    FsPartInfo StickInfo;
    FsPartInfo LevelerInfo;
    AEGameplayObject *Stick;
    AEGameplayObject *Leveler;

    virtual ~AECraneControllerStick() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    void LinkToController(AECraneController *contrl, AEPlayerController *epc);
    void CreatePart(AEGameplayObject **part, FsPartInfo *info);
    void MoveStick(const FLOAT &fVertical, const FLOAT &fHorizontal, const FLOAT &fDelta);
    void GetStickValue(INT &fStickAxis, const FLOAT &fKeyMovement, const FLOAT &fDelta);
    void MoveLeveler(const UBOOL &bUp, const UBOOL &bDown, const FLOAT &delta);

    DECLARE_LAZY_CLASS_IN(AECraneControllerStick, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CRANE_CONTROLLER_STICK_H
