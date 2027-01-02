// player_info.h -- AEPlayerInfo
#ifndef CAMPAIGN_GAME_OBJECTS_PLAYER_INFO_H
#define CAMPAIGN_GAME_OBJECTS_PLAYER_INFO_H

#include "../../actor/actor.h"

// Echelon.EPlayerInfo: 0x2c4 bytes, 166 virtual functions
class AEPlayerInfo : public AActor {
public:
    FStringNoInit PlayerName;
    BYTE playerID;

    virtual ~AEPlayerInfo() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEPlayerInfo, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_PLAYER_INFO_H
