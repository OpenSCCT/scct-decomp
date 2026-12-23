#ifndef VERSUS_OBJECT_CONSTRUCT_OBJECT_H
#define VERSUS_OBJECT_CONSTRUCT_OBJECT_H

#include "native_class_types.h"

// The native material translation units declare this helper force-inline.
__forceinline UObject *ConstructObject(UClass *Type, UObject *Outer, FName InName, DWORD Flags,
    UObject *Template, FOutputDevice *Error, UObject *SubobjectRoot);

#include "object_factory.h"
#endif
