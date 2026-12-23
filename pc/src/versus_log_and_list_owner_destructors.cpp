// versus_log_and_list_owner_destructors.cpp -- destructors of engine and menu classes that own arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. The unwind code reaches the array destructors through link-time conventions.
#include "versus_log_and_list_owners.h"
#include "versus_memory_operators.h"

// AZoneInfo::~AZoneInfo
AZoneInfo::~AZoneInfo()
{
    ConditionalDestroy();
}

// ADecorationList::~ADecorationList
ADecorationList::~ADecorationList()
{
    ConditionalDestroy();
}

// ASLogManager::~ASLogManager
ASLogManager::~ASLogManager()
{
    ConditionalDestroy();
}

// UGUIList::~UGUIList
UGUIList::~UGUIList()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the units.
void Driver_ScriptArrayOwners(AZoneInfo *Zone, ADecorationList *Decoration, ASLogManager *Log,
                              UGUIList *List)
{
    Zone->AZoneInfo::~AZoneInfo();
    Decoration->ADecorationList::~ADecorationList();
    Log->ASLogManager::~ASLogManager();
    List->UGUIList::~UGUIList();
}
