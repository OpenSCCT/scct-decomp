// sample_resource.cpp -- sample resources the game makes itself and services for any resource

#include "rdsound3d.h"
#include "resource_players.h"
#include "sound_transfer.h"

extern "C" {
#include "sndstr.h"
}

// The memory of a resource that the game makes. All names are invented.
struct WaveInfo {
    long format;
    unsigned long sample_count;
    unsigned long bits;
    unsigned long channels;
    unsigned long rate;
};

#define WAVE_INFO_PCM 1
#define SAMPLE_FORMAT_PCM 1
#define NO_STREAM_OFFSET 0xffffffff

void LoadSampleResource(SampleDesc *desc, Sample *sample, unsigned char *data);
void UnloadSampleResource(Sample *sample);
extern "C" void __stdcall SND_fn_vStopBeforeUnLoadResSnd(tdstBlockResourceMem *resource);

// DescribeSample: describes a sample that the game holds in memory or streams from a file
void DescribeSample(SampleDesc *desc, const WaveInfo *info, int looped, int streamed, int external)
{
    SND_fn_vMemsetSnd(desc, 0, sizeof(SampleDesc));
    desc->unk_4 = TYPE_SAMPLE;
    switch (info->format) {
    case WAVE_INFO_PCM:
        desc->size = info->sample_count;
        if (info->bits == 16) {
            desc->size <<= 1;
        }
        if (info->channels == 2) {
            desc->size <<= 1;
        }
        desc->streamed = 0;
        desc->looped = looped;
        desc->external = external;
        desc->data_offset = 0;
        desc->unk_c = 0;
        desc->volume = 0;
        desc->has_pan = 0;
        desc->is_3d = 0;
        desc->has_room_effect = 0;
        desc->voice_count = 1;
        desc->buffer_count = 1;
        desc->unk_40 = info->rate;
        desc->streamed = streamed;
        if (looped) {
            desc->attack_size = 0;
            desc->attack_samples = 0;
            desc->loop_size = desc->size;
            desc->loop_sample_count = desc->size / (info->bits / 8);
            desc->loop_sample_count /= info->channels;
        } else {
            desc->attack_size = desc->size;
            desc->attack_samples = desc->size / (info->bits / 8);
            desc->attack_samples /= info->channels;
            desc->loop_size = 0;
            desc->loop_sample_count = 0;
        }
        desc->rate = info->rate;
        desc->bits = info->bits;
        desc->channels = info->channels;
        desc->sample_format = SAMPLE_FORMAT_PCM;
        desc->stream_offset = NO_STREAM_OFFSET;
        break;
    }
}

// CreateSampleResource: makes a resource of a sample in memory
Sample *CreateSampleResource(unsigned char *data, const WaveInfo *info, int looped, int external)
{
    SampleDesc desc;

    DescribeSample(&desc, info, looped, 0, external);
    Sample *sample = (Sample *)SND_fn_pvMallocSnd(sizeof(Sample));
    if (sample) {
        SND_fn_vMemsetSnd(sample, 0, sizeof(Sample));
        LoadSampleResource(&desc, sample, data);
        sample->loaded = 1;
    } else {
        sample = 0;
        sample->loaded = 0;
    }
    return sample;
}

// CreateStreamedSampleResource: makes a resource of a sample in a file
Sample *CreateStreamedSampleResource(const char *file_name, long name_length, const WaveInfo *info, int looped,
                                     unsigned long data_offset)
{
    SampleDesc desc;

    DescribeSample(&desc, info, looped, 1, 1);
    desc.data_offset = data_offset;
    Sample *sample = (Sample *)SND_fn_pvMallocSnd(sizeof(Sample));
    if (sample) {
        SND_fn_vMemsetSnd(sample, 0, sizeof(sample));
        LoadSampleResource(&desc, sample, 0);
        sample->stream_data = (unsigned char *)SND_fn_pvMallocSnd(name_length + 1);
        SND_fn_vStrncpy((char *)sample->stream_data, file_name, name_length + 1);
        sample->loaded = 1;
    } else {
        sample = 0;
        sample->loaded = 0;
    }
    return sample;
}

