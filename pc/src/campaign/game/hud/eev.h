// eev.h -- UEEEV
#ifndef CAMPAIGN_GAME_HUD_EEV_H
#define CAMPAIGN_GAME_HUD_EEV_H

#include "../../object/object.h"
#include "../../actor/actor.h"
#include "../event_names.h"

class AActor;
class AELaserMicVolume;
class AEPlayerController;

// Echelon.EEEV: 0x84 bytes, 24 virtual functions
class UEEEV : public UObject {
public:
    AEPlayerController *EPC;
    DWORD bActive : 1;
    TArrayNoInit<AActor *> ScannedObjects;
    AActor *EEVTarget;
    DWORD bScanned : 1;
    INT iTargetFlag;
    BYTE eCurrentAction;  // eEEVActions
    FLOAT fElapsedScanTime;
    FLOAT fElapsedLaserTime;
    DWORD bPrevInteraction : 1;
    FVector LaserMicPosition;
    DWORD LaserLocked : 1;
    AELaserMicVolume *CurrVolume;
    TArrayNoInit<FLOAT> FOVs;
    FLOAT CurrentFOV;
    INT ZoomIdx;
    INT CameraModeEEV;

    virtual ~UEEEV() { ConditionalDestroy(); }

    UBOOL RefreshTargetFlags();
    void ProcessAction(const eEEVActions &eAction);
    void Tick(const FLOAT &deltaTime);

    // Events that the scripts define.
    void eventPlayLockSound()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PlayLockSound), 0);
    }

    DECLARE_LAZY_CLASS_IN(UEEEV, L"Echelon")
};

#endif // CAMPAIGN_GAME_HUD_EEV_H
