// struct_is_child_of.h -- the body of UStruct::IsChildOf, for sources whose functions have it in line
#ifndef VERSUS_OBJECT_STRUCT_IS_CHILD_OF_H
#define VERSUS_OBJECT_STRUCT_IS_CHILD_OF_H

#include "struct.h"

inline UBOOL UStruct::IsChildOf(const UStruct *SomeBase) const
{
    for (const UStruct *Struct = this; Struct; Struct = Struct->GetSuperStruct())
        if (Struct == SomeBase)
            return 1;
    return 0;
}

#endif // VERSUS_OBJECT_STRUCT_IS_CHILD_OF_H
