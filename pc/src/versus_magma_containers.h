#ifndef VERSUS_MAGMA_CONTAINERS_H
#define VERSUS_MAGMA_CONTAINERS_H

// The Magma library's standard containers: they allocate through the engine's operator new
// and delete, not through the C++ library DLL, so their members are Magma's own copies.

#include "versus_mgm_allocator.h"
#include <string>
#include <vector>
#include <map>

// MagmaAllocator: invented name for the allocator of the Magma containers.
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
    pointer allocate(size_type Count, const void *) { return (pointer)operator new(Count * sizeof(T)); }
    pointer allocate(size_type Count) { return (pointer)operator new(Count * sizeof(T)); }
    void deallocate(pointer Pointer, size_type) { operator delete(Pointer); }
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
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >
    MagmaWideString;

#endif
