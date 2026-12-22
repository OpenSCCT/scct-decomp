#ifndef VERSUS_MAGMA_LIBRARY_H
#define VERSUS_MAGMA_LIBRARY_H

// What every source of the Magma library starts from: its allocator and its standard containers.
// They allocate through the engine, not through the C++ library DLL, so their members are Magma's
// own copies. The original had this in a precompiled header, which is why the members the C++
// library DLL exports stay calls.

#include "versus_build.h"
#include "unreal_types.h"

// The engine allocation pair at 0x150860 and 0x150880; the second shares its code with operator
// delete. Neither promises not to throw.
void *MagmaMalloc(unsigned int Bytes, const TCHAR *Tag);
void MagmaFree(void *Pointer);

inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

inline void operator delete(void *Pointer)
{
    MagmaFree(Pointer);
}

#include <list>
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
