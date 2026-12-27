// game_info_object.cpp -- construction and destruction of Engine.GameInfo
//
// Member names and offsets are those of the script package Engine. The constructor leaves every
// member to the class object; its unwind code and the destructor release the strings.
#include "../object/object_construction.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../core/string_no_init.h"
#include "../actor/actor_types.h"
#include "../actor/game_info.h"

// AActor::AActor
AActor::AActor()
{
    OctreeBox.Min.X = 1.f;
    OctreeBox.Max.X = 0;
    bMustInitNetChannels = 0;
}

// AGameInfo::~AGameInfo
AGameInfo::~AGameInfo()
{
    ConditionalDestroy();
}

// InternalConstructor
void AGameInfo::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) AGameInfo;
}

// Scaffolding for the link, not part of the units.
void Driver_GameInfo(void *Storage, AGameInfo *Info)
{
    AGameInfo::InternalConstructor(Storage);
    AGameInfo::InternalConstructor(Info);
    new ((EInternal *)Storage) AActor;
    Info->AGameInfo::~AGameInfo();
}
