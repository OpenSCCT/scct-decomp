// fake_deactivator.cpp -- the deactivator that never lets a body rest
//
// The class name is in the library's class table. The names of the functions are invented.
#include "spatial_deactivator.h"

// Never true.
hkBool hkFakeRigidBodyDeactivator::isResting(hkEntity* entity)
{
    return false;
}

// Never true.
hkBool hkFakeRigidBodyDeactivator::isRestingLong(hkEntity* entity)
{
    return false;
}

// Makes the object for the class description (createFunc).
static void* createFunc(const void* cinfo)
{
    return new hkFakeRigidBodyDeactivator;
}

// The functions of the class description.
void* (*hkFakeRigidBodyDeactivatorCreate)(const void* cinfo) = createFunc;
