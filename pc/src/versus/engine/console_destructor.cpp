// console_destructor.cpp -- UBaseGUIController: destruction
#include "interactions.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// UBaseGUIController::~UBaseGUIController
UBaseGUIController::~UBaseGUIController()
{
    ConditionalDestroy();
}
