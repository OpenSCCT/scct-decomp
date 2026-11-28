#include "versus_merc_hud.h"
#include "versus_pawn_action_events.h"
#include "versus_hud_objective_types.h"
#include "versus_scene_level_types.h"
#include "versus_mgm_audio.h"

void MgmArea::SetFrame(INT Frame, BYTE Update)
{
    SetTime(MillisecondsPerFrame * Frame * 0.001f, Update);
}

bool MercHud::UpdateShutdown()
{
    if (Hud->bShutDown) {
        if (!ShutdownActive) {
            ShutdownStart = INT(Controller->XLevel->TimeSeconds);
            ShutdownActive = 1;
            for (INT i = 0; i < Page->NumChildren(); ++i) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Area;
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
            MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Area;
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

bool MercHud::UpdatePerturbation()
{
    if (Hud->bPerturbation) {
        if (!PerturbationActive) {
            PerturbationActive = 1;
            for (INT i = 0; i < Page->NumChildren(); ++i) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Area;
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
            MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Area;
            Area->SetFrame(0, 1);
            Area->SetPlaying(0);
        }
        if (Controller->XLevel->Engine->Audio)
            Controller->XLevel->Engine->Audio->StopSound(0, Hud->Snd_HudPerturbation);
    }
    return false;
}
