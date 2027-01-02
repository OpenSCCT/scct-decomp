// synth_source.cpp -- plays the sounds that the synthesizer makes for impacts, rolling and scraping

#include <math.h>

#include "project_info.h"
#include "synth_source.h"
#include "volume_tables.h"

// SynthSource::SynthSource
SynthSource::SynthSource()
{
    has_impact_noise = 0;
    has_rolling_filter = 0;
    converter = 0;
    pan = 0;
    fade = 0;
    impact_tone = 0;
    impact_noise = 0;
    rolling_player = 0;
    scraping_player = 0;
    body_mixer = 0;
    mixer = 0;
    rolling_filter = 0;
    dolby_angle = 0;
    rolling_filter_input = MIX_NO_INPUT;
    filter_input = MIX_NO_INPUT;
    rolling_input = MIX_NO_INPUT;
    scraping_input = MIX_NO_INPUT;
    impact_tone_input = MIX_NO_INPUT;
    impact_noise_input = MIX_NO_INPUT;
    resource = 0;
}

// SynthSource::SetTrackVolume: the sound has no tracks
void SynthSource::SetTrackVolume(long volume, long time, long shape, long track, long group)
{
}

// SynthSource::FadeTrackVolume: the sound has no tracks
void SynthSource::FadeTrackVolume(long volume, long time, long shape, long track, long group)
{
}

// SynthSource::~SynthSource
SynthSource::~SynthSource()
{
}

// SynthSource::GetFilterFrequency: the faster something rolls, the higher are the tones that are left
float SynthSource::GetFilterFrequency(float speed)
{
    const SynthData *data = &((SynthResource *)resource)->data;
    float ratio = speed < data->max_speed ? speed / data->max_speed : 1.0f;
    float frequency = (float)(data->highest_frequency - data->lowest_frequency) * ratio + (float)data->lowest_frequency;
    float limit = (float)(unsigned long)format.rate * 0.5f;
    return frequency > limit ? limit : frequency;
}

// SynthSource::BuildImpact: makes the stages of an impact
int SynthSource::BuildImpact()
{
    if (!impact_tone && CreateToneStage(&impact_tone, &body_format)) {
        return 0;
    }
    if (!impact_noise && has_impact_noise && CreateImpactNoise(&impact_noise, &body_format)) {
        return 0;
    }
    return 1;
}

// SynthSource::OpenRolling: joins the stages of rolling to those of the body
int SynthSource::OpenRolling(const ModeList *modes)
{
    if (has_rolling_filter) {
        if (rolling_filter_input == MIX_NO_INPUT) {
            rolling_filter_input = body_mixer->OpenInGroup(rolling_filter, modes);
            if (rolling_filter_input == MIX_NO_INPUT) {
                return 0;
            }
        }
        if (filter_input == MIX_NO_INPUT) {
            filter_input = rolling_filter->Open(rolling_player);
            if (filter_input == MIX_NO_INPUT) {
                return 0;
            }
        }
    } else if (rolling_input == MIX_NO_INPUT) {
        rolling_input = body_mixer->OpenInGroup(rolling_player, modes);
        if (rolling_input == MIX_NO_INPUT) {
            return 0;
        }
    }
    return 1;
}

// SynthSource::BuildScraping: makes the stage of scraping
int SynthSource::BuildScraping(const ContactParam *contact)
{
    if (!scraping_player && CreateSurfacePlayer(&scraping_player, &body_format, contact->surface,
                                                ((SynthResource *)resource)->data.max_speed)) {
        return 0;
    }
    return 1;
}

// SynthSource::OpenScraping: joins the stage of scraping to those of the body
int SynthSource::OpenScraping(const ModeList *modes)
{
    if (scraping_input == MIX_NO_INPUT) {
        scraping_input = body_mixer->OpenInGroup(scraping_player, modes);
        if (scraping_input == MIX_NO_INPUT) {
            return 0;
        }
    }
    return 1;
}

// SynthSource::GetContactTime: how long an impact touches a surface
float SynthSource::GetContactTime(long surface)
{
    NamedResource *found = GetNamedResource(surface);
    if (!found) {
        return 0;
    }
    return found->contact_time;
}

