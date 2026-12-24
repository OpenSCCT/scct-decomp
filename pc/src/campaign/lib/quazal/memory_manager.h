// memory_manager.h -- the heap of the Quazal Net-Z library, from MemoryManager.cpp
#ifndef CAMPAIGN_QUAZAL_MEMORY_MANAGER_H
#define CAMPAIGN_QUAZAL_MEMORY_MANAGER_H

#include <stddef.h>
#include <new>

namespace Quazal {

// What a block holds. Every call passes one of these; the names are invented.
enum AllocationKind {
    ALLOC_BUFFER = 1,
    ALLOC_OBJECT = 3,
    ALLOC_OBJECT_ARRAY = 4,
    ALLOC_CONTAINER_NODE = 7,
    ALLOC_SYNCHRONIZATION = 8,
    ALLOC_ARRAY = 9,
    ALLOC_THREAD_VARIABLE = 10
};

class MemoryManager {
public:
    static MemoryManager *GetDefault();                                                     // 0x48b460
    static void *Allocate(MemoryManager *manager, size_t size, const wchar_t *file, unsigned int line,
                          AllocationKind kind);                                             // 0x48b4e0
    static void Release(MemoryManager *manager, void *block, AllocationKind kind);          // 0x48b550
};

// A block of the default manager, with the place in the source that asks for it. The name is invented.
inline void *AllocateBlock(size_t size, const wchar_t *file, unsigned int line, AllocationKind kind)
{
    return MemoryManager::Allocate(MemoryManager::GetDefault(), size, file, line, kind);
}

// An array with its length in front of the first element. The name is invented.
template<class T> inline T *AllocateArray(size_t count, const wchar_t *file, unsigned int line)
{
    size_t *block = (size_t *)AllocateBlock(count * sizeof(T) + sizeof(size_t), file, line, ALLOC_ARRAY);
    T *elements = (T *)(block + 1);
    *block = count;
    for (size_t i = 0; i < count; i++) {
        new ((void *)(elements + i)) T;
    }
    return elements;
}

// Gives an array of AllocateArray back. The name is invented.
template<class T> inline void ReleaseArray(T *elements)
{
    size_t *block = (size_t *)elements - 1;
    size_t count = *block;
    for (size_t i = 0; i < count; i++) {
        elements[i].~T();
    }
    MemoryManager::Release(MemoryManager::GetDefault(), block, ALLOC_ARRAY);
}

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_MEMORY_MANAGER_H
