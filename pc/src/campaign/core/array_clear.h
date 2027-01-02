// array_clear.h -- ends all elements of an array and keeps its memory
#ifndef CAMPAIGN_CORE_ARRAY_CLEAR_H
#define CAMPAIGN_CORE_ARRAY_CLEAR_H

#include "containers.h"

// VIEW: part of TArray, to be joined with TArray::Reset in containers.h. The name is invented. The count is reached
// through a reference: retail orders the loads around it that way.
template<class T> inline void ClearArray(TArray<T> &Array)
{
    INT &Count = Array.ArrayNum;
    for (INT i = 0; i < Count; i++)
        (&Array(i))->~T();
    Count = 0;
}

#endif // CAMPAIGN_CORE_ARRAY_CLEAR_H
