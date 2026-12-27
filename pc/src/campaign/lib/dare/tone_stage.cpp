// tone_stage.cpp -- the stage that makes a tone that dies away

#include <math.h>

#include "tone_stage.h"

#define TWO_PI 6.2831855f
#define FULL_VOLUME 32768.0f

// ToneStage::~ToneStage
ToneStage::~ToneStage()
{
}

// ToneStage::Open: the stage has no source
int ToneStage::Open(MixSource *source)
{
    return MIX_NO_INPUT;
}

// ToneStage::Reopen: the stage has no source
int ToneStage::Reopen(MixSource *source, int input)
{
    return 0;
}

// ToneStage::Close: the stage has no source
int ToneStage::Close(int input)
{
    return 0;
}

// ToneStage::SupportsFormat: one channel of 16 bits
int ToneStage::SupportsFormat(MixFormat *other)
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

// ToneStage::IsValidFormat: whether a format is that of the stage, apart from the channels
int ToneStage::IsValidFormat(MixFormat *other)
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

// ToneStage::GetTime: how long the sound has been playing
long ToneStage::GetTime()
{
    if (is_playing) {
        return (long)((float)position / (float)(unsigned long)format.rate * 65536.0f);
    }
    return MIX_NO_TIME;
}

// ToneStage::Start: begins a tone whose loudest moment has the given volume
void ToneStage::Start(float volume, float frequency)
{
    is_playing = volume > 0.001f && frequency > 0.0f;
    if (is_playing) {
        position = 0;
        float speed = frequency * TWO_PI;
        angular_speed = speed;
        float fall = -speed;
        decay = fall;
        float peak_time = (float)atan(1.0) / speed;
        double wave = sin(speed * peak_time);
        wave *= exp(fall * peak_time);
        amplitude = (float)(volume / wave * FULL_VOLUME);
    }
}

// ToneStage::Read: gives the next samples of the tone
int ToneStage::Read(MixBlock *block, unsigned long *written, void *owner)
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
    short *out = (short *)block->data;
    unsigned long i;
    for (i = 0; i < block->samples; i++, position++, out++) {
        if (!is_playing) {
            break;
        }
        float time = (float)position / (float)(unsigned long)format.rate;
        float volume = (float)exp(decay * time) * amplitude;
        if (volume < 32.0f) {
            is_playing = 0;
            break;
        }
        *out = (short)((float)sin(angular_speed * time) * volume);
    }
    if (!is_playing) {
        position = 0;
        SND_fn_vMemsetSnd(out, 0, (block->samples - i) * format.channels * 2);
    }
    *written = block->samples;
    return MIX_DATA;
}

// ToneStage::HasEnded: whether the tone has died away
int ToneStage::HasEnded()
{
    return is_playing == 0;
}

// CreateToneStage: makes a stage that gives samples in a format
int CreateToneStage(ToneStage **stage, MixFormat *format)
{
    ToneStage *new_stage = new ToneStage;
    if (!new_stage) {
        return -1;
    }
    if (!new_stage->SetFormat(format)) {
        delete new_stage;
        return -1;
    }
    *stage = new_stage;
    return 0;
}
