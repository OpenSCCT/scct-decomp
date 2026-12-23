#ifndef VERSUS_MGM_HUD_CONTEXT_H
#define VERSUS_MGM_HUD_CONTEXT_H
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_mgm_menu_system.h"

class UViewport;
class APlayerController;
class AGameReplicationInfo;
UViewport *GetMgmViewport();
APlayerController *GetMgmPlayerController();
AGameReplicationInfo *GetMgmGameReplicationInfo();
#endif
