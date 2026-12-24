// noise.h -- how far a noise can be heard
#ifndef CAMPAIGN_SOUND_NOISE_H
#define CAMPAIGN_SOUND_NOISE_H

#include "../core/containers.h"

// The distance at which a noise of a loudness is still heard. 0x2e9d70; the name is invented.
FLOAT GetNoiseRadius(FLOAT Loudness);

#endif // CAMPAIGN_SOUND_NOISE_H
