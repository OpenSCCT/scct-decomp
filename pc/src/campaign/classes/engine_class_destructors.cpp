// engine_class_destructors.cpp -- destructors of engine classes the script natives use
#include "../object/object_partial.h"
#include "../core/containers_partial.h"
#include "../object/class_partial.h"
#include "../object/property_partial.h"
#include "../actor/actor_partial.h"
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
