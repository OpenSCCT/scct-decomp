// versus_stlport_memory.h -- the allocation and copying helpers the ubi.com library's
// STLport containers are built on

#ifndef VERSUS_STLPORT_MEMORY_H
#define VERSUS_STLPORT_MEMORY_H

typedef unsigned int size_t;
typedef int ptrdiff_t;

extern "C" void* __cdecl memmove( void* Target, const void* Source, size_t Size );

inline void* operator new( size_t, void* Where )
{
    return Where;
}

// The library's allocation functions. Both are recorded by address elsewhere.
void* __stdcall UbiAllocate( size_t Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

// The namespace is the one the type information of the image names. The containers are
// written after STLport 4.5; only the members this program instantiates are declared.
namespace _STL {
    struct true_type {};
    struct false_type {};
    struct random_access_iterator_tag {};

    // both_pointers: whether two iterator types are plain pointers.
    template <class I, class O>
    struct both_pointers {
        static false_type answer()
        {
            return false_type();
        }
    };

    // trivial_answer: tells whether memmove can move an element type; here it always can.
    template <class T>
    inline true_type trivial_answer( T* )
    {
        return true_type();
    }

    template <class T>
    inline const T& max( const T& A, const T& B )
    {
        return A < B ? B : A;
    }

    // allocator: the stateless allocator of every container.
    template <class T>
    class allocator {
    public:
        allocator() throw()
        {
        }

        allocator( const allocator<T>& ) throw()
        {
        }

        ~allocator() throw()
        {
        }

        T* allocate( size_t Count, const void* = 0 )
        {
            return (T*)UbiAllocate( Count * sizeof( T ) );
        }

        void deallocate( T* Memory, size_t )
        {
            UbiRelease( Memory );
        }
    };

    // rebind_allocator: the same allocator, for another type.
    template <class T1, class T2>
    inline const allocator<T2>& rebind_allocator( const allocator<T1>& Allocator, const T2* )
    {
        return (const allocator<T2>&)Allocator;
    }

    template <class T1, class T2>
    inline allocator<T2>& rebind_allocator( allocator<T1>& Allocator, const T2* )
    {
        return (allocator<T2>&)Allocator;
    }

    // alloc_proxy: a value stored together with the allocator that owns it.
    template <class V, class T, class A>
    class alloc_proxy : public A {
    public:
        alloc_proxy( const A& InAllocator, V InData )
            : A( InAllocator )
            , Data( InData )
        {
        }

        T* allocate( size_t Count )
        {
            return rebind_allocator( *this, (T*)0 ).allocate( Count, 0 );
        }

        void deallocate( T* Memory, size_t Count )
        {
            rebind_allocator( *this, (T*)0 ).deallocate( Memory, Count );
        }

        V Data;
    };

    template <class T1, class T2>
    inline void construct( T1* Where, const T2& Value )
    {
        new ( Where ) T1( Value );
    }

    template <class T>
    inline void destroy( T* Where )
    {
        Where->~T();
    }

    // copy_trivial and copy_backward_trivial: ranges whose elements memmove can move.
    template <class T>
    inline T* copy( T* First, T* Last, T* Result )
    {
        return Last == First
            ? Result
            : (T*)( (char*)memmove( Result, First, (char*)Last - (char*)First )
                    + ( (char*)Last - (char*)First ) );
    }

    inline void* copy_trivial_backward( const void* First, const void* Last, void* Result )
    {
        const ptrdiff_t Size = (const char*)Last - (const char*)First;

        return Size > 0 ? memmove( (char*)Result - Size, First, Size ) : Result;
    }

    template <class T>
    inline T* copy_backward( T* First, T* Last, T* Result )
    {
        return (T*)copy_trivial_backward( First, Last, Result );
    }
}

#endif
