// actor_lifetime.cpp -- destructors of the SBase classes that own arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. The unwind code reaches the array destructors through link-time conventions.
#include "../classes/sbase_array_owners.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// ASMission::~ASMission
ASMission::~ASMission()
{
    ConditionalDestroy();
}

// ASBasePawn::~ASBasePawn
ASBasePawn::~ASBasePawn()
{
    ConditionalDestroy();
}

// ASProjMarqueurSpy::~ASProjMarqueurSpy
ASProjMarqueurSpy::~ASProjMarqueurSpy()
{
    ConditionalDestroy();
}

// ASTriggerLight::~ASTriggerLight
ASTriggerLight::~ASTriggerLight()
{
    ConditionalDestroy();
}

// ASVolumetricSensor::~ASVolumetricSensor
ASVolumetricSensor::~ASVolumetricSensor()
{
    ConditionalDestroy();
}

// USXBoxLiveRef::~USXBoxLiveRef
USXBoxLiveRef::~USXBoxLiveRef()
{
    ConditionalDestroy();
}

// ASLift::~ASLift
ASLift::~ASLift()
{
    ConditionalDestroy();
}

// ASGamePlayObject::~ASGamePlayObject
ASGamePlayObject::~ASGamePlayObject()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the units.
void Driver_SBaseArrayOwners(ASMission *Mission, ASBasePawn *Pawn, ASProjMarqueurSpy *Marker,
                             ASTriggerLight *Light, ASVolumetricSensor *Sensor,
                             USXBoxLiveRef *Live, ASLift *Lift, ASGamePlayObject *Object)
{
    Mission->ASMission::~ASMission();
    Pawn->ASBasePawn::~ASBasePawn();
    Marker->ASProjMarqueurSpy::~ASProjMarqueurSpy();
    Light->ASTriggerLight::~ASTriggerLight();
    Sensor->ASVolumetricSensor::~ASVolumetricSensor();
    Live->USXBoxLiveRef::~USXBoxLiveRef();
    Lift->ASLift::~ASLift();
    Object->ASGamePlayObject::~ASGamePlayObject();
}
