// sample_loader.cpp -- loads a sample into the memory of the DirectSound renderer, step by step

#include "sample_loader.h"

extern const VoicePoolCallbacks GVoicePoolCallbacks;

// SampleLoader::SampleLoader
SampleLoader::SampleLoader(IDirectSound8 *new_device, SampleDesc *new_desc, Sample *new_sample, unsigned char *new_data,
                           unsigned char *new_stream)
{
    desc = new_desc;
    sample = new_sample;
    data = new_data;
    stream = new_stream;
    loaded_buffers = 0;
    device = new_device;
    buffer_loader = 0;
    state = STATE_INIT;
}

// SampleLoader::GetResult
SampleLoader::Result SampleLoader::GetResult()
{
    switch (state) {
    case STATE_FAILED:
        return RESULT_FAILED;
    case STATE_DONE:
        return RESULT_DONE;
    }
    return RESULT_PENDING;
}

// SampleLoader::Init
void SampleLoader::Init()
{
    unsigned char *samples = 0;

    if (!desc->streamed) {
        samples = data + desc->data_offset;
    }
    sample->id = desc->id;
    sample->unk_4 = desc->unk_4;
    sample->volume = desc->volume;
    if (desc->external) {
        sample->sample_format = desc->sample_format;
    } else {
        sample->sample_format = 0;
    }
    sample->has_pan = desc->has_pan;
    sample->is_3d = desc->has_room_effect;
    sample->has_room_effect = desc->is_3d;
    sample->external = desc->external;
    sample->rate = desc->rate;
    sample->bits = desc->bits;
    sample->channels = desc->channels;
    unsigned long shift = sample->channels;
    sample->looped = desc->looped;
    sample->attack_size = desc->attack_size;
    if (sample->looped) {
        sample->size = desc->loop_size + desc->attack_size;
    } else {
        sample->size = desc->attack_size;
    }
    if (!desc->external) {
        sample->attack_samples = sample->attack_size >> shift;
        sample->sample_count = sample->size >> shift;
    } else {
        sample->attack_samples = desc->loop_samples;
        if (sample->looped) {
            sample->sample_count = desc->loop_sample_count + desc->loop_samples;
        } else {
            sample->sample_count = desc->loop_samples;
        }
    }
    sample->streamed = desc->streamed;
    sample->bytes_per_second = desc->unk_40;
    if (desc->streamed) {
        sample->stream_data = stream + desc->stream_offset;
        sample->stream_size = desc->data_offset;
        state = STATE_DONE;
        return;
    }
    if (desc->external) {
        sample->stream_data = samples;
        state = STATE_DONE;
        return;
    }
    sample->data = samples;
    sample->voice_count = desc->voice_count;
    sample->buffer_count = desc->buffer_count;
    if (sample->buffer_count != 0) {
        sample->buffers = (CachedBuffers **)SND_fn_pvMallocSnd(sample->buffer_count * sizeof(CachedBuffers *));
        if (sample->buffers == 0) {
            state = STATE_FAILED;
            return;
        }
    } else {
        sample->buffers = 0;
    }
    if (sample->voice_count != -1) {
        sample->voices = new VoicePool;
        if (sample->voices) {
            sample->voices->Init(&GVoicePoolCallbacks, sample->voice_count);
        }
    } else {
        sample->voices = 0;
    }
    state = STATE_BEGIN_BUFFERS;
    Step();
}

// SampleLoader::LoadBuffers
void SampleLoader::LoadBuffers()
{
    switch (buffer_loader->GetResult()) {
    case SampleBufferLoader::RESULT_NONE:
    case SampleBufferLoader::RESULT_FAILED:
        state = STATE_FAILED;
        break;
    case SampleBufferLoader::RESULT_PENDING:
        break;
    case SampleBufferLoader::RESULT_DONE:
        sample->buffers[loaded_buffers] = buffer_loader->TakeBuffers();
        if (buffer_loader) {
            delete buffer_loader;
        }
        buffer_loader = 0;
        loaded_buffers++;
        state = STATE_BEGIN_BUFFERS;
        break;
    default:
        state = STATE_FAILED;
        break;
    }
}

// SampleLoader::Step
void SampleLoader::Step()
{
    if (buffer_loader) {
        buffer_loader->Step();
    }
    switch (state) {
    case STATE_INIT:
        Init();
        break;
    case STATE_BEGIN_BUFFERS:
        BeginBuffers();
        break;
    case STATE_LOAD_BUFFERS:
        LoadBuffers();
        break;
    case STATE_FAILED:
    case STATE_DONE:
        return;
    }
    if (state == STATE_FAILED) {
        if (buffer_loader) {
            delete buffer_loader;
            buffer_loader = 0;
        }
        device = 0;
        desc = 0;
        sample = 0;
        data = 0;
    }
}
