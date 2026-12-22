// versus_magma_text.h -- standard strings and string streams over the Magma allocator
#ifndef VERSUS_MAGMA_TEXT_H
#define VERSUS_MAGMA_TEXT_H

#include "versus_malloc.h"
#include <sstream>

extern const TCHAR GMagmaAllocTag[];

inline void __cdecl operator delete(void *Ptr) { GMalloc->Free(Ptr); }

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

template <class T, class U>
inline bool operator==(const MagmaAllocator<T> &, const MagmaAllocator<U> &)
{
    return true;
}

typedef std::basic_string<char, std::char_traits<char>, MagmaAllocator<char> > MagmaString;
typedef std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >
    MagmaStringStream;

#endif
