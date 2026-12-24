// helicopter.h -- AEHelicopter
#ifndef CAMPAIGN_GAME_OBJECTS_HELICOPTER_H
#define CAMPAIGN_GAME_OBJECTS_HELICOPTER_H

#include "gameplay_object.h"

class UStaticMesh;
class AEGameplayObject;
class AELight;

// EchelonIngredient.EHelicopter: 0x494 bytes, 180 virtual functions
class AEHelicopter : public AEGameplayObject {
public:
    FsPartInfo MainRotor;
    FsPartInfo MainRotorBlured;
    FsPartInfo TailRotor;
    FsPartInfo TailRotorBlured;
    DWORD ShowSmoothMovement : 1;
    AELight *lgtSpot;
    AEGameplayObject *goMainRotor;
    AEGameplayObject *goMainRotorBlured;
    AEGameplayObject *goTailRotor;
    AEGameplayObject *goTailRotorBlured;

    virtual ~AEHelicopter() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void RefreshAllParts();
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    void UpdatePart(AEGameplayObject **part, const FsPartInfo &info);

    DECLARE_LAZY_CLASS_IN(AEHelicopter, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_HELICOPTER_H
