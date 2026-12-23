// versus_merc_hud_status.cpp -- the mercenary HUD's ammunition, gas mask, rain and flash displays
#include "versus_core_math.h"
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_player_hud_classes.h"
#include "versus_hud_actor_types.h"

INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// Slot 36 of the mercenary HUD; the name is invented.
void MercHud::UpdateAmmoStock()
{
    if (Pawn && static_cast<ASBasePawn *>(Pawn)->MyWeapon) {
        ASWeaponDefense *Weapon =
            static_cast<ASWeaponDefense *>(static_cast<ASBasePawn *>(Pawn)->MyWeapon);
        appSprintf(AmmoStockLabel, L"%u/%u", Weapon->ClipAmmo, Weapon->Ammo);
        AmmoStockText->SetText(AmmoStockLabel);
        if (!AmmoStock->Visible)
            AmmoStock->SetVisible(1, 1);
    } else if (AmmoStock->Visible) {
        AmmoStock->SetVisible(0, 1);
    }
}

// Slot 38; the name is invented. The gauge loses two frames for each second of the mask's thirty.
void MercHud::UpdateGasMask()
{
    ASBasePawn *Merc = static_cast<ASBasePawn *>(Pawn);
    if (Merc && Merc->SelectedGadget && Merc->SelectedGadget->IsA(&ASGadGasMask_PrivateStaticClass) &&
        !Merc->UsedObject) {
        INT SecondsLeft = INT(static_cast<ASGadGasMask *>(Merc->SelectedGadget)->MaskDuration);
        if (!GasMask->Visible) {
            GasMaskActive = Extinguisher->Visible != 0;
            GasMask->SetVisible(1, 1);
            GasMask->SetFrame(0, 1);
            GasMask->SetPlaying(1);
            GasGauge->SetVisible(1, 1);
            MaskNearlyEmpty = 0;
        }
        if (static_cast<ASBasePawn *>(Pawn)->bGasMask) {
            if (SecondsLeft < 15 && !MaskNearlyEmpty) {
                MaskNearlyEmpty = 1;
                if (!RespirationMask2->Visible) {
                    RespirationMask->SetVisible(0, 1);
                    RespirationMask2->SetVisible(1, 1);
                    RespirationMask2->SetFrame(0, 1);
                    RespirationMask2->SetPlaying(1);
                }
            } else if (!RespirationMask->Visible) {
                RespirationMask2->SetVisible(0, 1);
                RespirationMask->SetVisible(1, 1);
                RespirationMask->SetFrame(0, 1);
                RespirationMask->SetPlaying(1);
            }
        } else {
            if (RespirationMask->Visible)
                RespirationMask->SetVisible(0, 1);
            if (RespirationMask2->Visible)
                RespirationMask2->SetVisible(0, 1);
        }
        GasGauge->SetFrame((30 - SecondsLeft) * 2, 1);
    } else if (GasMask->Visible) {
        GasMask->SetVisible(0, 1);
        GasGauge->SetVisible(0, 1);
        if (Extinguisher->Visible && !GasMaskActive) {
            Hud->bProjection = 0;
            Hud->bNeigeDisp = 0;
            Extinguisher->SetVisible(0, 1);
            Extinguisher->SetPlaying(0);
        }
    }
}

// Slot 40; the name is invented. Frames 0 to 50 run while it rains, the rest dry the visor.
void MercHud::UpdateDroplets()
{
    if (static_cast<ASBasePawn *>(Pawn)->CurrentRainVolume) {
        if (!Droplets->Visible || Droplets->GetFrame() > 50) {
            Droplets->SetVisible(1, 1);
            Droplets->SetTime(0, 1);
            Droplets->SetPlaying(1);
        }
    } else if (Droplets->Playing && Droplets->GetFrame() < 50) {
        if (Droplets->Visible && Droplets->GetFrame() >= 45) {
            Droplets->SetFrame(50, 1);
            Droplets->SetPlaying(1);
        }
    } else if (!Droplets->Playing && Droplets->Visible) {
        Droplets->SetVisible(0, 1);
    }
}

// Slot 44; the name is invented.
void MercHud::UpdateFlash()
{
    if (Controller->bCaptureRemanence) {
        if (!Flash->Visible)
            Flash->SetVisible(1, 1);
        Flash->SetTime(0, 1);
        Flash->SetPlaying(1);
    } else if (Flash->Visible && !Flash->Playing) {
        Flash->SetVisible(0, 1);
    }
}
