// shud_destructor.cpp -- destructor of the SHud script class and of its message arrays
//
// The destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed.
#include "shud_members.h"
#include "../../core/memory_operators.h"
#include "../../object/object_destroy.h"

// ASHud::~ASHud
ASHud::~ASHud()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_Destroy(ASHud *Hud, TArray<FStackedMessage> *Messages)
{
    Hud->ASHud::~ASHud();
    Messages->~TArray();
}
