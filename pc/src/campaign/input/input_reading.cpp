// input_reading.cpp -- UInput: the keys that are held down when the game reads its input
#include "input.h"
#include "input_globals.h"
#include "coop_input.h"
#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../engine/streamer.h"
#include "../engine/viewport.h"
#include "../level/level.h"
#include "../netz/player_input_definition.h"
#include "../object/class.h"
#include "../object/property.h"

// UInput::ReadInput: processes the held keys, and scales the axes of the player by the time that has passed. The name
// is that of Versus.
void UInput::ReadInput(FLOAT DeltaSeconds, FOutputDevice &Ar)
{
    if (!GUnk_112327b4) {
        return;
    }

    FMemCache::FCacheItem *Item = 0;
    FInputProperties *Properties = GetInputProperties(Viewport->Actor->GetClass(), Item);
    FLOAT Scale;
    if (DeltaSeconds != -1.0f) {
        if (!GIsEditor && Engine && (Engine->IsOnlineGame() || Engine->bRecordReplay) && CoopInput
            && CoopInput->IsADuplicationMaster()) {
            APlayerController *First = Viewport->InputSelector->GetFirstController();
            if (First->XLevel->GetLevelInfo()->Streamer) {
                DWORD Status = First->XLevel->GetLevelInfo()->Streamer->Update(0);
                CoopInput->SetWaiting(Status && !(Status & 2));
            } else {
                CoopInput->SetWaiting(0);
            }
        }
        for (INT Key = 0; Key < INPUT_KEY_COUNT; Key++) {
            if (KeyState[Key] & KEYSTATE_Down) {
                if (Engine && (Engine->IsOnlineGame() || Engine->bRecordReplay) && CoopInput) {
                    if ((KeyState[Key] & KEYSTATE_HostOnly) && Engine->netRole != 1) {
                        continue;
                    }
                    CoopKeyEvent Event(Key, IST_Hold);
                    if (KeyState[Key] & KEYSTATE_Enabled) {
                        if (KeyState[Key] & KEYSTATE_Repeats) {
                            if (RepeatedKey && !(KeyState[Key] & KEYSTATE_SentUp)
                                && Engine->GetSeconds() >= NextRepeatTime) {
                                CoopInput->SendKey(&Event);
                                NextRepeatTime = Engine->GetSeconds() + RepeatDelay;
                            }
                        } else {
                            CoopInput->SendKey(&Event);
                        }
                    }
                } else {
                    Process(*GLog, Key, IST_Hold, 1, 1.0f);
                }
            }
        }
    }

    Scale = DeltaSeconds != -1.0f ? 1.0 : 0.0;
    for (INT i = 0; i < Properties->Count; i++) {
        if (Cast<UFloatProperty>(Properties->Properties[i])) {
            *(FLOAT *)((BYTE *)Viewport->Actor + Properties->Properties[i]->Offset) *= Scale;
        }
    }
    Item->Unlock();
}
