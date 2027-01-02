// sstream.cpp -- the stage that reads a file while it plays

#include <stdio.h>

#include "data_source.h"
#include "sound_files.h"
#include "project_info.h"

// InitStreams: starts the thread that reads the files
int InitStreams()
{
    unsigned long count = GetStreamCount();
    float time = ((float)GetStreamBufferTime() + 2.0f) * (1.0f / 65536.0f);
    return SND_fn_bInitStreamAsyncSnd(count, time);
}

// EndStreams: ends the thread that reads the files
void EndStreams()
{
    SND_fn_vDesInitStreamAsyncSnd();
}

// SStream::SStream
SStream::SStream()
{
    format.type = MIX_FORMAT_BYTES;
    destroy = DestroyStream;
    next_stream = SOUND_STREAM_INVALID;
    stream = SOUND_STREAM_INVALID;
    has_ended = 0;
    next_size = 0;
    next_left = 0;
    size = 0;
    left = 0;
    position = 0;
    is_counted = 0;
}

// SStream::HasTooMany: whether the project allows no further stream
int SStream::HasTooMany()
{
    if (GStreamCount >= GetStreamCount()) {
        char message[1024] = "Too Many Streaming ::SStream";
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, message, 3);
        return 1;
    }
    return 0;
}

// SStream::Count: counts the stream among the open ones
void SStream::Count()
{
    GStreamCount++;
    is_counted = 1;
}

// SStream::Uncount: no longer counts the stream among the open ones
void SStream::Uncount()
{
    if (is_counted) {
        GStreamCount--;
        is_counted = 0;
    }
}

// SStream::SetNextData: whether another file is already waiting behind the one that is read
int SStream::SetNextData(const SourceData *data, tdstBlockResourceMem *new_resource)
{
    resource = new_resource;
    return next_stream != SOUND_STREAM_INVALID;
}

// SStream::OpenData: opens the file that is to be read next
int SStream::OpenData(const SourceData *data)
{
    if (HasTooMany()) {
        return 0;
    }
    char path[256];
    SND_fn_vResolveFileName(data->data, path, sizeof(path) - 1);
    next_stream = SND_fn_hCreateStreamAsyncSnd(path, data->byte_rate);
    if (next_stream == SOUND_STREAM_INVALID) {
        return 0;
    }
    SND_fn_vStartStreamAsyncSnd(next_stream, data->start, data->size);
    next_left = next_size = data->size;
    Count();
    return 1;
}

// SStream::SupportsFormat: the bytes have no format
int SStream::SupportsFormat(MixFormat *format)
{
    return 0;
}

// SStream::SetPosByte: the position of a stream cannot be set
void SStream::SetPosByte(unsigned long new_position)
{
}

// SStream::GetPosByte: how much has been read
long SStream::GetPosByte()
{
    return state == STATE_ENDED ? MIX_TIME_ENDED : position;
}

// GetFileName: the file of a resource, for the error texts
static __forceinline const char *GetFileName(const tdstBlockResourceMem *resource)
{
    if (resource->eType == TYPE_SAMPLE) {
        return (const char *)resource->uRes.stSample.sample_data;
    }
    return (const char *)resource->uRes.stMultiTrack.data;
}

