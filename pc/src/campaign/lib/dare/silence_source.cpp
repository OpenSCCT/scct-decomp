// silence_source.cpp -- plays a pause of a given length through the software mixer

#include "pan_filter.h"
#include "silence_source.h"

// SilenceSource::~SilenceSource
SilenceSource::~SilenceSource()
{
}

// SilenceSource::SetTrackVolume: silence has no tracks
void SilenceSource::SetTrackVolume(long volume, long time, long shape, long track, long group)
{
}

// SilenceSource::FadeTrackVolume: silence has no tracks
void SilenceSource::FadeTrackVolume(long volume, long time, long shape, long track, long group)
{
}

// SilenceSource::SetParam: nothing changes silence
void SilenceSource::SetParam(const VoiceParam *param)
{
}

// SilenceSource::Build: makes the one stage
int SilenceSource::Build()
{
    MixFormat stage_format;
    SilenceData silence;
    stage_format.type = MIX_FORMAT_PCM;
    stage_format.rate = format.rate;
    stage_format.channels = format.channels;
    stage_format.bits = 16;
    silence.unk_0 = 0;
    silence.sample_count = SND_fn_rMulRealRealSnd(((SilenceResource *)resource)->length, format.rate);
    CreateSilenceStage(&stage, &stage_format, &silence, format.rate);
    return stage != 0;
}

// SilenceSource::FreeStages
void SilenceSource::FreeStages()
{
    if (stage) {
        DestroySilenceStage(&stage);
    }
}

// SilenceSource::SetNextData: there is nothing to open
int SilenceSource::SetNextData(const SourceData *next_data, tdstBlockResourceMem *next_resource)
{
    return stage->SetNextData(next_data);
}

// SilenceSource::GetTime: how much of the time is over
long SilenceSource::GetTime()
{
    if (stage) {
        return stage->GetTime();
    }
    return MIX_NO_TIME;
}

// SilenceSource::SetTime: goes to another time
void SilenceSource::SetTime(long time)
{
    if (stage) {
        stage->SetTime(time);
    }
}

// SilenceSource::GetLength: the length of the pause
long SilenceSource::GetLength()
{
    return ((SilenceResource *)resource)->length;
}

// SilenceSource::GetVolumes: silence has the full volume
void SilenceSource::GetVolumes(long *left, long *right)
{
    *left = VOLUME_ONE;
    *right = VOLUME_ONE;
}

// SilenceSource::Fade: silence has one track only
void SilenceSource::Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user)
{
    stage->Fade(time, shape, volume);
}

// SilenceSource::SetVolume: ends a fade
void SilenceSource::SetVolume(long volume)
{
    stage->SetFixedVolume(volume);
}

// SilenceSource::Pause: stops the time
void SilenceSource::Pause()
{
    stage->Pause();
}

// SilenceSource::Resume: lets the time go on
void SilenceSource::Resume()
{
    if (stage) {
        stage->Resume();
    }
}

// SilenceSource::GetOutput: the one stage
MixSource *SilenceSource::GetOutput()
{
    return stage;
}

// SilenceSource::GetFadeState: silence does not tell
void SilenceSource::GetFadeState(FadeState *state)
{
}

// SilenceSource::SetFadeState: silence does not take it
void SilenceSource::SetFadeState(const FadeState *state)
{
}

// SilenceSource::SilenceSource
__forceinline SilenceSource::SilenceSource()
{
    stage = 0;
    destroy = DestroySilenceSource;
    resource = 0;
}

// SilenceSource::Init: takes the format and the resource and makes the stage
__forceinline int SilenceSource::Init(MixFormat *new_format, tdstBlockResourceMem *new_resource)
{
    if (!SetFormat(new_format)) {
        return 0;
    }
    resource = new_resource;
    return Build();
}

// CreateSilenceSource: makes the source of a pause
int CreateSilenceSource(ResourceSource **source, MixFormat *format, tdstBlockResourceMem *resource,
                        const VoiceParam *param)
{
    if (!resource) {
        return -1;
    }
    SilenceSource *new_source = new SilenceSource;
    if (!new_source) {
        return -1;
    }
    if (!new_source->SetFormat(format)) {
        delete new_source;
        return -1;
    }
    new_source->resource = resource;
    if (!new_source->Build()) {
        delete new_source;
        return -1;
    }
    new_source->SetParam(param);
    *source = new_source;
    return 0;
}
