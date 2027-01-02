// transition_controller_start.cpp -- UETransitionController is made and put on the list of its level
#include "../../actor/level_infos.h"
#include "../../level/level.h"
#include "transition_controller.h"

// UETransitionController::UETransitionController (0x331f60): the level keeps every object of the characters.
UETransitionController::UETransitionController(ULevel *L)
{
    L->GetLevelInfo()->AIObj.AddItem(this);
}
