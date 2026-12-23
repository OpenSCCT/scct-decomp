// allocator.h -- the allocator of the Magma library's containers and its two strings
#ifndef VERSUS_MAGMA_INTERFACE_ALLOCATOR_H
#define VERSUS_MAGMA_INTERFACE_ALLOCATOR_H

#include <string>

// It allocates through the operator new of the source that uses it: magma/magma_allocator.h has the
// library's own, magma/interface/interface_text.h the one of the engine's Magma sources.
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
    pointer allocate(size_type Count) { return (pointer)operator new(Count * sizeof(T)); }
    pointer allocate(size_type Count, const void *) { return allocate(Count); }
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