// SStream::ReadBytes: reads what has arrived, first of the file that plays and then of the next one
int SStream::ReadBytes(MixBlock *block, unsigned long *read, void *owner)
{
    int result = MIX_ERROR;
    char message[1024];
    if (has_ended) {
        has_ended = 0;
        position = 0;
    }
    switch (state) {
    case STATE_PLAYING:
        if (stream != SOUND_STREAM_INVALID) {
            unsigned long count = block->samples < left ? block->samples : left;
            int read_state = SND_fn_eSynchStreamAsyncSnd(stream, count, block->data, read);
            left -= *read;
            switch (read_state) {
            case STREAM_READ_PART:
                result = MIX_DATA;
                break;
            case STREAM_READ_NOTHING:
                result = MIX_FINISHED;
                break;
            case STREAM_READ_END:
                SND_fn_vDestroyStreamAsyncSnd(stream);
                stream = SOUND_STREAM_INVALID;
                left = 0;
                size = 0;
                has_ended = 1;
                result = MIX_PART_START;
                break;
            case STREAM_READ_UNKNOWN:
                sprintf(message, "End of file %s occured too soon (file is probably corrupted).", GetFileName(resource));
                SND_fn_vDisplayErrorEx(E_uwSndErrorReadingFile, message, 3);
                SND_fn_vDestroyStreamAsyncSnd(stream);
                stream = SOUND_STREAM_INVALID;
                left = 0;
                size = 0;
                has_ended = 1;
                result = MIX_PART_START;
                break;
            default:
                sprintf(message, "Unexpected error %d while streaming %s.", read_state, GetFileName(resource));
                SND_fn_vDisplayErrorEx(E_uwSndErrorReadingFile, message, 3);
                SND_fn_vDestroyStreamAsyncSnd(stream);
                stream = SOUND_STREAM_INVALID;
                left = 0;
                size = 0;
                has_ended = 1;
                result = MIX_PART_START;
                break;
            }
        } else if (next_stream != SOUND_STREAM_INVALID) {
            unsigned long count = block->samples < next_left ? block->samples : next_left;
            int read_state = SND_fn_eSynchStreamAsyncSnd(next_stream, count, block->data, read);
            next_left -= *read;
            switch (read_state) {
            case STREAM_READ_PART:
                if (SND_fn_bIsLastStreamAsyncDoneSnd(next_stream)) {
                    stream = next_stream;
                    size = next_size;
                    next_stream = SOUND_STREAM_INVALID;
                    left = next_left;
                    next_left = 0;
                    next_size = 0;
                    result = MIX_PART_END;
                    Uncount();
                } else {
                    result = MIX_DATA;
                }
                break;
            case STREAM_READ_NOTHING:
                result = MIX_FINISHED;
                break;
            case STREAM_READ_END:
                SND_fn_vDestroyStreamAsyncSnd(next_stream);
                next_stream = SOUND_STREAM_INVALID;
                next_left = 0;
                next_size = 0;
                has_ended = 1;
                result = MIX_PART_START;
                Uncount();
                break;
            case STREAM_READ_UNKNOWN:
                sprintf(message, "End of file %s occured too soon (file is probably corrupted).", GetFileName(resource));
                SND_fn_vDisplayErrorEx(E_uwSndErrorReadingFile, message, 3);
                SND_fn_vDestroyStreamAsyncSnd(next_stream);
                next_stream = SOUND_STREAM_INVALID;
                next_left = 0;
                next_size = 0;
                has_ended = 1;
                result = MIX_PART_START;
                Uncount();
                break;
            default:
                sprintf(message, "Unexpected error %d while streaming %s.", read_state, GetFileName(resource));
                SND_fn_vDisplayErrorEx(E_uwSndErrorReadingFile, message, 3);
                SND_fn_vDestroyStreamAsyncSnd(next_stream);
                next_stream = SOUND_STREAM_INVALID;
                next_left = 0;
                next_size = 0;
                has_ended = 1;
                result = MIX_PART_START;
                Uncount();
                break;
            }
        } else {
            *read = 0;
            result = MIX_PART_START;
        }
        break;
    case STATE_PAUSED:
        *read = 0;
        return MIX_PAUSED;
    case STATE_ENDED:
        *read = 0;
        return MIX_ENDED;
    default:
        *read = 0;
        break;
    }
    position += *read;
    return result;
}

// CreateStream: makes a stream and opens its file
int CreateStream(DataSource **source, const SourceData *data, tdstBlockResourceMem *resource)
{
    SStream *stream = new SStream;
    if (!stream) {
        SND_fn_vDisplayError(E_uwSndFatalErr, "SStream Error: Not enough memory to create streaming source.");
        return -1;
    }
    stream->resource = resource;
    if (!stream->OpenData(data)) {
        delete stream;
        return -1;
    }
    *source = stream;
    return 0;
}
