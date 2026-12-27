// simple_array_remove.h -- the body of FSArray::Remove, for sources whose functions have it in line
#ifndef VERSUS_CORE_SIMPLE_ARRAY_REMOVE_H
#define VERSUS_CORE_SIMPLE_ARRAY_REMOVE_H

#include "simple_array.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned int Count);

// The name is invented.
inline void MoveMemory(void *Dest, const void *Src, INT Count) { memmove(Dest, Src, Count); }

inline void FSArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        MoveMemory((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                   (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if (ArrayNum == 0) {
            GMalloc->Free(Data);
            Data = 0;
        } else {
            Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, L"FSArray");
        }
    }
}

#endif // VERSUS_CORE_SIMPLE_ARRAY_REMOVE_H
