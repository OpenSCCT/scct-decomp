// info_class_destructors.cpp -- destructors of the info actors that own strings and arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Member names and element types come from the script packages; a range named
// unk_<offset> holds members the destructors do not touch.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"
#include "../core/string_no_init.h"
#include "mission/sbase_game_info.h"

// ASTeamInfo::~ASTeamInfo
ASTeamInfo::~ASTeamInfo()
{
    ConditionalDestroy();
}

// AGameReplicationInfo::~AGameReplicationInfo
AGameReplicationInfo::~AGameReplicationInfo()
{
    ConditionalDestroy();
}

// ALevelInfo::~ALevelInfo
ALevelInfo::~ALevelInfo()
{
    ConditionalDestroy();
}
