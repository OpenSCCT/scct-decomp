// player_hud_constructor.cpp -- the display both teams share
#include "hud_page_actors.h"
#include "player_hud_classes.h"

// MgmPlayerHud::MgmPlayerHud
MgmPlayerHud::MgmPlayerHud(const FString &PackageName, const FString &PageName)
    : MgmHudPage(PackageName, PageName)
{
    Controller = static_cast<ASPlayerController *>(GetMgmPlayerController());
    if (Controller)
        Hud = static_cast<ASHud *>(Controller->myHUD);
}
