// analog_track_making.cpp -- from the keys as they are made to one block of memory
#include "skeletal_views.h"

// PackAnalogTrackSmall: packs a track and puts it in one block of memory. The name is invented.
void PackAnalogTrackSmall(const FAnalogTrack &Track, FAnalogTrackSmall &Small, UBOOL bShortQuats, UBOOL bFloatPositions,
                          UBOOL bWordTimes)
{
    FPackedAnalogTrack Packed;
    PackAnalogTrack(Track, Packed, bShortQuats, bFloatPositions, bWordTimes);
    MakeAnalogTrackSmall(Packed, Small);
}
