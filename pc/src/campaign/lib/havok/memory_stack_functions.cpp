// memory_stack_functions.cpp -- functions of the memory manager's stack area that the image has on their own
//
// The names are invented.
#include "hk_stack_array.h"

// VIEW: part of hkMemory, to be joined with havok_base.h.
class hkMemoryStackView : public hkMemory {
public:
    void* allocateStack(int numBytes);
    void deallocateStack(void* p, int numBytes);
};

// 256 bytes, the room for a shape that a collection makes on demand.
struct hkStackBlock {
    char m_data[256];
};

// Cuts a block from the stack area, 16 bytes at a time. A full area gets a new one behind it.
void* hkMemoryStackView::allocateStack(int numBytes)
{
    numBytes = (numBytes + 15) & ~15;
    if (numBytes > m_stack.m_remaining) {
        return allocateStackArea(numBytes);
    }
    char* p = m_stack.m_current;
    m_stack.m_current = p + numBytes;
    m_stack.m_remaining -= numBytes;
    return p;
}

// Gives the newest block back. The first block of an area takes the area with it.
void hkMemoryStackView::deallocateStack(void* p, int numBytes)
{
    numBytes = (numBytes + 15) & ~15;
    if (numBytes != 0 && (p == m_stack.m_base || m_stack.m_base == 0)) {
        deallocateStackArea(p, numBytes);
    } else {
        m_stack.m_current -= numBytes;
        m_stack.m_remaining += numBytes;
    }
}

// The same for a number of large blocks.
template hkStackBlock* hkAllocateStack<hkStackBlock>(int numElements);
template void hkDeallocateStack<hkStackBlock>(hkStackBlock* p, int numElements);
