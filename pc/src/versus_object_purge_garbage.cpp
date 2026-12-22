// versus_object_purge_garbage.cpp -- destruction of the objects the garbage collector tagged

#include "versus_core_objects.h"

extern UBOOL GNoGarbageCollection_10c97144; // name invented; at 0x10c97144
extern UBOOL GPurgeNativeObjects_10c9714c;  // name invented; at 0x10c9714c

enum { RF_DebugDestroy = 0x80000000 };

// UObject::ConditionalDestroy, inline in retail
inline UBOOL ConditionalDestroy(UObject *Object)
{
    if (Object->Index != INDEX_NONE && !(Object->GetFlags() & RF_Destroyed)) {
        Object->ObjectFlags &= ~RF_DebugDestroy;
        Object->ObjectFlags |= RF_Destroyed;
        Object->Destroy();
        return 1;
    }
    return 0;
}

// UObject::PurgeGarbage
void UObject::PurgeGarbage()
{
    if (GNoGarbageCollection_10c97144)
        return;

    // Finish the unreachable objects, then free those that are not built into the program.
    INT i;
    for (i = 0; i < GObjObjects.Num(); i++) {
        UObject *Object = GObjObjects(i);
        if (Object && (Object->GetFlags() & RF_Unreachable)
            && (!(Object->GetFlags() & RF_Native) || GPurgeNativeObjects_10c9714c))
            ConditionalDestroy(Object);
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
