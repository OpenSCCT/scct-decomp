// versus_hud_speak_prompts.cpp -- the voice chat prompts of the binocular pages
#include "versus_hud_page_actors.h"
#include "versus_mgm_device_pages.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_bindings.h"

// MercBinocularHudPage::UpdateSpeak
void MercBinocularHudPage::UpdateSpeak()
{
    if (Controller->VoiceChatTarget) {
        SpeakText->SetText(LocalizeMgm(NAME_TextChat2, NAME_HUD));
        if (!Speak->Visible) {
            Speak->SetVisible(1, 1);
            HideMgmChild(Speak, "Element4");
            Speak->SetTime(0, 1);
            Speak->SetPlaying(1);
        }
    } else if (Speak->Visible) {
        Speak->SetVisible(0, 1);
    }
}

// SpyBinocularHudPage::UpdateSpeak
void SpyBinocularHudPage::UpdateSpeak()
{
    if (Controller->VoiceChatTarget) {
        SpeakText->SetText(LocalizeMgm(NAME_TextChat2, NAME_HUD));
        if (!Speak->Visible) {
            Speak->SetVisible(1, 1);
            HideMgmChild(Speak, "Element4");
            Speak->SetTime(0, 1);
            Speak->SetPlaying(1);
        }
    } else if (Speak->Visible) {
        Speak->SetVisible(0, 1);
    }
}
