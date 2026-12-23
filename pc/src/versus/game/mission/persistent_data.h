#ifndef VERSUS_GAME_MISSION_PERSISTENT_DATA_H
#define VERSUS_GAME_MISSION_PERSISTENT_DATA_H

#include "persistent_data_types.h"

class USPlayerProfile;

class USPersistentData : public UPersistentData {
public:
    UBOOL eventCurLevelIsTutorial(INT &NumTut, INT &NumTeam);

    USPlayerProfile *PlayerProfile;
};

USPersistentData *GetMgmPersistentData();

#endif
