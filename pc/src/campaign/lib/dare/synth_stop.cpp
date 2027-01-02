// synth_stop.cpp -- ends the synthesized sounds of a resource
#include "synth_player.h"
#include "sound_manager.h"

#include <stdio.h>

// The words "impact", "rolling" and "scraping" are from messages of the program. All names are invented.

// SynthPlayer::StopSounds: ends the sounds of a resource that is about to go
void SynthPlayer::StopSounds(tdstBlockResourceMem *resource)
{
    SynthVoiceList::Node *position = voices.GetFirst();

    while (position) {
        SynthVoice *voice = voices.GetNext(position);

        if (voice->resource == resource) {
            char message[0x400] = "";

            sprintf(message,
                    "WARNING: Resource 0x%x needed to be stopped because an unload needs to be done. "
                    "The gamedata should be modified so that never happens again.",
                    voice->resource->Id);
            SND_fn_vDisplayError(E_uwSndGenericWarning, message);
            switch (voice->kind) {
            case SYNTH_START_IMPACT:
            case SYNTH_START_ROLLING:
            case SYNTH_START_SCRAPING:
                Stop(voice);
                break;
            }
            voice->has_ended = 1;
        }
    }
}
