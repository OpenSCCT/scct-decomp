// versus_sbase_default_object.h -- the default object of a class, for units on
// versus_sbase_items_layout.h
#ifndef VERSUS_SBASE_DEFAULT_OBJECT_H
#define VERSUS_SBASE_DEFAULT_OBJECT_H

#include "versus_sbase_items_layout.h"

// The default object of a class. Name invented.
// FAKEMATCH: the original is a method of UClass that indexes its member TArray<BYTE> Defaults, of
// which versus_sbase_items_layout.h declares only the first word.
inline UObject *GetDefaultObject(UClass *Class)
{
    return (UObject *)&(*(TArray<BYTE> *)&Class->Defaults)(0);
}

#endif // VERSUS_SBASE_DEFAULT_OBJECT_H
