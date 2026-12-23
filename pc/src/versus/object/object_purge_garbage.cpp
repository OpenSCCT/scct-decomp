// object_purge_garbage.cpp -- destruction of the objects the garbage collector tagged

#include "objects.h"
#include "../classes/object_globals.h"
#include "object_flags.h"
#include "object_destroy.h"


// UObject::PurgeGarbage
void UObject::PurgeGarbage()
{
    if (GNoGarbageCollection)
        return;

    // Finish the unreachable objects, then free those that are not built into the program.
    INT i;
    for (i = 0; i < GObjObjects.Num(); i++) {
        UObject *Object = GObjObjects(i);
        if (Object && (Object->GetFlags() & RF_Unreachable)
            && (!(Object->GetFlags() & RF_Native) || GPurgeNativeObjects))
            Object->ConditionalDestroy();
    }
    for (i = 0; i < GObjObjects.Num(); i++)
        if (GObjObjects(i) && (GObjObjects(i)->GetFlags() & RF_Unreachable)
            && !(GObjObjects(i)->GetFlags() & RF_Native))
            delete GObjObjects(i);
}

// Scaffolding for the link, not part of the unit.
void Driver_1da60()
{
    UObject::PurgeGarbage();
}
