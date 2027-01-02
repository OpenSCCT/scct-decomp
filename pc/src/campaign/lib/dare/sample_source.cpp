// sample_source.cpp -- plays a sample through the software mixer

#include <stdio.h>

#include "sample_source.h"
#include "sound_manager.h"

// SampleSource::~SampleSource
SampleSource::~SampleSource()
{
}

// SampleSource::SetTrackVolume: a sample has no tracks
void SampleSource::SetTrackVolume(long volume, long time, long shape, long track, long group)
{
}

// SampleSource::FadeTrackVolume: a sample has no tracks
void SampleSource::FadeTrackVolume(long volume, long time, long shape, long track, long group)
{
}

// SampleSource::SetParam: passes the pitch, the volume and the position to the stages
void SampleSource::SetParam(const VoiceParam *param)
{
    PrivateSoundParam converted;
    char message[1024];
    SND_fn_vBestConvertionForSndParToPrivSndPar(*param, &converted, SndManager::GetInstance()->GetPositionFormat(),
                                                resource);
    if (((SampleResource *)resource)->source.is_external && converted.pitch > 1 << 16) {
        sprintf(message,
                "Pitch factor cannot be greater than 1.0 for streamed resource 0x%x.\n"
                "Pitch ratio will be clamped to 1.0",
                resource->Id);
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, message, 3);
        converted.pitch = 1 << 16;
    }
    converted.volume += ((SampleResource *)resource)->volume;
    if (converted.volume < SILENCE_VOLUME) {
        converted.volume = SILENCE_VOLUME;
    }
    chain->SetParam(&converted);
}

// SampleSource::Build: makes the stages and joins them
int SampleSource::Build()
{
    if (!source && CreateDataSource(&source, &data, resource)) {
        goto failed;
    }
    {
        MixFormat input_format;
        input_format.type = MIX_FORMAT_PCM;
        input_format.rate = ((SampleResource *)resource)->rate;
        input_format.channels = SND_fn_ulGetResourceNbChannel(resource);
        input_format.bits = 16;
        if (!chain) {
            if (CreateMixChain(&chain, &input_format, &format, ((SampleResource *)resource)->decoder_type, resource)) {
                goto failed;
            }
        } else if (!chain->SetFormats(&input_format, &format, ((SampleResource *)resource)->decoder_type, resource)) {
            goto failed;
        }
    }
    input = chain->Open(source);
    if (input) {
        goto failed;
    }
    return 1;

failed:
    if (source) {
        DestroyDataSource(&source);
    }
    if (chain) {
        DestroyMixChain(&chain);
    }
    return 0;
}

// SampleSource::FreeStages
void SampleSource::FreeStages()
{
    if (source) {
        DestroyDataSource(&source);
    }
    if (next_source) {
        DestroyDataSource(&next_source);
    }
    if (chain) {
        DestroyMixChain(&chain);
    }
}

// SampleSource::SetNextData: opens what is to be played after this
int SampleSource::SetNextData(const SourceData *next_data, tdstBlockResourceMem *next_resource)
{
    if (source) {
        if (next_data->is_external == data.is_external) {
            return source->OpenData(next_data);
        }
        return CreateDataSource(&next_source, next_data, next_resource) == 0;
    }
    return 0;
}

// SampleSource::Restart: goes on with other data
int SampleSource::Restart(const SourceData *new_data, tdstBlockResourceMem *new_resource)
{
    if (chain && !chain->Close(input)) {
        goto failed;
    }
    input = MIX_NO_INPUT;
    if (next_source) {
        DestroyDataSource(&source);
        source = next_source;
        next_source = 0;
    }
    if (!source->SetNextData(new_data, new_resource)) {
        goto failed;
    }
    {
        MixFormat input_format;
        input_format.type = MIX_FORMAT_PCM;
        input_format.rate = ((SampleResource *)new_resource)->rate;
        input_format.channels = SND_fn_ulGetResourceNbChannel(new_resource);
        input_format.bits = 16;
        if (chain
            && !chain->Reopen(&input_format, &format, ((SampleResource *)new_resource)->decoder_type, new_resource)) {
            goto failed;
        }
    }
    resource = new_resource;
    data = *new_data;
    if (!Build()) {
        goto failed;
    }
    return 1;

failed:
    if (source) {
        DestroyDataSource(&source);
    }
    if (next_source) {
        DestroyDataSource(&next_source);
    }
    if (chain) {
        DestroyMixChain(&chain);
    }
    return 0;
}

// SampleSource::GetTime: the time that is heard now
long SampleSource::GetTime()
{
    if (chain) {
        return chain->GetTime();
    }
    return MIX_NO_TIME;
}

// SampleSource::SetTime: moves the reading position
void SampleSource::SetTime(long time)
{
    if (chain) {
        chain->SetTime(time);
    }
}

// SampleSource::GetLength: the length of the sample
long SampleSource::GetLength()
{
    long sample_count = ((SampleResource *)resource)->source.sample_count;
    if (sample_count < 0) {
        return MIX_NO_TIME;
    }
    float samples = (float)sample_count;
    return (long)(samples / ((SampleResource *)resource)->rate * 65536.0f);
}

// SampleSource::GetVolumes: the volumes of the two speakers
void SampleSource::GetVolumes(long *left, long *right)
{
    if (chain) {
        chain->GetVolumes(left, right);
        return;
    }
    *left = VOLUME_ONE;
    *right = VOLUME_ONE;
}

// SampleSource::Fade: a sample has one track only
void SampleSource::Fade(long time, long shape, long volume, FadeCallback callback, void *callback_user)
{
    chain->Fade(time, shape, volume);
}

// SampleSource::SetVolume: ends a fade at a volume
void SampleSource::SetVolume(long volume)
{
    chain->SetFixedVolume(volume);
}

// SampleSource::GetOutput: the last stage
MixSource *SampleSource::GetOutput()
{
    if (chain) {
        return chain->GetOutput();
    }
    return 0;
}

// SampleSource::GetFadeState: tells where the fade stands
void SampleSource::GetFadeState(FadeState *state)
{
    chain->GetFadeState(state);
}

// SampleSource::SetFadeState: goes on with the fade of another sound
void SampleSource::SetFadeState(const FadeState *state)
{
    chain->SetFadeState(state);
}

// SampleSource::SampleSource
__forceinline SampleSource::SampleSource()
{
    source = 0;
    next_source = 0;
    chain = 0;
    input = MIX_NO_INPUT;
    destroy = DestroySampleSource;
    resource = 0;
}

// SampleSource::Init: takes the data, the format and the resource and makes the stages
__forceinline int SampleSource::Init(const SourceData *new_data, MixFormat *new_format,
                                     tdstBlockResourceMem *new_resource)
{
    if (!SetFormat(new_format)) {
        return 0;
    }
    data = *new_data;
    resource = new_resource;
    return Build();
}

// CreateSampleSource: makes the source of a sample
int CreateSampleSource(ResourceSource **source, const SourceData *data, MixFormat *format,
                       tdstBlockResourceMem *resource, const VoiceParam *param)
{
    if (!resource) {
        return -1;
    }
    SampleSource *new_source = new SampleSource;
    if (!new_source) {
        return -1;
    }
    if (!new_source->SetFormat(format)) {
        delete new_source;
        return -1;
    }
    new_source->data = *data;
    new_source->resource = resource;
    if (!new_source->Build()) {
        delete new_source;
        return -1;
    }
    new_source->SetParam(param);
    *source = new_source;
    return 0;
}
