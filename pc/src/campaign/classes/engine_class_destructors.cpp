// engine_class_destructors.cpp -- destructors of engine classes the script natives use
#include "../object/object.h"
#include "../core/containers.h"
#include "../object/class.h"
#include "../object/property.h"
#include "../actor/actor.h"
#include "../actor/pawn.h"
#include "../actor/level_info.h"
#include "../engine/engine_native_classes.h"
#include "../input/interaction.h"
#include "../canvas/canvas.h"

// UInteractions::~UInteractions
UInteractions::~UInteractions()
{
    ConditionalDestroy();
}

// UCanvas::~UCanvas
UCanvas::~UCanvas()
{
    ConditionalDestroy();
}

// UState::~UState
UState::~UState()
{
    ConditionalDestroy();
}

// UBoolProperty::~UBoolProperty
UBoolProperty::~UBoolProperty()
{
    ConditionalDestroy();
}

// AController::~AController
AController::~AController()
{
    ConditionalDestroy();
}

// AInfo::~AInfo
AInfo::~AInfo()
{
    ConditionalDestroy();
}

// USound::~USound
USound::~USound()
{
    ConditionalDestroy();
}

// ABrush::~ABrush
ABrush::~ABrush()
{
    ConditionalDestroy();
}
