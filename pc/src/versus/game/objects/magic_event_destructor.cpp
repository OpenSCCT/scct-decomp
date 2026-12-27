// magic_event_destructor.cpp -- the destructor of SBase.SMagicEvent and of its event groups
#include "../../classes/sbase_array_owners.h"
#include "../../object/object_destroy.h"
#include "splaced_actors.h"

// ASMagicEvent::~ASMagicEvent
ASMagicEvent::~ASMagicEvent()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_MagicEvent(ASMagicEvent *First, ASMagicEvent *Second)
{
    First->ASMagicEvent::~ASMagicEvent();
    Second->ASMagicEvent::~ASMagicEvent();
}
