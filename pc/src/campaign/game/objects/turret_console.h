// turret_console.h -- AETurretConsole
#ifndef CAMPAIGN_GAME_OBJECTS_TURRET_CONSOLE_H
#define CAMPAIGN_GAME_OBJECTS_TURRET_CONSOLE_H

#include "gameplay_object.h"

class AEPlayerController;
class AETurret;
class UMaterial;
class UTexture;

// EchelonIngredient.ETurretConsole: 0x418 bytes, 180 virtual functions
class AETurretConsole : public AEGameplayObject {
public:
    AETurret *Turret;
    INT LapScreenMaterialIndex;
    UMaterial *LapScreenSaver;
    UMaterial *LapScreenEngage;
    UMaterial *LapScreenOff;
    UMaterial *LapScreenMalfunction;
    FLOAT PowerSaveAfter;

    virtual ~AETurretConsole() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void Hacked(const eGOMsgEvent &event, AEPlayerController *hacker);
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits);

    DECLARE_LAZY_CLASS_IN(AETurretConsole, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_TURRET_CONSOLE_H
