// turret.h -- AETurret
#ifndef CAMPAIGN_GAME_OBJECTS_TURRET_H
#define CAMPAIGN_GAME_OBJECTS_TURRET_H

#include "base_turret.h"

class AETurretConsole;
class UMaterial;

enum eTurretEvent {
    eTUREVT_On,
    eTUREVT_Off,
    eTUREVT_Engaged,
    eTUREVT_Malfunction,
};

// EchelonIngredient.ETurret.stTurretEventInfo: 0xc bytes
struct FstTurretEventInfo {
    UMaterial *ScreenMat;
    UMaterial *GlowMat;
    UMaterial *LightMat;
};

// EchelonIngredient.ETurret: 0x550 bytes, 197 virtual functions
class AETurret : public AEBaseTurret {
public:
    AETurretConsole *Console;
    TArrayNoInit<FstTurretEventInfo> TurretMatInfos;
    INT ScreenMatIdx;
    INT GlowMatIdx;
    INT LightMatIdx;

    virtual ~AETurret() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void EnteredState(const eSensorState &newState);

    DECLARE_LAZY_CLASS_IN(AETurret, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_TURRET_H
