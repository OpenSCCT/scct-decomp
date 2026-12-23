// hud_merc_binocular_reticule.cpp -- the message beside the sights
#include "hud_page_actors.h"
#include "mgm_device_pages.h"
#include "../magma/files.h"
#include "../magma/children.h"
#include "../magma/contents.h"

// FString::operator!=
inline UBOOL FString::operator!=(const FString &Other) const
{
    return appStricmp(**this, *Other) != 0;
}

// SetMessage
static inline void SetMessage(FStackedMessage &Message, const FString &Text)
{
    Message.Message = Text;
}

// MercBinocularHudPage::UpdateReticuleMessage
void MercBinocularHudPage::UpdateReticuleMessage()
{
    if (Hud->ReticuleMessage.Message != "") {
        if (!ReticuleMessageChild->Visible)
            ReticuleMessageChild->Visible = 1;
        ULevel *Level = Controller->XLevel;
        if (Hud->ReticuleMessage.StayInStackTime + Hud->ReticuleMessage.StartedTime < Level->TimeSeconds) {
            if (Hud->ReticuleMessage.Message == " ")
                SetMessage(Hud->ReticuleMessage, "");
            else
                SetMessage(Hud->ReticuleMessage, " ");
            Hud->ReticuleMessage.StayInStackTime = 0;
            Hud->ReticuleMessage.StartedTime = Level->TimeSeconds;
            Hud->ReticuleMessage.prio = 1;
        }
        MgmPoint Position;
        Position.X = static_cast<short>(Hud->SpotReticule.X - 320.0f);
        Position.Y = static_cast<short>(Hud->SpotReticule.Y - 240.0f);
        ReticuleMessageKeyframe->SetPosition(Position);
        ReticuleMessage = Hud->ReticuleMessage.Message;
        ReticuleMessageText->SetText(*ReticuleMessage);
    } else if (!ReticuleMessageChild->Visible) {
        ReticuleMessageChild->Visible = 0;
    }
}
