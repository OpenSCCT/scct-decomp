#ifndef VERSUS_OBJECT_NATIVE_CLASS_INIT_H
#define VERSUS_OBJECT_NATIVE_CLASS_INIT_H

#if !defined(VERSUS_GAME_PAWN_PAWN_ACTION_EVENTS_H)
#include "native_class_types.h"
#endif

inline UBOOL UObject::IsA(UClass *Base) const
{
    for (UClass *Type = Class; Type; Type = static_cast<UClass *>(Type->SuperField))
        if (Type == Base)
            return 1;
    return Base == 0;
}

#endif
