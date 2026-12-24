// global_mission_manager.h -- UEGlobalMissionManager
#ifndef CAMPAIGN_GAME_MISSION_GLOBAL_MISSION_MANAGER_H
#define CAMPAIGN_GAME_MISSION_GLOBAL_MISSION_MANAGER_H

#include "../../object/object.h"

class APlayerController;
class ULevel;

// Echelon.EGlobalMissionManager: 0x38 bytes, 24 virtual functions
class UEGlobalMissionManager : public UObject {
public:
    ULevel *Level;
    TArrayNoInit<APlayerController *> playerList;

    UEGlobalMissionManager();
    virtual ~UEGlobalMissionManager() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(UEGlobalMissionManager, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_GLOBAL_MISSION_MANAGER_H
