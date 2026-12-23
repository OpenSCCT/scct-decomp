#ifndef VERSUS_MENUS_MGM_HUD_CONTEXT_H
#define VERSUS_MENUS_MGM_HUD_CONTEXT_H
#include "../build.h"
#include "../../unreal_types.h"
#include "mgm_menu_system.h"

class UViewport;
class APlayerController;
class AGameReplicationInfo;
UViewport *GetMgmViewport();
APlayerController *GetMgmPlayerController();
AGameReplicationInfo *GetMgmGameReplicationInfo();
#endif
