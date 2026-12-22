// versus_mgm_heap.h -- the Magma library's allocator and the standard containers built on it
#ifndef VERSUS_MGM_HEAP_H
#define VERSUS_MGM_HEAP_H

#include "versus_build.h"
#include <map>
#include <string>
#include <vector>

// The engine allocation pair at 0x150860 and 0x150880; the second shares its code with
// operator delete. Neither promises not to throw.
void *MagmaMalloc(unsigned int Bytes, const wchar_t *Tag);
void MagmaFree(void *Pointer);

// Invented name for the allocator of the Magma containers.
template <class T>
class MagmaAllocator {
public:
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef T *pointer;
    typedef const T *const_pointer;
    typedef T &reference;
    typedef const T &const_reference;
    typedef T value_type;

    template <class U>
    struct rebind {
        typedef MagmaAllocator<U> other;
    };

    MagmaAllocator() {}
    MagmaAllocator(const MagmaAllocator<T> &) {}
    template <class U>
    MagmaAllocator(const MagmaAllocator<U> &) {}

    pointer address(reference Value) const { return &Value; }
    const_pointer address(const_reference Value) const { return &Value; }
    pointer allocate(size_type Count) { return (pointer)MagmaMalloc(Count * sizeof(T), 0); }
    pointer allocate(size_type Count, const void *) { return allocate(Count); }
    void deallocate(pointer Pointer, size_type) { MagmaFree(Pointer); }
    void construct(pointer Pointer, const T &Value) { new ((void *)Pointer) T(Value); }
    void destroy(pointer Pointer) { Pointer->~T(); }
    size_type max_size() const
    {
        size_type Count = (size_type)(-1) / sizeof(T);
        return 0 < Count ? Count : 1;
    }
};

template <class T, class U>
inline bool operator==(const MagmaAllocator<T> &, const MagmaAllocator<U> &)
{
    return true;
}

template <class T, class U>
inline bool operator!=(const MagmaAllocator<T> &, const MagmaAllocator<U> &)
{
    return false;
}

typedef std::basic_string<char, std::char_traits<char>, MagmaAllocator<char> > MagmaString;

#endif
