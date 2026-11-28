#include "versus_spy_hud.h"
#include "versus_mgm_device_pages.h"
#include "versus_mgm_allocator.h"
#include "versus_pawn_action_events.h"
#include "versus_hud_objective_types.h"
#include "versus_interaction_types.h"
#include "versus_magma_interaction.h"

extern UInteraction *GGUIController;
void OpenMgmScreen(MgmScreen *Screen, INT TopLevel, INT DeleteOnClose);
bool CloseMgmScreen();

UBOOL ASPlayerController::eventIsSpectating()
{
    struct { UBOOL ReturnValue; } Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_IsSpectating, 0), &Parms, 0);
    return Parms.ReturnValue;
}

BYTE MgmScreen::IsPageVisible() const { return Page->Visible; }

bool SpyHud::UpdateScreen(INT Message, INT Argument)
{
    if (Controller) {
        Pawn = Controller->Pawn;
        Hud = static_cast<ASHud *>(Controller->myHUD);
    }
    if (Controller->eventIsSpectating()) {
        if (IsPageVisible() || !SpectatorPage) {
            CloseInteractionPage();
            if (BinocularPage) {
                CloseMgmScreen();
                BinocularPage = 0;
            }
            if (StickyCameraPage) {
                CloseMgmScreen();
                StickyCameraPage = 0;
            }
            SpectatorPage = new SpectatorHudPage;
            OpenMgmScreen(SpectatorPage, 0, 1);
            Page->SetVisible(0, 0);
        }
        return true;
    }
    if (SpectatorPage && !static_cast<UMagmaInteraction *>(GGUIController)->IsInMenus()) {
        CloseMgmScreen();
        SpectatorPage = 0;
    }
    if (Controller && Pawn) {
        if (Controller->IsInState(NAME_s_Binoculars_Att)) {
            if (IsPageVisible()) {
                CloseInteractionPage();
                if (!BinocularPage) {
                    BinocularPage = new SpyBinocularHudPage;
                    OpenMgmScreen(BinocularPage, 0, 1);
                }
                if (StickyCameraPage) {
                    CloseMgmScreen();
                    StickyCameraPage = 0;
                }
                static_cast<SpyBinocularHudPage *>(BinocularPage)->RefreshKeyBindings();
                Page->SetVisible(0, 0);
            }
            return true;
        } else if (BinocularPage) {
            CloseMgmScreen();
            BinocularPage = 0;
        } else if (Hud->eventIsInSticky()) {
            if (IsPageVisible()) {
                CloseInteractionPage();
                if (!StickyCameraPage) {
                    StickyCameraPage = new StickyCameraHudPage;
                    OpenMgmScreen(StickyCameraPage, 0, 1);
                }
                StickyCameraPage->RefreshKeyBindings();
                Page->SetVisible(0, 0);
            }
            return true;
        } else if (StickyCameraPage) {
            CloseMgmScreen();
            StickyCameraPage = 0;
        }

        if (!IsPageVisible())
            Page->SetVisible(1, 0);
        if (MgmPlayerHud::UpdateScreen(Message, Argument))
            return true;
        UpdateEnergyGauge();
        UpdateObjectiveTimers();
        UpdateCoopMove();
        UpdateSpeed();
        UpdateHeartbeatSensor();
        if (Controller->IsInState(NAME_s_StickyCam_MenuInteraction)) {
            CloseInteractionPage();
            if (!StickyCam->Visible) {
                StickyCam->SetVisible(1, 1);
                StickyCamButton->Visible = 0;
                StickyCam->SetFrame(0, 1);
                StickyCam->SetPlaying(1);
            }
            UpdateStickyCameraMenu();
        } else {
            if (StickyCam->Visible)
                StickyCam->SetVisible(0, 1);
            if (Controller->IManager && Controller->IManager->HasUsableInteractions() &&
                !static_cast<ASBasePawn *>(Pawn)->bSleeping && Controller->eventCanInteract()) {
                if (!InteractionPage) {
                    InteractionPage = new SpyInteractionHudPage;
                    OpenMgmScreen(InteractionPage, 0, 1);
                }
            } else {
                CloseInteractionPage();
            }
        }
        if (Hud && Hud->bHideHUD)
            Page->SetVisible(0, 0);
    } else {
        MgmPlayerHud::UpdateScreen(Message, Argument);
    }
    return false;
}
