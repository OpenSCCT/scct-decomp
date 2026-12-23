// live_service_text.h -- the array and string classes as the ladder natives use them
//
// The shared headers skip their own copies once VERSUS_ARRAYS_H is defined: this one adds the
// text constructors and the destructor of an array of structures. Include it first.
#ifndef VERSUS_SERVICE_LIVE_SERVICE_TEXT_H
#define VERSUS_SERVICE_LIVE_SERVICE_TEXT_H

#include "../../unreal_types.h"
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

#define VERSUS_ARRAYS_H

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

#endif // VERSUS_LIVE_SERVICE_TEXT_H
