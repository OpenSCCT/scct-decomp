// sbase_event_actor_destructors.cpp -- destructors of the SBase alarm, objective, event and
// animated mesh actors
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Names, element types and offsets come from the script packages; a range named
// unk_<offset> holds members the destructors do not touch.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"
#include "../core/string_no_init.h"
#include "objects/splaced_actors.h"
#include "objects/objectives.h"

class ASObjectiveTrigger;
class AZoneInfo;

// ASAnimatedMesh::~ASAnimatedMesh
ASAnimatedMesh::~ASAnimatedMesh()
{
    ConditionalDestroy();
}

// ASMagicEvent::~ASMagicEvent
ASMagicEvent::~ASMagicEvent()
{
    ConditionalDestroy();
}

// ASObjective::~ASObjective
ASObjective::~ASObjective()
{
    ConditionalDestroy();
}

// ASAlarm::~ASAlarm
ASAlarm::~ASAlarm()
{
    ConditionalDestroy();
}
