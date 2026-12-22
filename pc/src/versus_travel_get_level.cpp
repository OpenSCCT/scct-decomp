// versus_travel_get_level.cpp -- the level a traveller's connection belongs to
//
// Slot 3 of the notification interface that versus_travel.h describes.

class ULevel;

class FTravelLauncher {
public:
    virtual ULevel *NotifyGetLevel();

    ULevel *Level;          // +0x04
};

// 0x184050: FTravelLauncher::NotifyGetLevel
ULevel *FTravelLauncher::NotifyGetLevel()
{
    return Level;
}
