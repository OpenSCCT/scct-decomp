// versus_mgm_game_info.cpp -- the server's game actor for the MGM pages
#include "versus_hud_actor_types.h"

UViewport *GetMgmViewport();

// GetMgmGameInfo; the name is invented after its neighbours GetMgmPlayerController and
// GetMgmGameReplicationInfo.
AGameInfo *GetMgmGameInfo()
{
    ALevelInfo *Level = GetMgmViewport()->Actor->Level;
    return Level->Game;
}
