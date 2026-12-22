// versus_analog_track_array.cpp -- removing tracks from a motion's array
#include "versus_analog_track_array.h"

// TArray<AnalogTrack>::Remove
template void TArray<AnalogTrack>::Remove(INT Index, INT Count);

// Scaffolding for the link, not part of the unit.
void Driver_Remove(TArray<AnalogTrack> *Array)
{
    Array->~TArray();
}
