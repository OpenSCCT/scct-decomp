// silence_stage.cpp -- the stage that gives no samples but tells when its time is over

#include "silence_source.h"

// SilenceStage::SilenceStage
SilenceStage::SilenceStage()
{
    was_end_told = 0;
    time = 0;
    sample_count = 0;
    length = 0;
    unk_3c = 1 << 16;
    track_volume = 1 << 16;
    left_volume = 1 << 16;
    right_volume = 1 << 16;
    is_fading = 0;
    end_time = 1 << 15;
}

// SilenceStage::Open: the stage has no source
int SilenceStage::Open(MixSource *source)
{
    return MIX_NO_INPUT;
}

// SilenceStage::Reopen: the stage has no source
int SilenceStage::Reopen(MixSource *source, int input)
{
    return 0;
}

// SilenceStage::Close: the stage has no source
int SilenceStage::Close(int input)
{
    return 0;
}

// SilenceStage::SupportsFormat: the stage has no source
int SilenceStage::SupportsFormat(MixFormat *other)
{
    return 0;
}

// SilenceStage::~SilenceStage
SilenceStage::~SilenceStage()
{
}

// SilenceStage::SetLength: takes the length in samples
int SilenceStage::SetLength(const SilenceData *data)
{
    if (data->sample_count == 0) {
        return 0;
    }
    sample_count = data->sample_count;
    length = SND_fn_rDivRealRealSnd(data->sample_count, rate);
    return 1;
}

// SilenceStage::SetRate: how many samples a second has
void SilenceStage::SetRate(long new_rate)
{
    rate = new_rate;
}

// SilenceStage::SetNextData: there is nothing to open
int SilenceStage::SetNextData(const SourceData *data)
{
    return 1;
}

// SilenceStage::Pause: stops the time and tells whether it was running
int SilenceStage::Pause()
{
    if (state != STATE_ENDED) {
        state = STATE_PAUSED;
        return 1;
    }
    return 0;
}

// SilenceStage::Resume: lets the time go on and tells whether it does
int SilenceStage::Resume()
{
    if (state != STATE_ENDED) {
        state = STATE_PLAYING;
        return 1;
    }
    return 0;
}

// SilenceStage::SetVolumes: keeps the volumes of the two speakers
void SilenceStage::SetVolumes(long left, long right)
{
    left_volume = left;
    right_volume = right;
}

// SilenceStage::GetVolumes: the volumes of the two speakers
void SilenceStage::GetVolumes(long *left, long *right)
{
    *left = left_volume;
    *right = right_volume;
}

// SilenceStage::SetTrackVolume: keeps the volume
void SilenceStage::SetTrackVolume(long volume)
{
    track_volume = volume;
}

// SilenceStage::SetTime: goes to another time
void SilenceStage::SetTime(long new_time)
{
    time = new_time;
}

// SilenceStage::GetTime: how much of the time is over
long SilenceStage::GetTime()
{
    return state == STATE_ENDED ? MIX_TIME_ENDED : time;
}

// SilenceStage::Read: lets the time of the block pass
int SilenceStage::Read(MixBlock *block, unsigned long *written, void *owner)
{
    if (state == STATE_ENDED) {
        *written = 0;
        return MIX_ENDED;
    }
    if (state == STATE_PAUSED) {
        *written = 0;
        return MIX_PAUSED;
    }
    long block_time = SND_fn_rDivRealRealSnd(block->samples, format.rate);
    long new_time = time + block_time;
    if (new_time > length) {
        *written = SND_fn_rMulRealRealSnd(length - time, format.rate);
        state = STATE_ENDED;
        time = MIX_TIME_ENDED;
        was_end_told = 0;
        return MIX_SILENT_PART_START;
    }
    time = new_time;
    if (is_fading) {
        fade_time -= block_time;
        if (fade_time <= 0) {
            is_fading = 0;
        }
    }
    *written = block->samples;
    if (length - time < end_time && !was_end_told) {
        was_end_told = 1;
        return MIX_SILENT_PART_END;
    }
    return MIX_SILENCE;
}

// SilenceStage::Fade: the fade only takes its time
void SilenceStage::Fade(long new_time, long shape, long volume)
{
    is_fading = 1;
    fade_time = new_time;
}

// SilenceStage::SetFixedVolume: ends a fade
void SilenceStage::SetFixedVolume(long volume)
{
    is_fading = 0;
}

// CreateSilenceStage: makes a stage for a number of samples
int CreateSilenceStage(SilenceStage **stage, MixFormat *format, const SilenceData *data, long rate)
{
    SilenceStage *new_stage = new SilenceStage;
    if (!new_stage) {
        return -1;
    }
    if (!new_stage->SetFormat(format)) {
        delete new_stage;
        return -1;
    }
    new_stage->SetRate(rate);
    if (!new_stage->SetLength(data)) {
        delete new_stage;
        return -1;
    }
    *stage = new_stage;
    return 0;
}
