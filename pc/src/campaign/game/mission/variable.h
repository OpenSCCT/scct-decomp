// variable.h -- AEVariable
#ifndef CAMPAIGN_GAME_MISSION_VARIABLE_H
#define CAMPAIGN_GAME_MISSION_VARIABLE_H

#include "../../actor/actor.h"

// Engine.EVariable: 0x2b4 bytes, 166 virtual functions (table at 0x110c5d00). It has no members. Scripts
// derive a class for each mission that holds its variables.
class AEVariable : public AActor {
public:
    DECLARE_LAZY_CLASS_IN(AEVariable, L"Engine")
};

#endif // CAMPAIGN_GAME_MISSION_VARIABLE_H
