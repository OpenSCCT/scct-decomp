// stream_inputs.cpp -- the stages that take the samples the game delivers itself

#include "stream_inputs.h"

// DestroySampleInput: every input knows the function that frees it
void DestroySampleInput(SampleInput **input)
{
    (*input)->destroy(input);
}

// SampleInput::GetPosByte: how much has been read
long SampleInput::GetPosByte()
{
    return position;
}

// SampleInput::PushBuffer: a plain input has no queue
int SampleInput::PushBuffer(const MixBlock *block, void *owner, int is_last)
{
    return -1;
}

// SampleInput::PushReset: a plain input has no queue
int SampleInput::PushReset()
{
    return -1;
}

// SampleInput::Clear: a plain input has no queue
void SampleInput::Clear()
{
}

// SampleInput::Restart: a plain input has no queue
void SampleInput::Restart()
{
}

// SampleInput::Open: the input is the first stage and takes no source
int SampleInput::Open(MixSource *source)
{
    return MIX_NO_INPUT;
}

// SampleInput::Reopen: the input is the first stage and takes no source
int SampleInput::Reopen(MixSource *source, int input)
{
    return 0;
}

// SampleInput::Close: the input is the first stage and takes no source
int SampleInput::Close(int input)
{
    return 0;
}

// SampleInput::~SampleInput
SampleInput::~SampleInput()
{
}

// SampleInput::IsStereo: whether the samples are for two speakers
int SampleInput::IsStereo()
{
    return format.channels == 2;
}

// SampleInput::SupportsFormat: whether a format is that of the input
int SampleInput::SupportsFormat(MixFormat *other)
{
    if (other->type != format.type) {
        return 0;
    }
    if (other->bits != format.bits) {
        return 0;
    }
    if (other->channels != format.channels) {
        return 0;
    }
    if (other->rate != format.rate) {
        return 0;
    }
    return 1;
}

// CallbackInput::~CallbackInput
CallbackInput::~CallbackInput()
{
}

// CallbackInput::ReadBytes: lets the game fill the whole block
int CallbackInput::ReadBytes(MixBlock *block, unsigned long *written, void *owner)
{
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    fill(user, block->samples, block->data);
    *written = block->samples;
    position += block->samples;
    return MIX_DATA;
}

// EmptyInput::~EmptyInput
EmptyInput::~EmptyInput()
{
}

// EmptyInput::ReadBytes: tells that there is nothing to play
int EmptyInput::ReadBytes(MixBlock *block, unsigned long *written, void *owner)
{
    return MIX_ENDED;
}

// QueuedInput::Append: puts a block at the end of the queue
__forceinline void QueuedInput::Append(Buffer *buffer)
{
    buffer->previous = 0;
    buffer->list = 0;
    buffer->next = 0;
    buffer->previous = buffers.last;
    buffer->list = &buffers;
    if (buffers.first == 0) {
        buffers.first = buffer;
    } else {
        buffers.last->next = buffer;
    }
    buffers.last = buffer;
    buffers.count++;
    buffer_count++;
}

// QueuedInput::Drop: takes a block out of the queue and tells its owner
__forceinline void QueuedInput::Drop(Buffer *buffer)
{
    if (buffer) {
        if (!buffer->is_reset) {
            release(user, buffer->number, buffer->owner);
        }
        buffers.Unlink(buffer);
        SND_fn_vFreeSnd(buffer);
        buffer_count--;
    }
}

void DestroyQueuedInput(SampleInput **input);

// QueuedInput::QueuedInput
QueuedInput::QueuedInput()
{
    full_reads = 0;
    is_reset_pending = 0;
    is_empty = 1;
    was_reset_last = 1;
    phase = PHASE_FILLING;
    user = 0;
    release = 0;
    next_number = 0;
    buffer_count = 0;
    position = 0;
    state = STATE_PLAYING;
    buffers.first = 0;
    buffers.last = 0;
    buffers.count = 0;
    destroy = DestroyQueuedInput;
}

// QueuedInput::~QueuedInput
QueuedInput::~QueuedInput()
{
    for (Buffer *buffer = buffers.first, *next = buffer ? buffer->next : 0; buffer;
         buffer = next, next = buffer ? buffer->next : 0) {
        Drop(buffer);
    }
}

