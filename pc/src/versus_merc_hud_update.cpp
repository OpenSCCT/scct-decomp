// versus_merc_hud_update.cpp -- the mercenary HUD's frame update and the pages it opens over itself
#include "versus_player_hud_classes.h"
#include "versus_mgm_device_pages.h"
#include "versus_mgm_allocator.h"
#include "versus_hud_actor_types.h"

void OpenMgmScreen(MgmScreen *Screen, INT TopLevel, INT DeleteOnClose);
bool CloseMgmScreen();

class ASInteractionManager : public AActor {
public:
    bool HasUsableInteractions();
};

// The page over a security camera's picture, "P_CamNetwork". The class name is invented.
class CameraNetworkHudPage : public MgmHudPage {
public:
    CameraNetworkHudPage();
    virtual void RefreshKeyBindings();

    APlayerController *Controller;
    class USPlayerProfile *PlayerProfile;
    AHUD *Hud;
    APawn *Pawn;
    BYTE unk_c4[0x2c4 - 0xc4];
};

// MercInteractionHudPage of versus_mgm_hud_pages.h, with the two words that declaration leaves out.
class MercInteractionPage : public MgmInteractionPage {
public:
    MercInteractionPage();

    BYTE unk_b4[0xbc - 0xb4];
};

// ASPlayerController::eventIsSpectating
inline UBOOL ASPlayerController::eventIsSpectating()
{
    struct { UBOOL ReturnValue; } Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_IsSpectating, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// MgmScreen::IsPageVisible
inline BYTE MgmScreen::IsPageVisible() const { return Page->Visible; }

// MercHud::UpdateScreen
bool MercHud::UpdateScreen(INT Message, INT Argument)
{
    if (Controller) {
        Pawn = Controller->Pawn;
        Hud = static_cast<ASHud *>(Controller->myHUD);
    }
    if (Controller->eventIsSpectating()) {
        if (IsPageVisible() || !SpectatorPage) {
            Droplets->SetVisible(0, 1);
            Extinguisher->SetVisible(0, 1);
            CloseInteractionPage();
            if (BinocularPage) {
                CloseMgmScreen();
                BinocularPage = 0;
            }
            if (CameraNetworkPage) {
                CloseMgmScreen();
                CameraNetworkPage = 0;
            }
            SpectatorPage = new SpectatorHudPage;
            OpenMgmScreen(SpectatorPage, 0, 1);
            Page->SetVisible(0, 0);
        }
        return true;
    }
    if (SpectatorPage) {
        CloseMgmScreen();
        SpectatorPage = 0;
    }
    UpdateShutdown();
    MgmPlayerHud::UpdateScreen(Message, Argument);
    if (Controller && Pawn) {
        if (!ShutdownActive && !UpdateExtinguisher())
            UpdatePerturbation();
        UpdateGasMask();
        UpdateBackpack();
        UpdateDroplets();
        UpdateStickShock();
        UpdateMovement();
        UpdateFlash();
        if (Controller->IsInState(NAME_s_Binoculars_Def) && !Controller->IsInState(NAME_s_Binoculars_Def_Reloading)) {
            if (IsPageVisible()) {
                CloseInteractionPage();
                if (!BinocularPage) {
                    BinocularPage = new MercBinocularHudPage;
                    OpenMgmScreen(BinocularPage, 0, 1);
                }
                static_cast<MercBinocularHudPage *>(BinocularPage)->RefreshKeyBindings();
                Page->SetVisible(0, 0);
            }
            return true;
        } else if (BinocularPage) {
            CloseMgmScreen();
            BinocularPage = 0;
        } else if (Hud->eventIsInCamNetwork()) {
            if (IsPageVisible()) {
                CloseInteractionPage();
                if (!CameraNetworkPage) {
                    CameraNetworkPage = new CameraNetworkHudPage;
                    OpenMgmScreen(CameraNetworkPage, 0, 1);
                }
                CameraNetworkPage->Page->SetVisible(1, 0);
                CameraNetworkPage->RefreshKeyBindings();
                Page->SetVisible(0, 0);
            }
            return true;
        } else if (CameraNetworkPage) {
            CloseMgmScreen();
            CameraNetworkPage = 0;
        } else if (!IsPageVisible()) {
            Page->SetVisible(1, 0);
        }

        if (Hud && Hud->bHideHUD)
            Page->SetVisible(0, 0);
        BYTE TimersShown = UpdateObjectiveTimers();
        if (!ShutdownActive)
            UpdateReticule();
        UpdateAmmoStock();
        SetAlertVisible(TimersShown);
        if (Controller->IsInState(NAME_s_PutMineOnWall_InteractionMenu)) {
            CloseInteractionPage();
            if (!InteractionMine->Visible) {
                InteractionMine->SetVisible(1, 1);
                MineButton->Visible = 0;
                InteractionMine->SetFrame(0, 1);
                InteractionMine->SetPlaying(1);
            }
            UpdateMineChoices();
        } else {
            if (InteractionMine->Visible)
                InteractionMine->SetVisible(0, 1);
            if (Controller->IManager && Controller->IManager->HasUsableInteractions() &&
                !PerturbationActive && !static_cast<ASBasePawn *>(Pawn)->bSleeping &&
                Controller->eventCanInteract()) {
                if (!InteractionPage) {
                    InteractionPage = new MercInteractionPage;
                    OpenMgmScreen(InteractionPage, 0, 1);
                }
            } else {
                CloseInteractionPage();
            }
        }
    }
    return false;
}
