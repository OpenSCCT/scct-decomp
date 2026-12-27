// smemory.cpp -- the stage that reads a block of memory

#include "data_source.h"

// EndMemorySources: there is nothing to end
void EndMemorySources()
{
}

// SMemory::~SMemory
SMemory::~SMemory()
{
}

// SMemory::OpenData: the data is given with SetNextData
int SMemory::OpenData(const SourceData *new_data)
{
    return 1;
}

// SMemory::SupportsFormat: the bytes have no format
int SMemory::SupportsFormat(MixFormat *format)
{
    return 0;
}

// SMemory::SetPosByte: goes on reading at another position
void SMemory::SetPosByte(unsigned long new_position)
{
    if (new_position > data.size) {
        if (data.size - new_position > 500) {
            SND_fn_vDisplayErrorEx(E_uwSndFatalErr,
                                   "SMemory::SetPosByte() -> A position is requested that is out of memory "
                                   "resource range.", 3);
            return;
        }
        position = data.size;
        return;
    }
    position = new_position;
    state = STATE_PLAYING;
}

// SMemory::GetPosByte: how much has been read
long SMemory::GetPosByte()
{
    return state == STATE_ENDED ? MIX_TIME_ENDED : position;
}

// SMemory::ReadBytes: copies the next bytes and tells the reader when the end comes near
int SMemory::ReadBytes(MixBlock *block, unsigned long *read, void *owner)
{
    switch (state) {
    case STATE_PLAYING: {
        unsigned long wanted = block->samples;
        unsigned long count = data.size;
        if (wanted < count && position < count - wanted) {
            count = wanted;
        } else {
            count -= position;
        }
        *read = count;
        SND_fn_vMemCopySnd(block->data, data.data + position, count);
        position += count;
        if (count >= wanted && position != data.size) {
            if (!was_end_told && data.size - position <= end_size) {
                was_end_told = 1;
                return MIX_PART_END;
            }
            return MIX_DATA;
        }
        state = STATE_ENDED;
        return MIX_PART_START;
    }
    case STATE_PAUSED:
        *read = 0;
        return MIX_PAUSED;
    case STATE_ENDED:
        *read = 0;
        return MIX_ENDED;
    }
    *read = 0;
    return MIX_ERROR;
}
