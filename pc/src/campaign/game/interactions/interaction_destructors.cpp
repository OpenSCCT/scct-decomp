// interaction_destructors.cpp -- destructors of the interactions: a class's destructor comes out
// where the class is constructed
#include "../objects/event.h"
#include "charge_interaction.h"
#include "computer_int_hck_coop.h"
#include "computer_interaction.h"
#include "coop_exit_interaction.h"
#include "coop_hack_rope.h"
#include "coop_interact_object.h"
#include "door_interaction.h"
#include "exit_interaction.h"
#include "key_pad_interaction.h"
#include "key_pad_interaction_hanged.h"
#include "objective_interaction.h"
#include "pop_object_interaction.h"
#include "shoulder_charge_interaction.h"
#include "sliding_door_interaction.h"

// Constructvent: constructs an object of the class over a copy of its defaults. The name is
// invented.
void Constructvent(void *Place)
{
    new(Place) AEvent;
}

// ConstructObjectiveInteraction: constructs an object of the class over a copy of its defaults. The
// name is invented.
void ConstructObjectiveInteraction(void *Place)
{
    new(Place) AEObjectiveInteraction;
}

// ConstructCoopHackRope: constructs an object of the class over a copy of its defaults. The name is
// invented.
void ConstructCoopHackRope(void *Place)
{
    new(Place) AECoopHackRope;
}

// ConstructCoopExitInteraction: constructs an object of the class over a copy of its defaults. The
// name is invented.
void ConstructCoopExitInteraction(void *Place)
{
    new(Place) AECoopExitInteraction;
}

// ConstructComputerIntHckCoop: constructs an object of the class over a copy of its defaults. The
// name is invented.
void ConstructComputerIntHckCoop(void *Place)
{
    new(Place) AEComputerIntHckCoop;
}

// ConstructSlidingDoorInteraction: constructs an object of the class over a copy of its defaults.
// The name is invented.
void ConstructSlidingDoorInteraction(void *Place)
{
    new(Place) AESlidingDoorInteraction;
}

// ConstructShoulderChargeInteraction: constructs an object of the class over a copy of its
// defaults. The name is invented.
void ConstructShoulderChargeInteraction(void *Place)
{
    new(Place) AEShoulderChargeInteraction;
}

// ConstructKeyPadInteractionHanged: constructs an object of the class over a copy of its defaults.
// The name is invented.
void ConstructKeyPadInteractionHanged(void *Place)
{
    new(Place) AEKeyPadInteractionHanged;
}
