// versus_player_hud_constructor.cpp -- the display both teams share
#include "versus_hud_page_actors.h"
#include "versus_player_hud_classes.h"

// MgmPlayerHud::MgmPlayerHud
MgmPlayerHud::MgmPlayerHud(const FString &PackageName, const FString &PageName)
    : MgmHudPage(PackageName, PageName)
{
    Controller = static_cast<ASPlayerController *>(GetMgmPlayerController());
    if (Controller)
        Hud = static_cast<ASHud *>(Controller->myHUD);
}
