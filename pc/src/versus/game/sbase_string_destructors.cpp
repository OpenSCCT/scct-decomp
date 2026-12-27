// sbase_string_destructors.cpp -- destructors of the SBase script classes that own many
// strings and arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Parent classes list the size the executable gives them, not their members.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../core/containers.h"
#include "../core/string_no_init.h"
#include "gadgets/gadgets.h"
#include "player/splayer_controller.h"

#include "mission/persistent_data_types.h"
#include "../object/object_destroy.h"
#include "mission/spersistent_data.h"

// ASPlayerController::~ASPlayerController
ASPlayerController::~ASPlayerController()
{
    ConditionalDestroy();
}

// ASGadMultiMinesLauncher::~ASGadMultiMinesLauncher
ASGadMultiMinesLauncher::~ASGadMultiMinesLauncher()
{
    ConditionalDestroy();
}

// USPersistentData::~USPersistentData
USPersistentData::~USPersistentData()
{
    ConditionalDestroy();
}
