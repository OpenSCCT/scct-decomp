// furniture.h -- AEFurniture
#ifndef CAMPAIGN_GAME_OBJECTS_FURNITURE_H
#define CAMPAIGN_GAME_OBJECTS_FURNITURE_H

#include "../../actor/static_mesh_actor.h"

// Echelon.EFurniture: 0x348 bytes, 166 virtual functions
class AEFurniture : public AStaticMeshActor {
public:
    FName PatternID;
    FName PatternLabel;

    virtual ~AEFurniture() { ConditionalDestroy(); }

    void TriggerPattern();

    // Functions that scripts call.
    void execTriggerPattern(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEFurniture, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_FURNITURE_H
