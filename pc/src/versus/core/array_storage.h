// array_storage.h -- storage shared by Versus dynamic arrays
#ifndef VERSUS_CORE_ARRAY_STORAGE_H
#define VERSUS_CORE_ARRAY_STORAGE_H

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data)
        {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Realloc(INT ElementSize);                      // RVA 0x4600
    INT AddZeroed(INT ElementSize, INT Count);
    INT Add(INT Count, INT ElementSize);                // RVA 0x44e0
    void Empty(INT ElementSize, INT Slack);             // RVA 0x4550
    void Remove(INT Index, INT Count, INT ElementSize); // RVA 0x119c0
};

#endif
