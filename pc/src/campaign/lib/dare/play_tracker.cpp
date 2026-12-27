// play_tracker.cpp -- the stage that tells when the parts of a stream are heard

#include "play_tracker.h"

extern "C" {
#include "sndreal.h"
}

// PlayTracker::Reset: forgets the source
void PlayTracker::Reset()
{
    unk_6c = -1;
    source = 0;
}

// PlayTracker::~PlayTracker
PlayTracker::~PlayTracker()
{
}

// PlayTracker::SetFormat: takes a format and works out the size of a sample
int PlayTracker::SetFormat(MixFormat *new_format)
{
    int is_valid = MixSource::SetFormat(new_format);
    if (is_valid) {
        if (new_format->bits == 16) {
            block_size = new_format->channels * 2;
        } else {
            is_valid = 0;
        }
    }
    return is_valid;
}

// PlayTracker::SetPartReadCallback: sets whom to tell that a part has been read
void PlayTracker::SetPartReadCallback(Callback callback, void *user)
{
    part_read = callback;
    part_read_user = user;
}

// PlayTracker::SetWaitCallback: sets whom to tell that the wait is over
void PlayTracker::SetWaitCallback(Callback callback, void *user)
{
    wait_done = callback;
    wait_done_user = user;
}

// PlayTracker::SetEndCallback: sets whom to tell that the last part has been read
void PlayTracker::SetEndCallback(Callback callback, void *user)
{
    end = callback;
    end_user = user;
}

// PlayTracker::SetPartHeardCallback: sets whom to tell that a part has been heard
void PlayTracker::SetPartHeardCallback(Callback callback, void *user)
{
    part_heard = callback;
    part_heard_user = user;
}

// PlayTracker::StartWait: starts to count the samples of a time
void PlayTracker::StartWait(long time, long unk_4, long unk_8)
{
    is_waiting = 1;
    waited_samples = 0;
    wait_samples = SND_fn_rMulRealRealSnd(format.rate, time);
    unk_50 = unk_4;
}

// PlayTracker::GetWaitedSamples: how many samples the wait has seen
long PlayTracker::GetWaitedSamples()
{
    return waited_samples;
}

// PlayTracker::Unk_1: does nothing
void PlayTracker::Unk_1(long unk_0)
{
}

// PlayTracker::Open: takes a source that gives exactly the format of the stage
int PlayTracker::Open(MixSource *new_source)
{
    MixFormat source_format;
    new_source->GetFormat(&source_format);
    if (source_format.type != 1 || source_format.bits != format.bits || source_format.channels != format.channels ||
        source_format.rate != format.rate) {
        return MIX_NO_INPUT;
    }
    if (is_immediate) {
        source = new_source;
        latency_samples = 0;
    } else {
        latency_samples = SND_fn_rMulRealRealSnd(latency, format.rate);
        source = new_source;
    }
    return 0;
}

// PlayTracker::Reopen: the stage cannot change its source
int PlayTracker::Reopen(MixSource *new_source, int input)
{
    return 0;
}

// PlayTracker::Close: takes the source away
int PlayTracker::Close(int input)
{
    if (!source) {
        return 0;
    }
    source = 0;
    return 1;
}

// PlayTracker::SupportsFormat: whether a format is that of the stage
int PlayTracker::SupportsFormat(MixFormat *other)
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

// PlayTracker::SetTime: the stage only counts, its time cannot be set
void PlayTracker::SetTime(long time)
{
}

// PlayTracker::GetTime: the time of the samples that have been heard
long PlayTracker::GetTime()
{
    if (is_immediate) {
        return MIX_NO_TIME;
    }
    return SND_fn_rDivRealRealSnd(played_samples, format.rate);
}

// PlayTracker::Read: reads from the source part by part and tells the callbacks about each
int PlayTracker::Read(MixBlock *block, unsigned long *written, void *owner)
{
    MixBlock rest;
    int result = MIX_ENDED;
    unsigned long count = 0;
    unsigned long done = 0;
    rest.data = block->data;
    rest.samples = block->samples;
    if (state == STATE_ENDED) {
        *written = 0;
        return MIX_ENDED;
    }
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    while (rest.samples && !has_source_ended && source) {
        rest.data = (char *)block->data + done * block_size;
        result = source->Read(&rest, &count, this);
        switch (result) {
        case MIX_PART_END:
        case MIX_SILENT_PART_END:
            if (is_immediate && is_part_pending) {
                is_part_pending = 0;
            }
            if (is_part_pending) {
                is_end_pending = 1;
                result = MIX_DATA;
            } else if (end) {
                end(end_user);
                was_end_told = 1;
            }
            break;
        case MIX_PART_START:
        case MIX_SILENT_PART_START:
            if (!was_end_told && end) {
                end(end_user);
            }
            was_end_told = 0;
            if (part_read) {
                part_read(part_read_user);
            }
            is_part_pending = 1;
            if (is_immediate) {
                part_samples_left = 0;
            } else {
                part_samples_left = SND_fn_rMulRealRealSnd(latency, format.rate);
            }
            break;
        case MIX_ENDED:
            has_source_ended = 1;
            if (!is_part_pending) {
                state = STATE_ENDED;
            }
            break;
        }
        rest.samples -= count;
        done += count;
        if (result == MIX_ERROR || result == MIX_FINISHED) {
            break;
        }
    }
    if (is_in_latency) {
        latency_samples -= done;
        if (latency_samples <= 0) {
            played_samples = -latency_samples;
            is_in_latency = 0;
        }
    } else if (is_part_pending) {
        part_samples_left -= block->samples;
        if (part_samples_left <= 0) {
            if (part_heard) {
                part_heard(part_heard_user);
            }
            if (is_end_pending) {
                is_end_pending = 0;
                if (end) {
                    end(end_user);
                    was_end_told = 1;
                }
            }
            if (has_source_ended || !source) {
                state = STATE_ENDED;
            }
            is_part_pending = 0;
            played_samples = -part_samples_left;
        } else {
            played_samples += block->samples;
        }
    } else {
        played_samples += done;
    }
    *written = done;
    if (is_waiting) {
        waited_samples += block->samples;
        if (waited_samples >= wait_samples || !source) {
            if (wait_done) {
                wait_done(wait_done_user);
            }
            is_waiting = 0;
            is_part_pending = 0;
            has_source_ended = 0;
            played_samples = 0;
            if (is_immediate) {
                latency_samples = 0;
            } else {
                latency_samples = SND_fn_rMulRealRealSnd(latency, format.rate);
            }
            is_in_latency = 1;
        }
    }
    if (result == MIX_ENDED && is_part_pending) {
        return MIX_FINISHED;
    }
    return result;
}

// CreatePlayTracker: makes a stage that gives samples in a format
int CreatePlayTracker(PlayTracker **tracker, MixFormat *format)
{
    PlayTracker *new_tracker = new PlayTracker;
    if (new_tracker) {
        if (!new_tracker->SetFormat(format)) {
            delete new_tracker;
            return -1;
        }
        *tracker = new_tracker;
        return 0;
    }
    return -1;
}
