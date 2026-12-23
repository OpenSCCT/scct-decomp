// versus_hud_objective_alerts.cpp -- the alert shown while an objective is being taken
#include "versus_hud_page_actors.h"
#include "versus_mgm_device_pages.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include "versus_mgm_contents.h"

inline UBOOL UObject::IsA(const UClass *Base) const
{
    for (const UField *Field = Class; Field; Field = Field->SuperField)
        if (Field == Base)
            return 1;
    return 0;
}

// CameraNetworkHudPage::UpdateAlert
void CameraNetworkHudPage::UpdateAlert()
{
    ASObjective *Hacked[2];
    INT Count = 0;
    for (INT i = 0; i < Hud->ActorToDraw.Num(); i++) {
        AActor *Actor = Hud->ActorToDraw(i);
        if (Actor->IsA(&ASObjective::PrivateStaticClass)) {
            ASObjective *Objective = static_cast<ASObjective *>(Actor);
            if (Objective->MinTriggerTime != 0.0f && Count < 2)
                Hacked[Count++] = Objective;
        }
    }
    if (Count <= 0) {
        if (MessageAlert->Visible)
            MessageAlert->SetVisible(0, 1);
    } else {
        if (!MessageAlert->Visible) {
            MessageAlert->SetVisible(1, 1);
            MessageAlert->SetTime(0, 1);
            MessageAlert->SetPlaying(1);
        }
    }
}

// MercBinocularHudPage::UpdateAlert
void MercBinocularHudPage::UpdateAlert()
{
    ASObjective *Hacked[2];
    INT Count = 0;
    for (INT i = 0; i < Hud->ActorToDraw.Num(); i++) {
        AActor *Actor = Hud->ActorToDraw(i);
        if (Actor->IsA(&ASObjective::PrivateStaticClass)) {
            ASObjective *Objective = static_cast<ASObjective *>(Actor);
            if (Objective->MinTriggerTime != 0.0f && Count < 2)
                Hacked[Count++] = Objective;
        }
    }
    if (Count <= 0) {
        if (MessageAlert->Visible)
            MessageAlert->SetVisible(0, 1);
    } else {
        if (!MessageAlert->Visible) {
            MessageAlert->SetVisible(1, 1);
            MessageAlert->SetTime(0, 1);
            MessageAlert->SetPlaying(1);
        }
    }
}