// SynthSource::StartImpact: makes a body ring that has been hit
int SynthSource::StartImpact(const ContactParam *contact)
{
    const SynthData *data = &((SynthResource *)resource)->data;
    SynthBody *body = FindBody(contact->body);
    if (!body) {
        return 0;
    }
    float contact_time = GetContactTime(contact->surface) + data->contact_time;
    if (contact_time <= 0) {
        return 0;
    }
    if (!BuildImpact()) {
        return 0;
    }
    if (!OpenImpact(&body->modes)) {
        return 0;
    }
    body_mixer->SetInputModes(impact_tone_input, data->impact_volume, &body->modes);
    float ratio = contact->speed > data->max_speed ? 1.0f : contact->speed / data->max_speed;
    float volume = (float)sqrt(ratio * contact->force);
    float frequency = 1.0f / contact_time;
    impact_tone->Start(volume, frequency);
    if (has_impact_noise) {
        long level = ConvertDecibelToLinear((long)(data->noise_level * 65536.0f));
        impact_noise->Start(volume * (level * (1.0f / 65536.0f)), data->noise_decay, frequency, data->noise_volume, &body->noise_factors);
    }
    return 1;
}

// SynthSource::SetImpactBody: lets another body ring
int SynthSource::SetImpactBody(const ContactParam *contact)
{
    SynthBody *body = FindBody(contact->body);
    if (!body) {
        return 0;
    }
    body_mixer->SetInputModes(impact_tone_input, ((SynthResource *)resource)->data.impact_volume, &body->modes);
    return 1;
}

// SynthSource::UpdateRolling: takes how the object rolls now
int SynthSource::UpdateRolling(const RollingParam *rolling)
{
    SynthBody *body = FindBody(rolling->contact.body);
    if (!body) {
        return 0;
    }
    const SynthData *data = &((SynthResource *)resource)->data;
    body_mixer->SetInputModes(has_rolling_filter ? rolling_filter_input : rolling_input, data->impact_volume,
                              &body->modes);
    if (has_rolling_filter) {
        rolling_filter->SetFrequency(GetFilterFrequency(rolling->contact.speed));
    }
    rolling_player->Update(data->rolling_volume, &rolling->contact);
    return 1;
}

// SynthSource::UpdateScraping: takes how the object scrapes now
int SynthSource::UpdateScraping(const ContactParam *contact)
{
    SynthBody *body = FindBody(contact->body);
    if (!body) {
        return 0;
    }
    const SynthData *data = &((SynthResource *)resource)->data;
    body_mixer->SetInputModes(scraping_input, data->impact_volume, &body->modes);
    scraping_player->Update(data->scraping_volume, contact);
    return 1;
}

// SynthSource::SetPosition: passes the volume, the position and the pitch to the stages
void SynthSource::SetPosition(const PrivateSoundParam *param)
{
    if (param) {
        if (pan) {
            long left = 0;
            long right = 0;
            if (format.channels == 1) {
                left = right = ConvertDecibelToLinear(param->volume);
            } else {
                switch (param->format) {
                case 0: {
                    SndReal left_volume;
                    SndReal right_volume;
                    SND_fn_vVolPanToVolLR(param->volume, param->position.channels.pan, &left_volume, &right_volume);
                    left = ConvertDecibelToLinear(left_volume);
                    right = ConvertDecibelToLinear(right_volume);
                    break;
                }
                case 2: {
                    dolby_angle = SND_fn_lSoundAngleToDolbyAngle(dolby_angle, param->position.angle);
                    float left_factor = SND_fn_fGetDolbyLtCoef(dolby_angle);
                    float right_factor = SND_fn_fGetDolbyRtCoef(dolby_angle);
                    long volume = ConvertDecibelToLinear(param->volume);
                    left = SND_fn_rMulRealRealSnd((long)(left_factor * 65536.0f), volume);
                    right = SND_fn_rMulRealRealSnd((long)(right_factor * 65536.0f), volume);
                    break;
                }
                }
            }
            pan->SetVolumes(left, right);
        }
        converter->SetPitch(param->pitch);
    }
}