// DestroySampleResource: stops the voices of the resource and frees it
void DestroySampleResource(Sample *sample)
{
    SND_fn_vStopBeforeUnLoadResSnd((tdstBlockResourceMem *)sample);
    if (sample->streamed && sample->stream_data) {
        SND_fn_vFreeSnd(sample->stream_data);
        sample->stream_data = 0;
    }
    UnloadSampleResource(sample);
    SND_fn_vFreeSnd(sample);
}

// SetResourceVolume: sets the volume that is added to that of the resource
int SetResourceVolume(tdstBlockResourceMem *resource, long volume)
{
    if (resource) {
        switch (resource->eType) {
        case TYPE_SAMPLE:
            return SetSampleVolume(resource, volume);
        case TYPE_SWITCH:
            return SetSwitchVolume((SwitchResource *)resource, volume);
        case TYPE_MULTI_LAYER:
            return SetMultiLayerVolume((MultiLayerResource *)resource, volume);
        case TYPE_RANDOM:
            return SetRandomVolume((RandomResource *)resource, volume);
        case TYPE_THEME:
            return SetThemeVolume((ThemeResource *)resource, volume);
        }
    }
    return 0;
}

// IsResourceStreamed: whether the data of the resource stays in a file
int IsResourceStreamed(tdstBlockResourceMem *resource)
{
    if (resource) {
        switch (resource->eType) {
        case TYPE_SAMPLE:
            return IsSampleStreamed(&resource->uRes.stSample);
        case TYPE_MULTITRACK:
            return IsMultiTrackStreamed(&resource->uRes.stMultiTrack);
        case TYPE_SEQUENCE:
            return 0;
        case TYPE_SWITCH:
            return 0;
        case TYPE_RANDOM:
            return 0;
        case TYPE_THEME:
            return 0;
        case TYPE_MULTI_LAYER:
            return 0;
        case TYPE_SILENCE:
            return 0;
        case TYPE_SYNTH:
            return 0;
        }
    }
    return 0;
}

// IsResourceLoaded: whether the resource is ready to play
int IsResourceLoaded(tdstBlockResourceMem *resource)
{
    if (!resource) {
        return 0;
    }
    return resource->bIsLoaded;
}

// GetDiskResourceSize: the size of the data a stored resource needs
unsigned long GetDiskResourceSize(const tdstBlockResourceDisk *disk)
{
    switch (disk->eType) {
    case TYPE_SAMPLE:
        return GetDiskSampleSize(&disk->bBalance);
    case TYPE_MULTITRACK:
        return GetDiskMultiTrackSize(&disk->bBalance);
    }
    return 0;
}

// IsDiskResourceStreamed: whether the data of a stored resource stays in a file
int IsDiskResourceStreamed(const tdstBlockResourceDisk *disk)
{
    switch (disk->eType) {
    case TYPE_SAMPLE:
        return IsDiskSampleStreamed(&disk->bBalance);
    case TYPE_MULTITRACK:
        return 1;
    }
    return 0;
}

// GetBlockKind: the kind of block that the data of a stored resource goes to
long GetBlockKind(const tdstBlockResourceDisk *disk)
{
    switch (disk->eType) {
    case TYPE_SAMPLE:
        if (((const SampleDesc *)disk)->streamed) {
            SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "\nResource must not be streamed!\n");
            return BLOCK_INVALID;
        }
        if (((const SampleDesc *)disk)->external) {
            return BLOCK_MAIN;
        }
        if (((const SampleDesc *)disk)->buffer_count == ((const SampleDesc *)disk)->voice_count || ((const SampleDesc *)disk)->voice_count == 1) {
            return BLOCK_SOUND;
        }
        return BLOCK_DEFAULT;
    case TYPE_MULTITRACK:
        if (disk->use_external) {
            SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "\nResource must not be streamed!\n");
            return BLOCK_INVALID;
        }
        return BLOCK_MAIN;
    default:
        SND_fn_vDisplayError(E_uwSndInvalidTypeOfResource, "");
        return BLOCK_INVALID;
    }
}
