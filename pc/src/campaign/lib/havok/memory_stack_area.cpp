// memory_stack_area.cpp -- the stack of short-lived blocks, and how an array grows
//
// All names in this file are invented.
#include "havok_base.h"
#include "hk_array.h"
#include "hk_math.h"
#include "text_string.h"

// Virtual function 9: keeps the present stack area in a new one of at least 4096 bytes and cuts the block from that.
void* hkMemory::allocateStackArea(int numBytes)
{
    int size = hkMax(numBytes, 0x1000);
    StackArea* saved = (StackArea*)hkMemoryInstance->allocateChunk(size + sizeof(StackArea), HK_USE_ARRAY);
    *saved = m_stack;
    char* base = (char*)(saved + 1);
    m_stack.m_base = base;
    m_stack.m_current = base + numBytes;
    m_stack.m_remaining = size - numBytes;
    m_stack.m_previous = saved;
    return base;
}

// Doubles the room of an array. An empty array gets room for one element.
void hkArrayFunctions::reserveMore(void* array, int elementSize)
{
    hkArray<char>* a = static_cast<hkArray<char>*>(array);
    int capacity = a->m_size ? 2 * a->m_size : 1;
    char* data = static_cast<char*>(hkMemoryInstance->allocateChunk(capacity * elementSize, HK_USE_ARRAY));
    hkString::copyMemory(data, a->m_data, a->m_size * elementSize);
    if ((a->m_capacityAndFlags & hkArray<char>::NOT_OWNED) == 0) {
        hkMemoryInstance->deallocateChunk(a->m_data, a->getCapacity() * elementSize, HK_USE_ARRAY);
    }
    a->m_data = data;
    a->m_capacityAndFlags = capacity;
}

// Retail has the constructors of both classes as functions of their own. These two make the compiler write them.
#pragma inline_depth(0)

class hkPlainMemory : public hkMemory {
public:
    hkPlainMemory();
};

hkPlainMemory::hkPlainMemory()
{
}

void hkClearStackArea(hkMemory::StackArea* area)
{
    new (area) hkMemory::StackArea;
}
