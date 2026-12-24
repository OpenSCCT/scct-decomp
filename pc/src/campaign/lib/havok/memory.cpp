// memory.cpp -- the memory manager of the Havok library
#include "havok_base.h"
#include "singleton.h"

// Constructor of the memory manager. The name is invented.
hkMemory::hkMemory() : m_referenceCount(1)
{
    m_stack.m_current = 0;
    m_stack.m_remaining = 0;
    m_stack.m_previous = 0;
    m_stack.m_base = (char*)-1;
}

// Sets the area from which short-lived blocks are cut. The name is invented.
void hkMemory::setStackArea(void* area, int numBytes)
{
    m_stack.m_current = (char*)area;
    m_stack.m_remaining = numBytes;
}

// Gives up one reference and deletes the manager with the last one. Named after the texts of the error handler.
void hkMemory::removeReference()
{
    if (--m_referenceCount == 0) {
        delete this;
    }
}

// Puts another memory manager in place of the one in use. The name is invented.
void hkMemory::replaceInstance(hkMemory* memory)
{
    if (hkMemoryInstance) {
        hkMemoryInstance->removeReference();
    }
    hkMemoryInstance = memory;
}

// Virtual function 10: frees the newest stack area and returns to the one before it. The name is invented.
void hkMemory::deallocateStackArea(void* p, int numBytes)
{
    StackArea* saved = (StackArea*)m_stack.m_base - 1;
    int size = m_stack.m_remaining + numBytes + sizeof(StackArea);
    m_stack = *saved;
    hkMemoryInstance->deallocateChunk(saved, size, HK_USE_ARRAY);
}

// Takes a block whose size the caller remembers. The name is invented.
void* hkAllocateChunk(int numBytes, int use)
{
    return hkMemoryInstance->allocateChunk(numBytes, use);
}

// Adds an entry to the list of single objects. The name is invented.
hkSingletonNode::hkSingletonNode(CreateFunction create, hkCountedObject** instance)
    : m_create(create), m_instance(instance)
{
    m_next = hkSingletonList;
    hkSingletonList = this;
}

// Takes a block that remembers its own size. The name is invented.
void* hkAllocate(int numBytes, int use)
{
    return hkMemoryInstance->allocate(numBytes, use);
}
