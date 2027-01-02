// player_streaming.cpp -- whether the level around an AEPlayerController is still being loaded

#include "../../actor/level_infos.h"
#include "../../engine/engine.h"
#include "../../engine/streamer.h"
#include "../../engine/viewport.h"
#include "../../input/input.h"
#include "../../level/level.h"
#include "echelon_player_controller.h"

// VIEW: part of ActorInputSelector, to be joined with viewport.h
class PlayerInputSelector : public ActorInputSelector {
public:
    UInput *GetInputOf(APlayerController *Controller);      // 0x145c50, name invented
};

// VIEW: part of UStreamer, to be joined with streamer.h
class UZoneStreamer : public UStreamer {
public:
    UBOOL IsZoneLoading(INT ZoneNumber, INT Option2);       // 0x12eb40, name invented
};

// VIEW: part of AEPlayerController, to be joined with echelon_player_controller.h
class AStreamingPlayer : public AEPlayerController {
public:
    UBOOL IsStreaming();        // 0x2cc530
};

// AEPlayerController::IsStreaming (0x2cc530) -- whether the player has to wait for a part of the level. In a session
// over the network the state of the other player's input tells. The name is that of the script native.
UBOOL AStreamingPlayer::IsStreaming()
{
    if (XLevel->Engine->IsOnlineGame())
        return ((PlayerInputSelector *)((UViewport *)Player)->InputSelector)->GetInputOf(this)->GetCoopState();

    if (XLevel->GetLevelInfo()->Streamer) {
        if (XLevel->Engine->bMultiplayer && !XLevel->Engine->bOnline)
            return ((UZoneStreamer *)XLevel->GetLevelInfo()->Streamer)->IsZoneLoading(Region.ZoneNumber, 0);

        DWORD Result = XLevel->GetLevelInfo()->Streamer->Update(0);
        if (Result && !(Result & 2))
            return 1;
    }
    return 0;
}
