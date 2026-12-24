// hk_stack_array.h -- hkStackArray, an array whose elements come from the stack area of the memory manager
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HK_STACK_ARRAY_H
#define CAMPAIGN_LIB_HAVOK_HK_STACK_ARRAY_H

#include "hk_array.h"

// Cuts a block from the stack area. A full area gets a new one behind it.
inline void* hkAllocateStackBytes(int numBytes)
{
    hkMemory* memory = hkMemoryInstance;
    if (numBytes > memory->m_stack.m_remaining) {
        return memory->allocateStackArea(numBytes);
    }
    char* p = memory->m_stack.m_current;
    memory->m_stack.m_current = p + numBytes;
    memory->m_stack.m_remaining -= numBytes;
    return p;
}
// Gives the newest block back. The first block of an area takes the area with it.
inline void hkDeallocateStackBytes(void* p, int numBytes)
{
    hkMemory* memory = hkMemoryInstance;
    if (numBytes != 0 && (p == memory->m_stack.m_base || memory->m_stack.m_base == 0)) {
        memory->deallocateStackArea(p, numBytes);
    } else {
        memory->m_stack.m_current -= numBytes;
        memory->m_stack.m_remaining += numBytes;
    }
}

// Cuts elements from the stack area, 16 bytes at a time.
template<class T> inline T* hkAllocateStack(int numElements)
{
    int numBytes = (numElements * (int)sizeof(T) + 15) & ~15;
    return static_cast<T*>(hkAllocateStackBytes(numBytes));
}
template<class T> inline void hkDeallocateStack(T* p, int numElements)
{
    int numBytes = (numElements * (int)sizeof(T) + 15) & ~15;
    hkDeallocateStackBytes(p, numBytes);
}

template<class T> class hkStackArray : public hkArray<T> {
public:
    explicit hkStackArray(int numElements)
    {
        T* p = hkAllocateStack<T>(numElements);
        this->m_data = p;
        this->m_capacityAndFlags = numElements | hkArray<T>::NOT_OWNED;
        m_storage = p;
        m_numStorage = numElements;
    }
    ~hkStackArray() { hkDeallocateStack(m_storage, m_numStorage); }

    T* m_storage;
    int m_numStorage;
};

#endif // CAMPAIGN_LIB_HAVOK_HK_STACK_ARRAY_H
