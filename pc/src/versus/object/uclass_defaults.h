// uclass_defaults.h -- the default object of a class, for sources whose functions have it in line
#ifndef VERSUS_OBJECT_UCLASS_DEFAULTS_H
#define VERSUS_OBJECT_UCLASS_DEFAULTS_H

#include "../core/debug_log.h"
#include "uclass.h"

// The assertion is the shipped editor's (0x10e1c9e0).
inline UObject *UClass::GetDefaultObject()
{
    DebugCheck(Defaults.Num());
    return (UObject *)&Defaults(0);
}

inline AActor *UClass::GetDefaultActor() { return (AActor *)GetDefaultObject(); }

#endif // VERSUS_OBJECT_UCLASS_DEFAULTS_H
