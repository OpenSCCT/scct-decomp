// noise_stage.cpp -- the stage that makes noise that dies away

#include <math.h>

#include "noise_stage.h"
#include "random_number.h"

#define LOUDEST 32767.0f

// NoiseStage::~NoiseStage
NoiseStage::~NoiseStage()
{
}

// NoiseStage::Open: the stage has no source
int NoiseStage::Open(MixSource *source)
{
    return MIX_NO_INPUT;
}

// NoiseStage::Reopen: the stage has no source
int NoiseStage::Reopen(MixSource *source, int input)
{
    return 0;
}

// NoiseStage::Close: the stage has no source
int NoiseStage::Close(int input)
{
    return 0;
}

// NoiseStage::SupportsFormat: one channel of 16 bits
int NoiseStage::SupportsFormat(MixFormat *other)
{
    if (other->type != MIX_FORMAT_PCM) {
        return 0;
    }
    if (other->bits != 16) {
        return 0;
    }
    if (other->channels != 1) {
        return 0;
    }
    return 1;
}

// NoiseStage::IsValidFormat: whether a format is that of the stage, apart from the channels
int NoiseStage::IsValidFormat(MixFormat *other)
{
    if (other->type != format.type) {
        return 0;
    }
    if (other->bits != format.bits) {
        return 0;
    }
    if (other->rate != format.rate) {
        return 0;
    }
    return 1;
}

// NoiseStage::GetTime: how long the sound has been playing
long NoiseStage::GetTime()
{
    if (is_playing) {
        return (long)((float)position / (float)(unsigned long)format.rate * 65536.0f);
    }
    return MIX_NO_TIME;
}

// NoiseStage::Start: begins noise on top of what is left of the last one
void NoiseStage::Start(float volume, float new_decay)
{
    if (is_playing) {
        float time = (float)position / (float)(unsigned long)format.rate;
        amplitude = (float)exp(time * decay) * amplitude + volume;
        amplitude = amplitude < 1.0f ? amplitude : 1.0f;
    } else {
        amplitude = volume;
    }
    is_playing = amplitude > 0.0f;
    decay = new_decay;
    position = 0;
}

// NoiseStage::Read: gives the next samples of the noise
int NoiseStage::Read(MixBlock *block, unsigned long *written, void *owner)
{
    switch (state) {
    case STATE_PLAYING:
        break;
    case STATE_PAUSED:
        *written = 0;
        return MIX_PAUSED;
    case STATE_ENDED:
        *written = 0;
        return MIX_ENDED;
    default:
        *written = 0;
        return MIX_ERROR;
    }
    if (!is_playing) {
        *written = block->samples;
        return MIX_SILENCE;
    }
    unsigned long i = 0;
    short *out = (short *)block->data;
    if (decay < 0.0f) {
        for (; i < block->samples; i++, position++, out++) {
            if (!is_playing) {
                break;
            }
            float time = (float)position / (float)(unsigned long)format.rate;
            float volume = (float)exp(time * decay) * amplitude * LOUDEST;
            if (volume < 1.0f) {
                is_playing = 0;
                break;
            }
            float random = RandomUnit();
            *out = (short)((1.0f - (random + random)) * volume);
        }
    } else {
        float volume = amplitude * LOUDEST;
        if (volume < 1.0f) {
            is_playing = 0;
        } else {
            for (; i < block->samples; i++, position++, out++) {
                float random = RandomUnit();
            *out = (short)((1.0f - (random + random)) * volume);
            }
        }
    }
    if (!is_playing) {
        position = 0;
        SND_fn_vMemsetSnd(out, 0, (block->samples - i) * format.channels * 2);
    }
    *written = block->samples;
    return MIX_DATA;
}

// NoiseStage::HasEnded: whether the noise has died away
int NoiseStage::HasEnded()
{
    return is_playing == 0;
}
