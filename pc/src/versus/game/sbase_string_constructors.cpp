// sbase_string_constructors.cpp -- constructors of the SBase script classes that hold arrays
// of strings
//
// The only work left to each constructor is its vtable, its parent and the element constructors
// of the string arrays, which leave the strings alone.
#include "../object/object_construction.h"
#include "../actor/actor_types.h"
#include "objects/splaced_actors.h"
#include "gadgets/gadgets.h"

// AActor::AActor
AActor::AActor()
{
    OctreeBox.Min.X = 1.f;
    OctreeBox.Max.X = 0;
    bMustInitNetChannels = 0;
}

#include "mission/persistent_data_types.h"
#include "../core/string_no_init.h"
#include "mission/spersistent_data.h"

// UPersistentData::UPersistentData: the class object gives the members their values.
inline UPersistentData::UPersistentData() : Maps(E_NoInit), LevelName(E_NoInit), BannedIPs(E_NoInit)
{
}

// InternalConstructor
void USPersistentData::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) USPersistentData;
}

// InternalConstructor
void ASZoneTips::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ASZoneTips;
}

// InternalConstructor
void ASGadStickyCam::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ASGadStickyCam;
}

// InternalConstructor
void ASGadMultiMinesLauncher::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ASGadMultiMinesLauncher;
}

// Scaffolding for the link, not part of the unit.
void Driver_StringOwners(void *Storage)
{
    USPersistentData::InternalConstructor(Storage);
    ASZoneTips::InternalConstructor(Storage);
    ASGadStickyCam::InternalConstructor(Storage);
    ASGadMultiMinesLauncher::InternalConstructor(Storage);
    new ((EInternal *)Storage) AActor;
}
