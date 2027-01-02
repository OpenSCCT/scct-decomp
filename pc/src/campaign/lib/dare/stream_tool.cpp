// stream_tool.cpp -- keeps the buffer of a stream filled just far enough ahead of the place that plays

#include "hw_stream_tool.h"
#include <math.h>
#include <string.h>

#define MINIMUM_LEAD 40.0f          // in milliseconds
#define SMOOTHING 0.98f

// How long the steps of the play position are, how much they vary and how far ahead the streams are kept, in
// milliseconds. The names are invented.
extern float GAverageStep;
extern float GStepDeviation;
extern float GStreamLead;
extern SndReal GStreamLeadTime;

// CHWStreamTool::CHWStreamTool
CHWStreamTool::CHWStreamTool()
{
    state = STATE_CLOSED;
    m_pDSBufferEx = 0;
    source = 0;
    block_align = 0;
    bytes_per_millisecond = 0.0f;
    room_effect = 0;
    buffer_size = 0;
    buffer_time = 0.0f;
    block_size = 0;
    block_time = 0.0f;
    m_lPrio = 0;
    write_position = 0;
    last_position = 0;
    unk_28 = 0;
    step_time = 0.0f;
    filled = 0;
    format.rate = 0;
    format.channels = 0;
    format.bits = 0;
    prepared = 0;
}

// CHWStreamTool::SupportsFormat: whether the tool can play samples of the format
int CHWStreamTool::SupportsFormat(const MixFormat *format)
{
    if (format->type != MIX_FORMAT_PCM) {
        return 0;
    }
    if (format->bits != 16) {
        return 0;
    }
    if (format->channels != 1 && format->channels != 2) {
        return 0;
    }
    return 1;
}

// CHWStreamTool::Open: gets ready to play a source
int CHWStreamTool::Open(MixSource *new_source, long new_room_effect, unsigned long priority)
{
    MixFormat source_format;

    if (!new_source || source) {
        return 0xffff;
    }
    new_source->GetFormat(&source_format);
    if (!SupportsFormat(&source_format)) {
        return 0xffff;
    }
    format = *(const PcmFormat *)&source_format.bits;
    source = new_source;
    block_align = format.channels * sizeof(short);
    bytes_per_millisecond = format.rate * block_align * 0.001f;
    room_effect = new_room_effect;
    m_lPrio = priority;
    if (CreateBuffer()) {
        state = STATE_READY;
        return (int)this;
    }
    return 0xffff;
}

// Smooth: mixes a value into an average
static __forceinline void Smooth(float &average, float value)
{
    if (average != 0.0f) {
        average = average * SMOOTHING + value * (1.0f - SMOOTHING);
    } else {
        average = value;
    }
}

// RaiseTo: raises a value to a minimum
static __forceinline void RaiseTo(float &value, float minimum)
{
    if (value < minimum) {
        value = minimum;
    }
}

// LowerTo: lowers a value to a maximum
static __forceinline void LowerTo(float &value, float maximum)
{
    if (value > maximum) {
        value = maximum;
    }
}

// CHWStreamTool::GetMissingBlocks: how many blocks to add so that the buffer is far enough ahead
unsigned long CHWStreamTool::GetMissingBlocks()
{
    unsigned long play;
    unsigned long write;

    if (state == STATE_PLAYING && m_pDSBufferEx->GetCurrentPosition(&play, &write) >= 0) {
        long distance = write - play;
        if (distance < 0) {
            distance += buffer_size;
        }
        float milliseconds_per_byte = 1.0f / bytes_per_millisecond;
        float reserved_time = distance * milliseconds_per_byte;
        if (write != last_position) {
            distance = write - last_position;
            if (distance < 0) {
                distance += buffer_size;
            }
            step_time = distance * milliseconds_per_byte;
            Smooth(GAverageStep, step_time);
            Smooth(GStepDeviation, fabsf(step_time - GAverageStep));
            last_position = write;
            RaiseTo(GStreamLead, GStepDeviation * 5.0f + GAverageStep * 3.0f);
            if (GStreamLead < step_time) {
                GStreamLead = step_time;
                GStreamLeadTime = SND_fn_rGetCurrentTime(GReverbTimer);
            }
            RaiseTo(GStreamLead, MINIMUM_LEAD);
            LowerTo(GStreamLead, buffer_time - reserved_time);
            if (SND_fn_rGetCurrentTime(GReverbTimer) - GStreamLeadTime > 3 << 16) {
                LowerTo(GStreamLead, GStepDeviation * 5.0f + GAverageStep * 3.0f);
                GStreamLeadTime = SND_fn_rGetCurrentTime(GReverbTimer);
            }
            long queued = write_position - write;
            if (queued < 0) {
                queued += buffer_size;
            }
            float queued_time = queued / bytes_per_millisecond;
            float missing_time = GStreamLead - queued_time;
            if (!(missing_time <= 0.0f)) {
                float blocks_per_millisecond = 1.0f / block_time;
                long count = (long)(missing_time * blocks_per_millisecond);
                if (count == 0) {
                    count = 1;
                }
                float room_time = buffer_time - (queued_time + reserved_time);
                if (count * block_time > room_time) {
                    count = (long)(room_time * blocks_per_millisecond);
                }
                return count;
            }
        }
    }
    return 0;
}

// CHWStreamTool::Update: writes the next blocks of the source into the buffer
int CHWStreamTool::Update()
{
    unsigned long count = 0;
    unsigned long written = 0;
    MixBlock block;

    if (!source) {
        return 0;
    }
    switch (state) {
    case STATE_CLOSED:
        break;
    case STATE_ENDING:
    case STATE_READY:
        count = 1;
        break;
    case STATE_PLAYING:
        count = GetMissingBlocks();
        break;
    default:
        return 0;
    }
    for (unsigned long i = 0; i < count; i++) {
        int result;

        written = 0;
        if (!m_pDSBufferEx) {
            return 0;
        }
        if (!LockBlock()) {
            return 0;
        }
        GetBlock(&block);
        if (state == STATE_ENDING) {
            if (filled >= buffer_size) {
                state = STATE_CLOSED;
                return UnlockBlock() >= 0;
            }
            filled += block_size;
            result = MIX_ENDED;
        } else {
            result = source->Read(&block, &written, this);
        }
        unsigned long bytes = written * block_align;
        switch (result) {
        case MIX_PAUSED:
        case MIX_ENDED:
        case MIX_PART_START:
        case MIX_FINISHED:
            if (bytes) {
                memset((char *)block.data + bytes, 0, block_size - bytes);
            } else {
                memset(block.data, 0, block_size);
            }
            break;
        case MIX_SILENCE:
        case MIX_SILENT_PART_START:
        case MIX_SILENT_PART_END:
            if (bytes) {
                memset(block.data, 0, block_size);
            }
            break;
        }
        if (UnlockBlock() < 0) {
            return 0;
        }
        write_position = (write_position + block_size) % buffer_size;
        if (state == STATE_READY) {
            if (!Play()) {
                return 0;
            }
            state = STATE_PLAYING;
        }
    }
    return 1;
}
