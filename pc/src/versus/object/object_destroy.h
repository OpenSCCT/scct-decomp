// object_destroy.h -- the body of UObject::ConditionalDestroy (0x15e70)
//
// A header of its own: the link expanded the function at most of its calls, and UObject::~UObject and
// the menu manager call it. A file that includes this one gets the expansion.
#ifndef VERSUS_OBJECT_OBJECT_DESTROY_H
#define VERSUS_OBJECT_OBJECT_DESTROY_H

#include "object.h"

// UObject::ConditionalDestroy -- destroys the object unless that has been done or it was never registered.
inline UBOOL UObject::ConditionalDestroy()
{
    if (Index != -1 && !(ObjectFlags & RF_Destroyed)) {
        ObjectFlags = (ObjectFlags & ~(RF_DebugDestroy | RF_Destroyed)) | RF_Destroyed;
        Destroy();
        return 1;
    }
    return 0;
}

#endif // VERSUS_CORE_UOBJECT_DESTROY_H
