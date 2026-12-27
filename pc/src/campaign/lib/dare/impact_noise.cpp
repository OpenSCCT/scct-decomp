// impact_noise.cpp -- the stage that makes the noise of an impact

#include "impact_noise.h"

// ImpactNoise::Open: the stage has no source
int ImpactNoise::Open(MixSource *source)
{
    return MIX_NO_INPUT;
}

// ImpactNoise::Reopen: the stage has no source
int ImpactNoise::Reopen(MixSource *source, int input)
{
    return 0;
}

// ImpactNoise::Close: the stage has no source
int ImpactNoise::Close(int input)
{
    return 0;
}

// ImpactNoise::SupportsFormat: one channel of 16 bits
int ImpactNoise::SupportsFormat(MixFormat *other)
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

// ImpactNoise::IsValidFormat: whether a format is that of the stage, apart from the channels
int ImpactNoise::IsValidFormat(MixFormat *other)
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

// ImpactNoise::GetTime: the time of the mixer
long ImpactNoise::GetTime()
{
    if (mixer) {
        return mixer->GetTime();
    }
    return MIX_NO_TIME;
}

// ImpactNoise::Start: begins the noise of an impact
void ImpactNoise::Start(float volume, float decay, float frequency, float noise_volume, const FactorList *factors)
{
    if (factors && volume > 0.001f) {
        long linear_volume = (long)(noise_volume * 65536.0f);
        noise_volume_filter->SetVolumes(linear_volume, linear_volume);
        first_filter->SetTaps(factors);
        second_filter->SetTaps(factors);
        noise->Start(volume, decay);
        tone->Start(volume, frequency);
    }
}

// ImpactNoise::Read: reads what the stages make
int ImpactNoise::Read(MixBlock *block, unsigned long *written, void *owner)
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
    return mixer->Read(block, written, this);
}

// ImpactNoise::HasEnded: whether the tone and the noise have died away
int ImpactNoise::HasEnded()
{
    return tone->HasEnded() && noise->HasEnded();
}

// ImpactNoise::Pause: pauses every stage
void ImpactNoise::Pause()
{
    MixSource::Pause();
    if (mixer) {
        mixer->Pause();
    }
    if (first_filter) {
        first_filter->Pause();
    }
    if (second_filter) {
        second_filter->Pause();
    }
    if (noise) {
        noise->Pause();
    }
    if (tone) {
        tone->Pause();
    }
}

// ImpactNoise::Resume: lets every stage go on
void ImpactNoise::Resume()
{
    MixSource::Resume();
    if (mixer) {
        mixer->Resume();
    }
    if (first_filter) {
        first_filter->Resume();
    }
    if (second_filter) {
        second_filter->Resume();
    }
    if (noise) {
        noise->Resume();
    }
    if (tone) {
        tone->Resume();
    }
}

// ImpactNoise::Build: makes the stages and joins them
int ImpactNoise::Build(MixFormat *new_format)
{
    if (!CreateNoiseStage(&noise, new_format) && !CreateRecursiveFilter(&first_filter, new_format)
        && !CreateRecursiveFilter(&second_filter, new_format) && !CreateToneStage(&tone, new_format)
        && !CreatePanFilter(&noise_volume_filter, new_format) && !CreateSoftwareMixer(&mixer, new_format)) {
        int noise_input = first_filter->Open(noise);
        int first_input = second_filter->Open(first_filter);
        int second_input = noise_volume_filter->Open(second_filter);
        int volume_input = mixer->Open(noise_volume_filter);
        int tone_input = mixer->Open(tone);
        if (noise_input != MIX_NO_INPUT && first_input != MIX_NO_INPUT && volume_input != MIX_NO_INPUT
            && tone_input != MIX_NO_INPUT && second_input != MIX_NO_INPUT) {
            return 1;
        }
    }
    FreeStages();
    return 0;
}
