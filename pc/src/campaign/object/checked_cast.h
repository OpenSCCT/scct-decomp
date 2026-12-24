// checked_cast.h -- the cast of an object whose class the caller is sure of
#ifndef CAMPAIGN_OBJECT_CHECKED_CAST_H
#define CAMPAIGN_OBJECT_CHECKED_CAST_H

#include "class.h"

// CastChecked: the object as a T. This build still asks for the class and does nothing with the answer.
template<class T> inline T *CastChecked(UObject *Src)
{
    if (Src)
        Src->IsA(T::StaticClass());
    return (T *)Src;
}

#endif // CAMPAIGN_OBJECT_CHECKED_CAST_H
