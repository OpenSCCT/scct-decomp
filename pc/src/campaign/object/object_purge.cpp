// object_purge.cpp -- destroying what garbage collection has not reached, and the shutdown after an error
#include "class.h"
#include "name.h"
#include "object_flags.h"

extern UBOOL GNoGarbageCollection;      // 0x11232810, name invented
extern UBOOL GPurgeNativeObjects;       // 0x11232818, name invented: the program ends, native objects go too
extern UBOOL GErrorShutdownDone;        // 0x113120dc, name invented

void DeleteNameEntry(INT Index);        // 0x3d69b0: FName::DeleteEntry

// UObject::ConditionalDestroy, in line here as well as a function of its own (0x3d7a30): once in the life of an object
// VIEW: part of UObject, to be joined with object.h
inline INT UObject::ConditionalDestroy()
{
    if (Index != -1 && !(GetFlags() & RF_Destroyed)) {
        ClearFlags(RF_DebugDestroy);
        SetFlags(RF_Destroyed);
        Destroy();
        return 1;
    }
    return 0;
}

// UObject::ConditionalShutdownAfterError: once for each object
// VIEW: part of UObject, to be joined with object.h
inline void UObject::ConditionalShutdownAfterError()
{
    if (!(GetFlags() & RF_ErrorShutdown)) {
        SetFlags(RF_ErrorShutdown);
        ShutdownAfterError();
    }
}

// UObject::PurgeGarbage (0x3d7fd0): destroys the objects that are not reached, then frees them and their names
void UObject::PurgeGarbage()
{
    INT i;
    if (GNoGarbageCollection)
        return;
    for (i = 0; i < GObjObjects.Num(); i++)
        if (GObjObjects(i) && (GObjObjects(i)->GetFlags() & RF_Unreachable)
            && (!(GObjObjects(i)->GetFlags() & RF_Native) || GPurgeNativeObjects))
            GObjObjects(i)->ConditionalDestroy();
    for (i = 0; i < GObjObjects.Num(); i++)
        if (GObjObjects(i) && (GObjObjects(i)->GetFlags() & RF_Unreachable)
            && !(GObjObjects(i)->GetFlags() & RF_Native))
            delete GObjObjects(i);
    for (i = 0; i < FName::Names.Num(); i++)
        if (FName::Names(i) && (FName::Names(i)->Flags & RF_Unreachable) && !(FName::Names(i)->Flags & RF_Native))
            DeleteNameEntry(i);
}

// UObject::StaticShutdownAfterError (0x3d7d20): gives every object the chance to put things back, once
void UObject::StaticShutdownAfterError()
{
    if (GObjInitialized && !GErrorShutdownDone) {
        GErrorShutdownDone = 1;
        for (INT i = 0; i < GObjObjects.Num(); i++)
            if (GObjObjects(i))
                GObjObjects(i)->ConditionalShutdownAfterError();
    }
}
