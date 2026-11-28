#ifndef VERSUS_PERSISTENT_DATA_H
#define VERSUS_PERSISTENT_DATA_H

#include "versus_persistent_data_types.h"

class USPlayerProfile;

class USPersistentData : public UPersistentData {
public:
    UBOOL eventCurLevelIsTutorial(INT &NumTut, INT &NumTeam);

    USPlayerProfile *PlayerProfile;
    UBOOL eventCurLevelIsTutorial(INT &Tutorial, INT &Team);
};

USPersistentData *GetMgmPersistentData();

#endif