// SynthSource::FreeStages
void SynthSource::FreeStages()
{
    if (impact_tone) {
        DestroyToneStage(&impact_tone);
    }
    if (impact_noise) {
        DestroyImpactNoise(&impact_noise);
    }
    if (rolling_player) {
        DestroySurfacePlayer(&rolling_player);
    }
    if (scraping_player) {
        DestroySurfacePlayer(&scraping_player);
    }
    if (rolling_filter) {
        DestroyLowPassFilter(&rolling_filter);
    }
    if (body_mixer) {
        DestroyGroupMixer(&body_mixer);
    }
    if (mixer) {
        DestroySoftwareMixer(&mixer);
    }
    if (converter) {
        DestroyRateConverter(&converter);
    }
    if (pan) {
        DestroyPanFilter(&pan);
    }
    if (fade) {
        DestroyFadeFilter(&fade);
    }
}

// SynthSource::GetTime: the sound as a whole has no time
long SynthSource::GetTime()
{
    return MIX_NO_TIME;
}

// SynthSource::GetImpactTime: how long the impact has been heard
long SynthSource::GetImpactTime()
{
    if (impact_tone) {
        return impact_tone->GetTime();
    }
    return MIX_NO_TIME;
}

// SynthSource::GetRollingTime: how long the object has been rolling
long SynthSource::GetRollingTime()
{
    if (rolling_player) {
        return rolling_player->GetTime();
    }
    return MIX_NO_TIME;
}

// SynthSource::GetScrapingTime: how long the object has been scraping
long SynthSource::GetScrapingTime()
{
    if (scraping_player) {
        return scraping_player->GetTime();
    }
    return MIX_NO_TIME;
}

// SynthSource::SetTime: the sound as a whole has no time
void SynthSource::SetTime(long time)
{
}

// SynthSource::GetVolumes: the volumes of the two speakers
void SynthSource::GetVolumes(long *left, long *right)
{
    if (pan) {
        pan->GetVolumes(left, right);
        return;
    }
    *left = 1 << 16;
    *right = 1 << 16;
}

// SynthSource::Fade: moves the volume over time
void SynthSource::Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user)
{
    if (fade) {
        fade->Fade(time, shape, volume);
    }
}

// SynthSource::SetVolume: ends a fade at a volume
void SynthSource::SetVolume(long volume)
{
    if (fade) {
        fade->SetFixedVolume(volume);
    }
}

// SynthSource::Pause: pauses every stage
void SynthSource::Pause()
{
    if (rolling_player) {
        rolling_player->Pause();
    }
    if (scraping_player) {
        scraping_player->Pause();
    }
    if (impact_tone) {
        impact_tone->Pause();
    }
    if (impact_noise) {
        impact_noise->Pause();
    }
    if (rolling_filter) {
        rolling_filter->Pause();
    }
    if (body_mixer) {
        body_mixer->Pause();
    }
    if (mixer) {
        mixer->Pause();
    }
    if (converter) {
        converter->Pause();
    }
    if (pan) {
        pan->Pause();
    }
    if (fade) {
        fade->Pause();
    }
}

// SynthSource::Resume: lets every stage go on
void SynthSource::Resume()
{
    if (rolling_player) {
        rolling_player->Resume();
    }
    if (scraping_player) {
        scraping_player->Resume();
    }
    if (impact_tone) {
        impact_tone->Resume();
    }
    if (impact_noise) {
        impact_noise->Resume();
    }
    if (rolling_filter) {
        rolling_filter->Resume();
    }
    if (body_mixer) {
        body_mixer->Resume();
    }
    if (mixer) {
        mixer->Resume();
    }
    if (converter) {
        converter->Resume();
    }
    if (pan) {
        pan->Resume();
    }
    if (fade) {
        fade->Resume();
    }
}

// SynthSource::StopRolling
void SynthSource::StopRolling()
{
    if (rolling_player) {
        rolling_player->Stop();
    }
}

// SynthSource::StopScraping
void SynthSource::StopScraping()
{
    if (scraping_player) {
        scraping_player->Stop();
    }
}

