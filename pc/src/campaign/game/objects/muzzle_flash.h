// muzzle_flash.h -- AEMuzzleFlash
#ifndef CAMPAIGN_GAME_OBJECTS_MUZZLE_FLASH_H
#define CAMPAIGN_GAME_OBJECTS_MUZZLE_FLASH_H

#include "../../actor/actor.h"
#include "../event_names.h"

class UStaticMesh;
class AActor;
class AELight;

// Echelon.EMuzzleFlash: 0x2e0 bytes, 166 virtual functions
class AEMuzzleFlash : public AActor {
public:
    FLOAT DefaultLength;
    FLOAT DefaultDrawScale;
    FLOAT DistanceScale;
    FVector DefaultDrawScale3D;
    AELight *Light;
    DWORD bUseLight : 1;
    FLOAT flashTime;
    DWORD bFlashed : 1;
    INT RotationAngle;

    virtual ~AEMuzzleFlash() { ConditionalDestroy(); }

    // Events that the scripts define.
    void eventSetupRelative(AActor *NewBase, FVector offset, UStaticMesh *Mesh)
    {
        struct {
            AActor *NewBase;
            FVector offset;
            UStaticMesh *Mesh;
        } Parms;
        Parms.NewBase = NewBase;
        Parms.offset = offset;
        Parms.Mesh = Mesh;
        ProcessEvent(FindFunctionChecked(ECHELON_SetupRelative), &Parms);
    }
    void eventFlash(FLOAT duration)
    {
        struct {
            FLOAT duration;
        } Parms;
        Parms.duration = duration;
        ProcessEvent(FindFunctionChecked(ECHELON_Flash), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AEMuzzleFlash, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_MUZZLE_FLASH_H
