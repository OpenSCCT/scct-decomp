// queued_input_read.cpp -- reads the blocks that a stream has queued
#include "stream_inputs.h"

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
                                                                "latency : This is not supported yet. "
                                                                "Reset is ignored.");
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