// SynthSource::GetOutput: the last stage
MixSource *SynthSource::GetOutput()
{
    return fade;
}

// SynthSource::GetFadeState: tells where the fade stands
void SynthSource::GetFadeState(FadeState *state)
{
    if (fade) {
        fade->GetState(state);
        return;
    }
    state->is_fading = 0;
    state->samples_left = 0;
    state->target_volume = 0;
    state->current_volume = 0;
}

// SynthSource::SetFadeState: goes on with the fade of another sound
void SynthSource::SetFadeState(const FadeState *state)
{
    if (fade) {
        fade->SetState(state);
    }
}

// IsStagePlaying: whether a stage exists and can still be heard
static inline int IsStagePlaying(MixSource *stage)
{
    if (stage) {
        return !stage->HasEnded();
    }
    return 0;
}

// SynthSource::IsImpactPlaying: whether an impact can still be heard
int SynthSource::IsImpactPlaying()
{
    int is_tone_playing = impact_tone ? !impact_tone->HasEnded() : 0;
    if (is_tone_playing) {
        int is_noise_playing = impact_noise ? !impact_noise->HasEnded() : 0;
        if (is_noise_playing) {
            return 1;
        }
    }
    return 0;
}

// DestroySynthSource
void DestroySynthSource(SynthSource **source)
{
    if (*source) {
        (*source)->FreeStages();
        delete *source;
        *source = 0;
    }
}

// SynthSource::StartScraping: begins the noise of an object that scrapes
int SynthSource::StartScraping(const ContactParam *contact)
{
    SynthBody *body;
    if (!scraping_player && CreateSurfacePlayer(&scraping_player, &body_format, contact->surface,
                                                ((SynthResource *)resource)->data.max_speed)
        || !(body = FindBody(contact->body))) {
        return 0;
    }
    const SynthData *data = &((SynthResource *)resource)->data;
    if (!OpenScraping(&body->modes)) {
        return 0;
    }
    scraping_player->Start(data->scraping_volume, contact);
    return UpdateScraping(contact) != 0;
}

// SynthSource::Build: makes the stages that every sound needs and joins them
int SynthSource::Build(tdstBlockResourceMem *new_resource)
{
    const SynthData *data = &((SynthResource *)new_resource)->data;
    MixFormat mixed_format;
    body_format.type = MIX_FORMAT_PCM;
    body_format.rate = data->rate;
    body_format.channels = data->channels;
    body_format.bits = data->bits;
    bodies = &data->bodies;
    has_impact_noise = data->has_impact_noise;
    has_rolling_filter = data->has_rolling_filter;
    mixed_format = format;
    if (!CreateFadeFilter(&fade, &format) && !CreatePanFilter(&pan, &format)) {
        if (body_format.channels != format.channels) {
            mixed_format.channels = body_format.channels;
        }
        if (!CreateRateConverter(&converter, &mixed_format) && !CreateSoftwareMixer(&mixer, &body_format)
            && !CreateGroupMixer(&body_mixer, &body_format)) {
            int pan_input = fade->Open(pan);
            int converter_input = pan->Open(converter);
            int mixer_input = converter->Open(mixer);
            int body_input = mixer->Open(body_mixer);
            if (pan_input != MIX_NO_INPUT && converter_input != MIX_NO_INPUT && mixer_input != MIX_NO_INPUT
                && body_input != MIX_NO_INPUT) {
                return 1;
            }
        }
    }
    FreeStages();
    return 0;
}

// CreateSynthSource: makes the source of a sound of the synthesizer
int CreateSynthSource(SynthSource **source, MixFormat *format, tdstBlockResourceMem *resource,
                      const VoiceParam *param)
{
    if (!resource) {
        return -1;
    }
    SynthSource *new_source = new SynthSource;
    if (!new_source) {
        return -1;
    }
    if (!new_source->SetFormat(format)) {
        delete new_source;
        return -1;
    }
    new_source->resource = resource;
    if (!new_source->Build(resource)) {
        delete new_source;
        return -1;
    }
    new_source->SetParam(param);
    *source = new_source;
    return 0;
}
