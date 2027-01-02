// gameplay_object_display.h -- AEGameplayObjectDisplay
#ifndef CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_DISPLAY_H
#define CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_DISPLAY_H

#include "gameplay_object_light.h"

class UMaterial;
class UTexture;

// EchelonIngredient.EGameplayObjectDisplay: 0x43c bytes, 180 virtual functions
class AEGameplayObjectDisplay : public AEGameplayObjectLight {
public:
    INT ScreenMaterialIndex;
    UMaterial *OffMaterial;
    UMaterial *MalfunctionMaterial;
    UMaterial *BackupScreenMaterial;
    UMaterial *DefaultScreenMaterial;
    DWORD bUseStateAsDamaged : 1;
    DWORD bForceNoImage : 1;
    DWORD NoTurnOnSound : 1;
    DWORD bAdTexActive : 1;

    virtual ~AEGameplayObjectDisplay() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits);
    virtual bool HasAdvertisement();

    DECLARE_LAZY_CLASS_IN(AEGameplayObjectDisplay, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_DISPLAY_H
