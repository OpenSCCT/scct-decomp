// base_uav.h -- ABaseUAV, the flying drone
#ifndef CAMPAIGN_GAME_AI_BASE_UAV_H
#define CAMPAIGN_GAME_AI_BASE_UAV_H

#include "base_pattern.h"

class AEPawn;
class USound;

// EchelonAI.BaseUAV: 0x7e0 bytes
class ABaseUAV : public ABasePattern {
public:
    FLOAT TimeSinceLost;
    INT LookAroundNb;
    FVector vEnemyLocationInGoalShoot;
    DWORD m_bSeeingSam : 1;
    USound *BackSound;

    virtual ~ABaseUAV() { ConditionalDestroy(); }

    void DroneFindAttackPoint(AEPawn *EPawn, const FVector &vEnemyLocation,
        FVector *out_pvDestination);

    void execAlertNPCsOfAnAttack(FFrame &Stack, void *const Result);
    void execDroneFindAttackPoint(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(ABaseUAV, L"EchelonAI")
};

#endif // CAMPAIGN_GAME_AI_BASE_UAV_H
