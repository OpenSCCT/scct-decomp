// mem_allocator.h -- the allocator that puts the standard containers of the Quazal Net-Z library on its own heap
#ifndef CAMPAIGN_QUAZAL_MEM_ALLOCATOR_H
#define CAMPAIGN_QUAZAL_MEM_ALLOCATOR_H

#include "memory_manager.h"

namespace Quazal {

// Takes every block from the default manager under the file name "Unknown" and the line 0. The name is invented.
template<class T> class MemAllocator {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;
    template<class U> struct rebind {
        typedef MemAllocator<U> other;
    };

    MemAllocator() {}
    MemAllocator(const MemAllocator<T> &) {}
    template<class U> MemAllocator(const MemAllocator<U> &) {}

    pointer address(reference element) const { return &element; }
    const_pointer address(const_reference element) const { return &element; }

    pointer allocate(size_type count, const void * = 0)
    {
        return (pointer)AllocateBlock(count * sizeof(T), L"Unknown", 0, ALLOC_CONTAINER_NODE);
    }

    void deallocate(pointer elements, size_type)
    {
        MemoryManager::Release(MemoryManager::GetDefault(), elements, ALLOC_CONTAINER_NODE);
    }

    void construct(pointer element, const T &value) { new ((void *)element) T(value); }
    void destroy(pointer element) { element->~T(); }
    size_type max_size() const { return (size_type)-1 / sizeof(T); }
};

template<class T, class U> inline bool operator==(const MemAllocator<T> &, const MemAllocator<U> &)
{
    return true;
}

template<class T, class U> inline bool operator!=(const MemAllocator<T> &, const MemAllocator<U> &)
{
    return false;
}

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_MEM_ALLOCATOR_H
