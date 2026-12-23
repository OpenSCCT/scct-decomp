// travel_get_level.cpp -- the level a traveller's connection belongs to
//
// Slot 3 of the notification interface that engine/travel.h describes.
#include "travel_classes.h"

// 0x184050: FTravelLauncher::NotifyGetLevel
ULevel *FTravelLauncher::NotifyGetLevel()
{
    return Level;
}
