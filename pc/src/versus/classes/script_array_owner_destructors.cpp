// script_array_owner_destructors.cpp -- destructors of script classes that own arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Their unwind code reaches each array through the member type's own destructor.
#include "script_array_owners.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// AEmitter::~AEmitter
AEmitter::~AEmitter()
{
    ConditionalDestroy();
}

// USparkEmitter::~USparkEmitter
USparkEmitter::~USparkEmitter()
{
    ConditionalDestroy();
}

// UTrailEmitter::~UTrailEmitter
UTrailEmitter::~UTrailEmitter()
{
    ConditionalDestroy();
}

// UBeamEmitter::~UBeamEmitter
UBeamEmitter::~UBeamEmitter()
{
    ConditionalDestroy();
}

// AMover::~AMover
AMover::~AMover()
{
    ConditionalDestroy();
}

// AESoftBodyActor::~AESoftBodyActor
AESoftBodyActor::~AESoftBodyActor()
{
    ConditionalDestroy();
}

// AMotionTrackingVision::~AMotionTrackingVision
AMotionTrackingVision::~AMotionTrackingVision()
{
    ConditionalDestroy();
}

// UMaterialSequence::~UMaterialSequence
UMaterialSequence::~UMaterialSequence()
{
    ConditionalDestroy();
}

// UMaterialSwitch::~UMaterialSwitch
UMaterialSwitch::~UMaterialSwitch()
{
    ConditionalDestroy();
}

// UGUIMultiComponent::~UGUIMultiComponent
UGUIMultiComponent::~UGUIMultiComponent()
{
    ConditionalDestroy();
}

// USMapSettings::~USMapSettings
USMapSettings::~USMapSettings()
{
    ConditionalDestroy();
}
