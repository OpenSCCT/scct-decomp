// merc_hud.cpp -- the mercenary's HUD page
#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../game/pawn/pawn_action_events.h"
#include "../game/hud/hud_objective_types.h"
#include "../render/scene_level_types.h"
#include "mgm_audio.h"

// ASHud::eventStopHudPerturbation
inline void ASHud::eventStopHudPerturbation()
{
    ProcessEvent(FindFunctionChecked(NAME_StopHudPerturbation, 0), 0, 0);
}

// MgmArea::SetFrame
void MgmArea::SetFrame(INT Frame, bool bUpdate)
{
    SetTime(MillisecondsPerFrame * Frame * 0.001f, bUpdate);
}

// MercHud::SetAlertVisible
void MercHud::SetAlertVisible(BYTE Visible)
{
    if (Visible) {
        if (!MessageAlert->Visible) {
            MessageAlert->SetVisible(1, 1);
            MessageAlert->SetTime(0.0f, 1);
            MessageAlert->SetPlaying(1);
        }
    } else if (MessageAlert->Visible) {
        MessageAlert->SetVisible(0, 1);
    }
}

// MercHud::UpdateStickShock
void MercHud::UpdateStickShock()
{
    if (static_cast<ASBasePawn *>(Pawn)->bStickyShocking) {
        if (static_cast<ASBasePawn *>(Pawn)->bStickyShockedInTheHead) {
            if (!StickShock->Visible) {
                StickShock->SetVisible(1, 1);
                StickShock->SetFrame(60, 1);
                StickShock->SetPlaying(1);
            }
        } else if (!StickShock2->Visible) {
            StickShock2->SetVisible(1, 1);
            StickShock2->SetFrame(60, 1);
            StickShock2->SetPlaying(1);
        }
    } else {
        if (StickShock->Visible)
            StickShock->SetVisible(0, 1);
        if (StickShock2->Visible)
            StickShock2->SetVisible(0, 1);
    }
}

// MercHud::UpdateExtinguisher
bool MercHud::UpdateExtinguisher()
{
    if (Hud->bProjection) {
        if (!Extinguisher->Visible) {
            Extinguisher->SetVisible(1, 1);
            Extinguisher->SetFrame(0, 1);
            Extinguisher->SetPlaying(1);
        }
        return true;
    }
    if (Hud->bNeigeDisp) {
        if (Hud->TimeStopProj + Hud->TimeSnowToStay < Controller->XLevel->TimeSeconds) {
            if (!Extinguisher->Playing && Extinguisher->GetFrame() <= 12) {
                Extinguisher->SetFrame(13, 1);
                Extinguisher->SetPlaying(1);
            }
        } else {
            if (LastProjectionStop != Hud->TimeStopProj) {
                if (GasMask->Visible && GasMaskActive)
                    GasMaskActive = false;
                LastProjectionStop = Hud->TimeStopProj;
            }
            Extinguisher->SetFrame(12, 1);
        }
        return true;
    }
    Extinguisher->SetVisible(0, 1);
    Extinguisher->SetPlaying(0);
    return false;
}

// MercHud::UpdateMovement
void MercHud::UpdateMovement()
{
    if (Pawn->bIsCrouched) {
        if (!MoveMerc->Playing && MoveMerc->GetFrame() <= 10) {
            MoveMerc->SetFrame(10, 1);
            MoveMerc->SetPlaying(1);
        }
    } else if (!MoveMerc->Playing && (MoveMerc->GetFrame() >= 14 || !MoveMerc->GetFrame())) {
        MoveMerc->SetFrame(0, 1);
        MoveMerc->SetPlaying(1);
    }
}

// MercHud::UpdateShutdown
bool MercHud::UpdateShutdown()
{
    if (Hud->bShutDown) {
        if (!ShutdownActive) {
            ShutdownStart = INT(Controller->XLevel->TimeSeconds);
            ShutdownActive = 1;
            for (INT i = 0; i < Page->NumChildren(); ++i) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
                Area->SetFrame(10, 1);
                Area->SetPlaying(1);
            }
        }
        if (ShutdownStart + 12 < Controller->XLevel->TimeSeconds)
            Hud->bShutDown = 0;
        return true;
    }
    if (ShutdownActive) {
        for (INT i = 0; i < Page->NumChildren(); ++i) {
            MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
            if (!Area->Playing && Area->GetFrame() < 40 && Area->GetFrame() > 10) {
                Area->SetFrame(40, 1);
                Area->SetPlaying(1);
                ShutdownEnd = INT(Controller->XLevel->TimeSeconds);
            }
        }
        if (ShutdownEnd + 2 < Controller->XLevel->TimeSeconds)
            ShutdownActive = 0;
    }
    return false;
}

// MercHud::UpdatePerturbation
bool MercHud::UpdatePerturbation()
{
    if (Hud->bPerturbation) {
        if (!PerturbationActive) {
            PerturbationActive = 1;
            for (INT i = 0; i < Page->NumChildren(); ++i) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
                Area->SetFrame(60, 1);
                Area->SetPlaying(1);
            }
            PlaySound(Hud->Snd_HudPerturbation);
        }
        if (Hud->HudPerturbationLength + Hud->TimetobeginPerturb < Controller->Level->TimeSeconds)
            Hud->eventStopHudPerturbation();
        return true;
    }
    if (PerturbationActive) {
        PerturbationActive = 0;
        for (INT i = 0; i < Page->NumChildren(); ++i) {
            MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
            Area->SetFrame(0, 1);
            Area->SetPlaying(0);
        }
        if (Controller->XLevel->Engine->Audio)
            Controller->XLevel->Engine->Audio->StopSound(0, Hud->Snd_HudPerturbation);
    }
    return false;
}
