// object_destructors.cpp -- destructors of the objects of the game: a class's destructor comes out
// where the class is constructed
#include "chair.h"
#include "computer_access_component.h"
#include "elevator_panel.h"
#include "furniture.h"
#include "gameplay_object.h"
#include "gaz_grenade.h"
#include "hacking_gameplay.h"
#include "secondary_ammo.h"

// ConstructGameplayObject: constructs an object of the class over a copy of its defaults. The name
// is invented.
void ConstructGameplayObject(void *Place)
{
    new(Place) AEGameplayObject;
}

// ConstructHackingGameplay: constructs an object of the class over a copy of its defaults. The name
// is invented.
void ConstructHackingGameplay(void *Place)
{
    new(Place) AEHackingGameplay;
}

// ConstructElevatorPanel: constructs an object of the class over a copy of its defaults. The name
// is invented.
void ConstructElevatorPanel(void *Place)
{
    new(Place) AEElevatorPanel;
}

// ConstructComputerAccessComponent: constructs an object of the class over a copy of its defaults.
// The name is invented.
void ConstructComputerAccessComponent(void *Place)
{
    new(Place) UComputerAccessComponent;
}

// ConstructChair: constructs an object of the class over a copy of its defaults. The name is
// invented.
void ConstructChair(void *Place)
{
    new(Place) AEChair;
}

// ConstructGazGrenade: constructs an object of the class over a copy of its defaults. The name is
// invented.
void ConstructGazGrenade(void *Place)
{
    new(Place) AEGazGrenade;
}
