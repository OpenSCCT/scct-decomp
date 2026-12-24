// game_info_class.h -- AGameInfo
#ifndef CAMPAIGN_ENGINE_GAME_INFO_CLASS_H
#define CAMPAIGN_ENGINE_GAME_INFO_CLASS_H

#include "../actor/level_infos.h"

class AEVariable;
class APlayerController;

// Engine.GameInfo: 0x2fc bytes, 167 virtual functions
class AGameInfo : public AInfo {
public:
    FStringNoInit DefaultPlayerClassName;
    APlayerController *PlayerC;
    FLOAT VisFullyThreshold;
    FLOAT VisMostlyThreshold;
    FLOAT VisPartiallyThreshold;
    FLOAT VisBarelyThreshold;
    FLOAT VisSpeedGain;
    FLOAT VisCrouchMul;
    DWORD UseRumble : 1;
    DWORD NoBlood : 1;
    DWORD bNoRDReact : 1;
    DWORD bIsHost : 1;
    TArrayNoInit<APlayerController *> pPlayerList;
    UClass *PlayerControllerClass;  // class<Engine.PlayerController>
    FStringNoInit PlayerControllerClassName;

    virtual ~AGameInfo() { ConditionalDestroy(); }

    // New virtual functions, with their slots.
    virtual AEVariable *GetGameVarObject() { return 0; }  // 166

    DECLARE_LAZY_CLASS_IN(AGameInfo, L"Engine")
};

#endif // CAMPAIGN_ENGINE_GAME_INFO_CLASS_H
