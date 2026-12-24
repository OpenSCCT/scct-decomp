// engine_class_destructors.cpp -- destructors of engine classes the script natives use, and the functions that construct
// the same classes: a class's vtable, and with it its destructors, comes out where the class is constructed
#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../actor/volumes.h"
#include "../canvas/ucanvas.h"
#include "../input/interactions.h"
#include "../object/class.h"
#include "../object/property.h"
#include "../sound/sound.h"

// UInteractions::~UInteractions
UInteractions::~UInteractions()
{
    ConditionalDestroy();
}

// Constructs a brush over a copy of its defaults (0x95d90). The name is invented.
void ConstructBrush(void *Place)
{
    new(Place) ABrush;
}

// Constructs a controller over a copy of its defaults (0x95ef0). The name is invented.
void ConstructController(void *Place)
{
    new(Place) AController;
}

// Constructs a controller of a player over a copy of its defaults (0x95f70). The name is invented.
void ConstructPlayerController(void *Place)
{
    new(Place) APlayerController;
}

// Constructs an information actor over a copy of its defaults (0x96070). The name is invented.
void ConstructInfo(void *Place)
{
    new(Place) AInfo;
}

// Constructs a zone over a copy of its defaults (0x96130). The name is invented.
void ConstructZoneInfo(void *Place)
{
    new(Place) AZoneInfo;
}

// Constructs an interaction list over a copy of its defaults (0x10b7f0). The name is invented.
void ConstructInteractions(void *Place)
{
    new(Place) UInteractions;
}

// Constructs a canvas over a copy of its defaults (0x149a60). The name is invented.
void ConstructCanvas(void *Place)
{
    new(Place) UCanvas;
}

// Constructs a sound over a copy of its defaults (0x16dc20). The name is invented.
void ConstructSound(void *Place)
{
    new(Place) USound;
}

// Constructs a state over a copy of its defaults (0x3e6400). The name is invented.
void ConstructState(void *Place)
{
    new(Place) UState;
}

// Constructs a boolean property over a copy of its defaults (0x3ec300). The name is invented.
void ConstructBoolProperty(void *Place)
{
    new(Place) UBoolProperty;
}
