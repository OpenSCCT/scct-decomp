// ubi_arrays.h -- the engine's array and string classes as the game service uses them
#ifndef VERSUS_UBI_UBI_ARRAYS_H
#define VERSUS_UBI_UBI_ARRAYS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_clear.h"
#include "../core/array_add_item.h"

// Removes every item and keeps the storage. The name is ours.
template<class T> inline void ResetArray(TArray<T> &Array)
{
    for (INT i = 0; i < Array.ArrayNum; i++) {
        T *Item = &Array(i);
        Item->~T();
    }
    Array.ArrayNum = 0;
}

// Destroys the elements it takes out.
template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

#endif
