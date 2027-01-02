// conditional_destroy.h -- two functions of UObject that the files of the object system see in line
//
// VIEW: part of UObject, to be joined with object.h. Both exist as functions of their own as well, which is what the
// other folders call.
#ifndef CAMPAIGN_OBJECT_CONDITIONAL_DESTROY_H
#define CAMPAIGN_OBJECT_CONDITIONAL_DESTROY_H

#include "class.h"
#include "object_flags.h"

// UObject::UObject (0x3d7930): sets no member
inline UObject::UObject() {}

// UObject::ConditionalDestroy (0x3d7a30): once in the life of an object
__forceinline INT UObject::ConditionalDestroy()
{
    if (Index != -1 && !(GetFlags() & RF_Destroyed)) {
        ClearFlags(RF_DebugDestroy);
        SetFlags(RF_Destroyed);
        Destroy();
        return 1;
    }
    return 0;
}

#endif // CAMPAIGN_OBJECT_CONDITIONAL_DESTROY_H
