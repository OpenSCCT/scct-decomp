// mix_source.cpp -- what every stage of the software mixer has in common

#include "mix_source.h"

#include <stdio.h>

// MixSource::ReportError: shows an error text together with the resource that is being mixed
void MixSource::ReportError(unsigned long unk_0, unsigned long unk_1, unsigned long unk_2, const char *text)
{
    char message[1024] = "\0";
    if (resource) {
        switch (resource->eType) {
        case TYPE_MULTITRACK:
            if (resource->uRes.stMultiTrack.use_external) {
                sprintf(message, "%s\nError occuring while mixing res Id 0x%x (%s).", text, resource->Id,
                        resource->uRes.stMultiTrack.data);
            }
            break;
        case TYPE_SAMPLE:
            if (resource->uRes.stSample.external) {
                sprintf(message, "%s\nError occuring while mixing res Id 0x%x (%s).", text, resource->Id,
                        resource->uRes.stSample.sample_data);
            }
            break;
        }
        if (message[0] == 0) {
            sprintf(message, "%s\nError occuring while mixing res Id 0x%x.", text, resource->Id);
        }
    } else {
        sprintf(message, "%s\nError occuring while mixing an undefined res.", text);
    }
    _snd_assert_message(unk_0, unk_1, unk_2, message);
}

// MixSource::operator new
void *MixSource::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// MixSource::operator delete
void MixSource::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// MixSource::MixSource: starts without a resource and without an input
MixSource::MixSource()
{
    input_count = 0;
    state = STATE_PLAYING;
    resource = 0;
}

// MixSource::SetVolume: a plain stage has no volume
void MixSource::SetVolume(long volume)
{
}

// MixSource::SetPosByte: a plain stage cannot move its reading position
void MixSource::SetPosByte(unsigned long position)
{
}

// MixSource::GetPosByte: a plain stage does not know its position
long MixSource::GetPosByte()
{
    return MIX_NO_TIME;
}

// MixSource::SetTime: a plain stage keeps no time
void MixSource::SetTime(long time)
{
}

// MixSource::GetTime: a plain stage does not know its time
long MixSource::GetTime()
{
    return MIX_NO_TIME;
}

// MixSource::GetPosition: a plain stage has no position
long MixSource::GetPosition()
{
    return 0;
}

// MixSource::ReadBytes: a plain stage cannot read
int MixSource::ReadBytes(MixBlock *block, unsigned long *written, void *owner)
{
    return MIX_ERROR;
}

// MixSource::Read: a plain stage cannot read
int MixSource::Read(MixBlock *block, unsigned long *written, void *owner)
{
    return MIX_ERROR;
}

// MixSource::Reset: lets the stage play again
void MixSource::Reset()
{
    state = STATE_PLAYING;
}

// MixSource::Pause: stops a playing stage
void MixSource::Pause()
{
    if (state == STATE_PLAYING) {
        state = STATE_PAUSED;
    }
}

// MixSource::Resume: lets a paused stage go on
void MixSource::Resume()
{
    if (state == STATE_PAUSED) {
        state = STATE_PLAYING;
    }
}

// MixSource::SetFormat: takes a format that the stage can handle
int MixSource::SetFormat(MixFormat *new_format)
{
    if (!IsValidFormat(new_format)) {
        return 0;
    }
    format = *new_format;
    return 1;
}

// MixSource::IsValidFormat: whether the stage can handle a format
int MixSource::IsValidFormat(MixFormat *new_format)
{
    if (!new_format->type) {
        return 0;
    }
    if (new_format->bits != 16) {
        return 0;
    }
    if (new_format->channels != 1 && new_format->channels != 2) {
        return 0;
    }
    return 1;
}

// MixSource::GetFormat: copies the format of the stage
void MixSource::GetFormat(MixFormat *result)
{
    *result = format;
}

// MixSource::HasEnded: whether the stage has given its last sample
int MixSource::HasEnded()
{
    return state == STATE_ENDED;
}

// MixSource::~MixSource
MixSource::~MixSource()
{
}