// QueuedInput::PushBuffer: puts a block of samples into the queue and returns its number
int QueuedInput::PushBuffer(const MixBlock *block, void *owner, int is_last)
{
    Buffer *buffer = (Buffer *)SND_fn_pvMallocSnd(sizeof(Buffer));
    if (!buffer) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Could not push buffer, not enough memory.");
        return -1;
    }
    buffer->is_reset = 0;
    buffer->number = next_number;
    next_number++;
    buffer->size = block->samples;
    buffer->data = (char *)block->data;
    buffer->position = 0;
    buffer->owner = owner;
    Append(buffer);
    if (is_last) {
        PushReset();
    }
    return buffer->number;
}

// QueuedInput::PushReset: puts a mark into the queue that ends a part
int QueuedInput::PushReset()
{
    Buffer *buffer = (Buffer *)SND_fn_pvMallocSnd(sizeof(Buffer));
    if (!buffer) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "Could not push buffer, not enough memory.");
        return -1;
    }
    buffer->is_reset = 1;
    buffer->number = next_number;
    next_number++;
    Append(buffer);
    return buffer->number;
}

// QueuedInput::Clear: empties the queue
void QueuedInput::Clear()
{
    for (Buffer *buffer = buffers.first, *next = buffer ? buffer->next : 0; buffer;
         buffer = next, next = buffer ? buffer->next : 0) {
        Drop(buffer);
    }
}

// QueuedInput::Restart: starts a new part
void QueuedInput::Restart()
{
    phase = PHASE_FILLING;
}

// QueuedInput::ReadBytes: gives the bytes of the queue and tells where a part ends
int QueuedInput::ReadBytes(MixBlock *block, unsigned long *written, void *owner)
{
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    if (buffer_count == 0) {
        *written = 0;
        return MIX_FINISHED;
    }
    int has_reset = 0;
    unsigned long size = 0;
    for (Buffer *queued = buffers.first; queued; queued = queued->next) {
        if (queued->is_reset == 1) {
            has_reset = 1;
        }
        size += queued->size - queued->position;
    }
    if (!has_reset && size < block->samples) {
        *written = 0;
        return MIX_FINISHED;
    }
    unsigned long done = 0;
    while (done != block->samples) {
        if (is_reset_pending) {
            if (is_empty) {
                *written = 0;
                is_reset_pending = 0;
                return MIX_FINISHED;
            }
            switch (phase) {
            case PHASE_FILLING:
                phase = PHASE_ENDING;
                *written = 0;
                return MIX_PART_END;
            case PHASE_ENDING:
                is_reset_pending = 0;
                phase = PHASE_ENDED;
                *written = 0;
                return MIX_PART_START;
            case PHASE_ENDED:
                *written = 0;
                return MIX_FINISHED;
            }
        }
        if (buffer_count == 0) {
            *written = done;
            return MIX_FINISHED;
        }
        Buffer *buffer = buffers.first;
        if (!buffer) {
            *written = done;
            return MIX_FINISHED;
        }
        if (buffer->is_reset == 1) {
            buffers.Unlink(buffer);
            SND_fn_vFreeSnd(buffer);
            buffer_count--;
            if (was_reset_last) {
                if (!is_empty) {
                    SND_fn_vDisplayError(E_uwSndGenericWarning,
                                         "Warning: 2 Queued resets in a row, second one ignored.");
                }
            } else {
                was_reset_last = 1;
                if (phase != PHASE_ENDED && phase != PHASE_FILLING) {
                    phase = PHASE_ENDED;
                    *written = done;
                    return MIX_PART_START;
                }
                if (phase == PHASE_ENDED) {
                    SND_fn_vDisplayError(E_uwSndGenericWarning, "Time between 2 resets is smaller than audio renderer "
                                                                "latency : This is not supported yet. ");
                } else {
                    is_reset_pending = 1;
                }
            }
        } else {
            is_empty = 0;
            was_reset_last = 0;
            const char *source = buffer->data + buffer->position;
            char *target = (char *)block->data + done;
            unsigned long count = block->samples - done;
            if (count > buffer->size - buffer->position) {
                count = buffer->size - buffer->position;
            }
            SND_fn_vMemCopySnd(target, source, count);
            buffer->position += count;
            done += count;
            if (buffer->position == buffer->size) {
                release(user, buffer->number, buffer->owner);
                buffers.Unlink(buffer);
                SND_fn_vFreeSnd(buffer);
                buffer_count--;
            }
        }
    }
    *written = block->samples;
    if (phase == PHASE_FILLING) {
        if (full_reads > 1) {
            full_reads = 0;
            phase = PHASE_ENDING;
            return MIX_PART_END;
        }
        full_reads++;
    }
    return MIX_DATA;
}
