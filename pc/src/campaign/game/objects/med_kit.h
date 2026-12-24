// med_kit.h -- AEMedKit
#ifndef CAMPAIGN_GAME_OBJECTS_MED_KIT_H
#define CAMPAIGN_GAME_OBJECTS_MED_KIT_H

#include "gameplay_object.h"

class AEGameplayObject;
class UStaticMesh;

// EchelonIngredient.EMedKit: 0x424 bytes, 180 virtual functions
class AEMedKit : public AEGameplayObject {
public:
    INT Shots;
    INT RestorationPerShot;
    AEGameplayObject *MyDoor;
    UStaticMesh *DoorMesh;
    TArrayNoInit<FsPartInfo> MedInfos;
    TArrayNoInit<AEGameplayObject *> Medicaments;

    virtual ~AEMedKit() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    UBOOL IsClosed() const;
    void TriggerDoor(bool bOpen);

    DECLARE_LAZY_CLASS_IN(AEMedKit, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_MED_KIT_H
