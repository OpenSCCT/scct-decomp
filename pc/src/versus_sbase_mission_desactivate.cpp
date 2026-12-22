// versus_sbase_mission_desactivate.cpp -- ends a mission
#include "versus_sbase_mission_types.h"

// ASMission::Desactivate: ends the mission and all its objectives
void ASMission::Desactivate()
{
    ASObjective::Desactivate();
    ObjectiveTaken = 1;
    for (INT i = 0; i < Objectives.Num(); i++)
        if (Objectives(i))
            Objectives(i)->Desactivate();
}
