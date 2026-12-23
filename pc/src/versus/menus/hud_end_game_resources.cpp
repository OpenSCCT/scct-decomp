// hud_end_game_resources.cpp -- the end-of-match page: the controls it looks up

#include "../build.h"
#include "../game/sbase_classes.h"
#include "../canvas/canvas_viewport.h"
#include "mgm_hud_pages.h"
#include "mgm_hud_context.h"
#include "mgm_bindings.h"

// EndGameHudPage::InitResources
void EndGameHudPage::InitResources()
{
    BindMgmArea(YouWin, Package, "A_YouWin");
    BindMgmArea(YouLose, Package, "A_YouLose");
    BindMgmArea(Finish, Package, "A_Finish");
    BindMgmArea(FinishSpectator, Package, "A_FinishSpect");
    YouWin->SetVisible(0, 1);
    YouLose->SetVisible(0, 1);
    Finish->SetVisible(0, 1);
    FinishSpectator->SetVisible(0, 1);
    MgmHudPage::InitResources();
    if (GetMgmViewport() && GetMgmViewport()->Actor)
        static_cast<ASPlayerController *>(GetMgmPlayerController())->bEndGame = 1;
}
