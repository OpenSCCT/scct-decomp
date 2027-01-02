// key_time_search.cpp -- the key of a packed track at a time
#include <algorithm>

#include "skeletal_views.h"

// The library's search for the first number that is not less, and how far two places are apart.
template BYTE *std::lower_bound(BYTE *First, BYTE *Last, const FLOAT &Value);

// FindByteKey: the last key of a track with times of one byte that is not after Time, or -1 at the end of the track. The name is
// invented.
INT FindByteKey(const FAnalogTrackSmall &Track, FLOAT Time)
{
    BYTE *Times = Track.Data;
    BYTE *End = Times + Track.TimeBytes;
    BYTE *Key = std::lower_bound(Times + 1, End, Time);
    if (Key != End)
        return Key - Times - 1;
    return -1;
}
