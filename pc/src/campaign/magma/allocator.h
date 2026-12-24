// allocator.h -- where the Magma library takes its memory from, and the allocator of its containers
//
// The names are invented unless a comment says otherwise.
#ifndef CAMPAIGN_MAGMA_ALLOCATOR_H
#define CAMPAIGN_MAGMA_ALLOCATOR_H

#include <stddef.h>

// The library is built without C++ exceptions. Its containers catch nothing and do nothing where the standard
// ones would throw.
#include <xstddef>
#undef _TRY_BEGIN
#undef _CATCH_ALL
#undef _CATCH_END
#undef _RERAISE
#undef _THROW
#define _TRY_BEGIN {{
#define _CATCH_ALL } if (0) {
#define _CATCH_END }}
#define _RERAISE
#define _THROW(type, text)
#include <string>

namespace magma {

// 0x1dd0b0 and 0x1dd0d0: the engine's allocator. No tag means the tag of the library, L"Magma".
void *Malloc(unsigned int bytes, const wchar_t *tag);
void Free(void *pointer);

// The tag of what the containers allocate.
extern const wchar_t *containerTag;

template <class T>
class Allocator {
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
        typedef Allocator<U> other;
    };

    Allocator() {}
    Allocator(const Allocator<T> &) {}
    template <class U>
    Allocator(const Allocator<U> &) {}

    pointer address(reference value) const { return &value; }
    const_pointer address(const_reference value) const { return &value; }
    pointer allocate(size_type count) { return (pointer)Malloc(count * sizeof(T), containerTag); }
    pointer allocate(size_type count, const void *) { return allocate(count); }
    void deallocate(pointer memory, size_type) { Free(memory); }
    void construct(pointer memory, const T &value) { ::new ((void *)memory) T(value); }
    void destroy(pointer memory) { memory->~T(); }
    size_type max_size() const
    {
        size_type count = (size_type)(-1) / sizeof(T);
        return 0 < count ? count : 1;
    }
};

template <class T, class U>
inline bool operator==(const Allocator<T> &, const Allocator<U> &)
{
    return true;
}

template <class T, class U>
inline bool operator!=(const Allocator<T> &, const Allocator<U> &)
{
    return false;
}

typedef std::basic_string<char, std::char_traits<char>, Allocator<char> > String;
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, Allocator<wchar_t> > WideString;

} // namespace magma

// Every class of the library allocates through its own pair.
#define DECLARE_MAGMA_ALLOCATION \
    static void *operator new(size_t bytes) { return magma::Malloc(bytes, 0); } \
    static void operator delete(void *pointer) { magma::Free(pointer); }

#endif // CAMPAIGN_MAGMA_ALLOCATOR_H
