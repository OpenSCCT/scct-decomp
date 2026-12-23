// versus_player_hud_messages.cpp -- the four message areas and the stacks they show
#include "versus_hud_page_actors.h"
#include "versus_player_hud_classes.h"

extern const TCHAR EmptyText[];    // 0x10c10928: the pooled empty string FString shows when it is empty

static inline const TCHAR *GetText(const FString &Text)
{
    return Text.ArrayNum ? static_cast<const TCHAR *>(Text.Data) : EmptyText;
}

// MgmPlayerHud::UpdateMessages
void MgmPlayerHud::UpdateMessages()
{
    if (!Hud) {
        SystemMessage->SetVisible(0, 0);
        StateMessage->SetVisible(0, 0);
        GameMessage->SetVisible(0, 0);
        return;
    }

    INT i;
    ULevel *Level = Controller->XLevel;
    if (Hud->MessageStack.Num() == 0) {
        SystemMessage->SetVisible(0, 1);
    } else {
        for (i = 0; i < Hud->MessageStack.Num();) {
            FStackedMessage &Message = Hud->MessageStack(i);
            if (Message.StayInStackTime + Message.StartedTime < Level->TimeSeconds)
                Hud->MessageStack.Remove(i);
            else
                i++;
        }
        if (Hud->MessageStack.Num() == 0) {
            SystemMessage->SetVisible(0, 1);
        } else {
            appSprintf(SystemLabel, L"");
            for (i = 0; i < Hud->MessageStack.Num(); i++)
                appSprintf(SystemLabel, L"%s\n%s", SystemLabel, GetText(Hud->MessageStack(i).Message));
            SystemMessageText->SetText(SystemLabel);
            if (!SystemMessage->Visible) {
                SystemMessage->SetVisible(1, 1);
                SystemMessage->SetTime(0, 1);
                SystemMessage->SetPlaying(1);
            }
        }
    }

    if (Hud->AuxiliaryMessageStack.Num() == 0) {
        StateMessage->SetVisible(0, 1);
    } else {
        for (i = 0; i < Hud->AuxiliaryMessageStack.Num();) {
            FStackedMessage &Message = Hud->AuxiliaryMessageStack(i);
            if (Message.StayInStackTime + Message.StartedTime < Level->TimeSeconds)
                Hud->AuxiliaryMessageStack.Remove(i);
            else
                i++;
        }
        if (Hud->AuxiliaryMessageStack.Num() == 0) {
            StateMessage->SetVisible(0, 1);
        } else {
            appSprintf(StateLabel, L"");
            for (i = 0; i < Hud->AuxiliaryMessageStack.Num(); i++)
                appSprintf(StateLabel, L"%s\n%s", StateLabel, GetText(Hud->AuxiliaryMessageStack(i).Message));
            StateMessageText->SetText(StateLabel);
            if (!StateMessage->Visible) {
                StateMessage->SetVisible(1, 1);
                StateMessage->SetTime(0, 1);
                StateMessage->SetPlaying(1);
            }
        }
    }

    if (Hud->GameMessageQueue.Num() && !TutorialMessage->Visible) {
        if (Hud->GameMessageEndTime == 0.0f) {
            Hud->GameMessageStartTime = Level->TimeSeconds;
            Hud->GameMessageEndTime = Level->TimeSeconds + Hud->GameMessageDisplayTime;
        } else if (Hud->GameMessageEndTime < Level->TimeSeconds) {
            Hud->GameMessageQueue.Remove(0);
            if (Hud->GameMessageQueue.Num() > 0) {
                Hud->GameMessageStartTime = Level->TimeSeconds;
                Hud->GameMessageEndTime = Level->TimeSeconds + Hud->GameMessageDisplayTime;
            } else {
                Hud->GameMessageEndTime = 0.0f;
            }
        }
        if (Hud->GameMessageQueue.Num()) {
            appSprintf(GameLabel, L"%s", GetText(Hud->GameMessageQueue(0).Message));
            GameMessageText->SetText(GameLabel);
            if (!GameMessage->Visible) {
                GameMessage->SetVisible(1, 1);
                GameMessage->SetTime(0, 1);
                GameMessage->SetPlaying(1);
            }
        } else {
            GameMessage->SetVisible(0, 1);
        }
    } else {
        GameMessage->SetVisible(0, 1);
    }

    if (Controller->GameReplicationInfo->GameMode != GM_DeathMatch) {
        if (Hud->InfoMessageStack.Num() == 0) {
            ZoneMessage->SetVisible(0, 1);
            return;
        }
        for (i = 0; i < Hud->InfoMessageStack.Num();) {
            FStackedMessage &Message = Hud->InfoMessageStack(i);
            if (Message.StayInStackTime + Message.StartedTime < Level->TimeSeconds)
                Hud->InfoMessageStack.Remove(i);
            else
                i++;
        }
        if (Hud->InfoMessageStack.Num() == 0) {
            ZoneMessage->SetVisible(0, 1);
        } else {
            appSprintf(ZoneLabel, L"");
            for (i = 0; i < Hud->InfoMessageStack.Num(); i++)
                appSprintf(ZoneLabel, L"%s\n%s", ZoneLabel, GetText(Hud->InfoMessageStack(i).Message));
            ZoneMessageText->SetText(ZoneLabel);
            if (!ZoneMessage->Visible) {
                ZoneMessage->SetVisible(1, 1);
                ZoneMessage->SetTime(0, 1);
                ZoneMessage->SetPlaying(1);
            }
        }
    }
}
