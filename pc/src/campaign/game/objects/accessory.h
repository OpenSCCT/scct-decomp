// accessory.h -- AEAccessory
#ifndef CAMPAIGN_GAME_OBJECTS_ACCESSORY_H
#define CAMPAIGN_GAME_OBJECTS_ACCESSORY_H

#include "gameplay_object.h"
#include "../event_names.h"

class AEPawn;
struct FstAccessoryInfo;

// Echelon.EAccessory: 0x400 bytes, 180 virtual functions
class AEAccessory : public AEGameplayObject {
public:
    BYTE AccInfo;  // eAccInfo

    virtual ~AEAccessory() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void AccSetup(AEPawn *pawn, const FstAccessoryInfo &info);

    // Events that the scripts define.
    void eventSetup()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_Setup), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEAccessory, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_ACCESSORY_H
