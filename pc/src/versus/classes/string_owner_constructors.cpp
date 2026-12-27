// string_owner_constructors.cpp -- constructors of the script classes that hold arrays
// of strings
//
// The only work left to each constructor is its vtable, its parent and the element constructors
// of the string arrays, which leave the strings alone.
#include "../object/object_construction.h"
#include "../core/string_no_init.h"
#include "../actor/actor_types.h"
#include "../engine/interactions.h"
#include "../engine/interactions.h"
#include "../actor/game_info.h"
#include "../actor/controller.h"
#include "../actor/hud.h"

// AActor::AActor
AActor::AActor()
{
    OctreeBox.Min.X = 1.f;
    OctreeBox.Max.X = 0;
    bMustInitNetChannels = 0;
}

// AController::AController
inline AController::AController() {}

UBaseGUIController::UBaseGUIController() {}
UConsole::UConsole() {}

// InternalConstructor
void ASecurity::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) ASecurity;
}

// InternalConstructor
void APlayerController::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) APlayerController;
}

// InternalConstructor
void AHUD::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) AHUD;
}

// InternalConstructor
void UBaseGUIController::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UBaseGUIController;
}

// InternalConstructor
void UConsole::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UConsole;
}

// Scaffolding for the link, not part of the unit.
void Driver_StringOwners(void *Storage)
{
    ASecurity::InternalConstructor(Storage);
    APlayerController::InternalConstructor(Storage);
    AHUD::InternalConstructor(Storage);
    UBaseGUIController::InternalConstructor(Storage);
    UConsole::InternalConstructor(Storage);
    new ((EInternal *)Storage) AActor;
}
