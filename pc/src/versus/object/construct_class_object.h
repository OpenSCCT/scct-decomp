// construct_class_object.h -- ConstructObject, for sources whose functions have it in line
#ifndef VERSUS_OBJECT_CONSTRUCT_CLASS_OBJECT_H
#define VERSUS_OBJECT_CONSTRUCT_CLASS_OBJECT_H

#include "../core/debug_log.h"
#include "uclass.h"

inline UObject *UObject::StaticConstructObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
    UObject *Template, FOutputDevice *Error, UObject *SubobjectRoot)
{
    UObject *Object = StaticAllocateObject(Class, Outer, Name, Flags, Template, Error, 0, SubobjectRoot);
    if (Object)
        Class->ClassConstructor(Object);
    return Object;
}

// An object of class T, or of a class made from it. Without an Outer it goes into the transient package.
template <class T>
inline T *ConstructObject(UClass *Class, UObject *Outer = (UObject *)-1, FName Name = NAME_None,
                          DWORD Flags = 0, UObject *Template = 0)
{
    DebugCheck(Class->IsChildOf(T::StaticClass()));
    if (Outer == (UObject *)-1)
        Outer = UObject::GetTransientPackage();
    return (T *)UObject::StaticConstructObject(Class, Outer, Name, Flags, Template, GError, 0);
}

#endif // VERSUS_OBJECT_CONSTRUCT_CLASS_OBJECT_H
