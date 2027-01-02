// mope.h -- AEMope
#ifndef CAMPAIGN_GAME_OBJECTS_MOPE_H
#define CAMPAIGN_GAME_OBJECTS_MOPE_H

#include "accessory.h"

class UCleanerShader;
class UMaterial;
class UTexture;

// EchelonIngredient.EMope: 0x408 bytes, 180 virtual functions
class AEMope : public AEAccessory {
public:
    UCleanerShader *cleaner;
    UMaterial *dirtyFloorMaterial;

    virtual ~AEMope() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits);

    DECLARE_LAZY_CLASS_IN(AEMope, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_MOPE_H
