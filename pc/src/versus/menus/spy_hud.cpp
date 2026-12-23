#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "mgm_device_pages.h"
#include "../magma/magma_allocator.h"
#include "../game/pawn/pawn_action_events.h"
#include "../game/hud/hud_objective_types.h"
#include "../engine/interaction_types.h"
#include "../magma/interface/interface_interaction.h"

extern UInteraction *GGUIController;

UBOOL ASPlayerController::eventIsSpectating()
{
    struct { UBOOL ReturnValue; } Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_IsSpectating, 0), &Parms, 0);
    return Parms.ReturnValue;
}

BYTE MgmScreen::IsPageVisible() const { return Page->Visible; }

bool SpyHud::OnTick(MgmPage *Shown, FLOAT DeltaSeconds)
{
    if (Controller) {
        Pawn = static_cast<ASBasePawn *>(Controller->Pawn);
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
        if (MgmPlayerHud::OnTick(Shown, DeltaSeconds))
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
        MgmPlayerHud::OnTick(Shown, DeltaSeconds);
    }
    return false;
}
