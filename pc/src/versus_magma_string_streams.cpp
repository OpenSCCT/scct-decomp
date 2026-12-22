// versus_magma_string_streams.cpp -- the standard string streams over the Magma allocator
//
// The library's own class templates, instantiated for the allocator that works through the
// engine's memory interface.
#include "versus_build.h"
#include "versus_malloc.h"
#include <sstream>

extern const TCHAR GMagmaAllocTag[];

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

    pointer allocate(size_type Count, const void *)
    {
        return (pointer)GMalloc->Malloc(Count * sizeof(T), GMagmaAllocTag);
    }
    pointer allocate(size_type Count) { return (pointer)GMalloc->Malloc(Count * sizeof(T), GMagmaAllocTag); }
    void deallocate(pointer Pointer, size_type) { GMalloc->Free(Pointer); }
    void construct(pointer Pointer, const T &Value) { new ((void *)Pointer) T(Value); }
    void destroy(pointer Pointer) { Pointer->~T(); }
    size_type max_size() const
    {
        size_type Count = (size_type)(-1) / sizeof(T);
        return 0 < Count ? Count : 1;
    }
};

typedef std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >
    MagmaStringStream;

template class std::basic_stringbuf<char, std::char_traits<char>, MagmaAllocator<char> >;
template class std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >;
