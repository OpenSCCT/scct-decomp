// streamer.h -- UStreamer, what loads the parts of a level while it is played
#ifndef CAMPAIGN_ENGINE_STREAMER_H
#define CAMPAIGN_ENGINE_STREAMER_H

#include "../object/object.h"

class ULevel;
class UViewport;

class UStreamer : public UObject {
public:
    // Goes on with the loading. Bit 0 of the result: something is still to be loaded. Bit 1: it takes less time than
    // the game waits for. The name and the meaning of the bits are guesses.
    DWORD Update(UViewport *Viewport);      // 0x12ea90
    // Clears a bit in two members and ignores the level. The names of these two are invented.
    void Forget(ULevel *Level);             // 0x12fa10
    void Restart();                         // 0x12ee90
};

#endif // CAMPAIGN_ENGINE_STREAMER_H
