// stlport_memory.h -- the allocators, type answers and copying functions STLport's
// containers are built on
//
// The ubi.com library is built with STLport. Its type information names the namespace _STL, the
// containers with their base classes, and the allocator ExtAlloc::Allocator. Everything else
// here is written after STLport 4.5, with its names for the templates and their members; only what
// this program uses is declared. The names of parameters and local variables are invented.

#ifndef CAMPAIGN_LIB_STLPORT_STLPORT_MEMORY_H
#define CAMPAIGN_LIB_STLPORT_STLPORT_MEMORY_H

#include <stddef.h>
#include <string.h>

#include "node_alloc.h"
#include "../../ubi/allocation.h"

// The match of the placement new in lib/stlport/node_alloc.h.
inline void __cdecl operator delete( void*, void* )
{
}

namespace ExtAlloc {
    // Allocator: sends a container to the library's own allocation functions.
    template <class T>
    class Allocator {
    public:
        typedef T value_type;

        Allocator()
        {
        }

        Allocator( const Allocator<T>& )
        {
        }

        ~Allocator()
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
}

namespace _STL {
    // ---- iterator categories

    struct input_iterator_tag {
    };

    struct forward_iterator_tag : public input_iterator_tag {
    };

    struct bidirectional_iterator_tag : public forward_iterator_tag {
    };

    struct random_access_iterator_tag : public bidirectional_iterator_tag {
    };

    template <class T>
    inline random_access_iterator_tag __cdecl iterator_category( const T* )
    {
        return random_access_iterator_tag();
    }

    template <class T>
    inline T* __cdecl value_type( const T* )
    {
        return (T*)0;
    }

    template <class T>
    inline ptrdiff_t* __cdecl distance_type( const T* )
    {
        return (ptrdiff_t*)0;
    }

    // distance: how many steps lead from one iterator to another, given back or added to a count.
    template <class I>
    inline ptrdiff_t __cdecl __distance(
        const I& First, const I& Last, const input_iterator_tag& )
    {
        ptrdiff_t Count = 0;
        I Current( First );

        while ( Current != Last ) {
            ++Current;
            ++Count;
        }
        return Count;
    }

    template <class I>
    inline ptrdiff_t __cdecl __distance(
        const I& First, const I& Last, const random_access_iterator_tag& )
    {
        return Last - First;
    }

    template <class I>
    inline ptrdiff_t __cdecl distance( const I& First, const I& Last )
    {
        return __distance( First, Last, iterator_category( First ) );
    }

    template <class I, class D>
    inline void __cdecl __distance(
        const I& First, const I& Last, D& Count, const random_access_iterator_tag& )
    {
        Count += Last - First;
    }

    template <class I, class D>
    inline void __cdecl distance( const I& First, const I& Last, D& Count )
    {
        __distance( First, Last, Count, iterator_category( First ) );
    }

    // ---- answers about types

    struct __true_type {
    };

    struct __false_type {
    };

    char __cdecl _Is_pointer( const volatile void* );
    short __cdecl _Is_pointer( ... );

    // _IsPtr: whether a type is a pointer.
    template <class T>
    struct _IsPtr {
        static T& __cdecl _Make();

        enum { _Ret = sizeof( _Is_pointer( _Make() ) ) == sizeof( char ) };
    };

    // __type_traits: whether values of a type need no constructor, assignment or destructor code.
    // The numbers and the pointers are such types.
    template <int Pointer>
    struct __type_traits_aux {
        typedef __false_type is_POD_type;
    };

    template <>
    struct __type_traits_aux<1> {
        typedef __true_type is_POD_type;
    };

    template <class T>
    struct __type_traits {
        enum { _Is = _IsPtr<T>::_Ret };
        typedef typename __type_traits_aux<_Is>::is_POD_type is_POD_type;
    };

    template <>
    struct __type_traits<char> {
        typedef __true_type is_POD_type;
    };

    template <>
    struct __type_traits<unsigned char> {
        typedef __true_type is_POD_type;
    };

    template <>
    struct __type_traits<unsigned short> {
        typedef __true_type is_POD_type;
    };

    template <class T>
    struct _Is_PODType {
        typedef typename __type_traits<T>::is_POD_type _Type;

        static _Type __cdecl _Ret()
        {
            return _Type();
        }
    };

    template <class T>
    inline _Is_PODType<T> _Is_POD( T* )
    {
        return _Is_PODType<T>();
    }

    // _BothPtrType: whether two iterators are plain pointers.
    template <class I, class O>
    struct _BothPtrType {
        enum { _Is = _IsPtr<I>::_Ret && _IsPtr<O>::_Ret };
        typedef typename __type_traits_aux<_Is>::is_POD_type _Type;

        static _Type __cdecl _Answer()
        {
            return _Type();
        }
    };

    // _OKToMemCpyType: whether memmove can copy values of one type to another. guess: the program
    // returns it through a pointer, so it is no plain structure; a base makes it so.
    template <class T1, class T2>
    struct _OKToMemCpyType : public __type_traits<T1> {
        typedef typename __type_traits<T1>::is_POD_type _Type;

        static _Type __cdecl _Ret()
        {
            return _Type();
        }
    };

    template <>
    struct _OKToMemCpyType<char, unsigned char> {
        static __false_type __cdecl _Ret()
        {
            return __false_type();
        }
    };

    template <class T1, class T2>
    inline _OKToMemCpyType<T1, T2> _OKToMemCpy( T1*, T2* )
    {
        return _OKToMemCpyType<T1, T2>();
    }

    // _Is_integer: tells a count and a value from a range of iterators.
    template <class T>
    struct _Is_integer {
        typedef __false_type _Integral;
    };

    // ---- small functions

    template <class T>
    inline void swap( T& First, T& Second )
    {
        T Saved = First;

        First = Second;
        Second = Saved;
    }

    template <class T>
    inline const T& max( const T& First, const T& Second )
    {
        return First < Second ? Second : First;
    }

    template <class T>
    inline const T& min( const T& First, const T& Second )
    {
        return Second < First ? Second : First;
    }

    // ---- construction and destruction in place

    template <class T1, class T2>
    inline void _Construct( T1* Where, const T2& Value )
    {
        new ( Where ) T1( Value );
    }

    template <class T>
    inline void _Destroy( T* Where )
    {
        Where->~T();
    }

    template <class I>
    inline void __destroy_aux( I First, I Last, const __false_type& )
    {
        while ( First != Last ) {
            _Destroy( &*First );
            ++First;
        }
    }

    template <class I>
    inline void __destroy_aux( I, I, const __true_type& )
    {
    }

    template <class I, class T>
    inline void __destroy( I First, I Last, T* )
    {
        typedef typename __type_traits<T>::is_POD_type _Trivial_destructor;

        __destroy_aux( First, Last, _Trivial_destructor() );
    }

    // _Destroy: takes down the elements of a range; characters need no work.
    template <class I>
    inline void _Destroy( I First, I Last )
    {
        __destroy( First, Last, value_type( First ) );
    }

    inline void _Destroy( char*, char* )
    {
    }

    // ---- copy and copy_backward

    // __copy_trivial: moves bytes and gives back the end of the copy.
    inline void* __copy_trivial( const void* First, const void* Last, void* Result )
    {
        return Last == First
            ? Result
            : (char*)memmove( Result, First, (const char*)Last - (const char*)First )
                + ( (const char*)Last - (const char*)First );
    }

    inline void* __copy_trivial_backward( const void* First, const void* Last, void* Result )
    {
        const ptrdiff_t Size = (const char*)Last - (const char*)First;

        return Size > 0 ? memmove( (char*)Result - Size, First, Size ) : Result;
    }

    template <class I, class O, class D>
    inline O __copy( I First, I Last, O Result, const random_access_iterator_tag&, D* )
    {
        for ( D Count = Last - First; Count > 0; --Count ) {
            *Result = *First;
            ++First;
            ++Result;
        }
        return Result;
    }

    template <class I, class O>
    inline O __copy_ptrs( I First, I Last, O Result, const __true_type& )
    {
        return (O)__copy_trivial( First, Last, Result );
    }

    template <class I, class O>
    inline O __copy_ptrs( I First, I Last, O Result, const __false_type& )
    {
        return __copy( First, Last, Result, iterator_category( First ), distance_type( First ) );
    }

    template <class I, class O>
    inline O __copy_aux( I First, I Last, O Result, const __true_type& )
    {
        return __copy_ptrs( First, Last, Result,
            _OKToMemCpy( value_type( First ), value_type( Result ) )._Ret() );
    }

    template <class I, class O>
    inline O __copy_aux( I First, I Last, O Result, const __false_type& )
    {
        return __copy( First, Last, Result, iterator_category( First ), distance_type( First ) );
    }

    template <class I, class O>
    inline O copy( I First, I Last, O Result )
    {
        return __copy_aux( First, Last, Result, _BothPtrType<I, O>::_Answer() );
    }

    template <class I, class O, class D>
    inline O __copy_backward( I First, I Last, O Result, const random_access_iterator_tag&, D* )
    {
        for ( D Count = Last - First; Count > 0; --Count ) {
            *--Result = *--Last;
        }
        return Result;
    }

    template <class I, class O>
    inline O __copy_backward_ptrs( I First, I Last, O Result, const __true_type& )
    {
        return (O)__copy_trivial_backward( First, Last, Result );
    }

    template <class I, class O>
    inline O __copy_backward_ptrs( I First, I Last, O Result, const __false_type& )
    {
        return __copy_backward(
            First, Last, Result, iterator_category( First ), distance_type( First ) );
    }

    template <class I, class O>
    inline O __copy_backward_aux( I First, I Last, O Result, const __true_type& )
    {
        return __copy_backward_ptrs( First, Last, Result,
            _OKToMemCpy( value_type( First ), value_type( Result ) )._Ret() );
    }

    template <class I, class O>
    inline O __copy_backward_aux( I First, I Last, O Result, const __false_type& )
    {
        return __copy_backward(
            First, Last, Result, iterator_category( First ), distance_type( First ) );
    }

    template <class I, class O>
    inline O copy_backward( I First, I Last, O Result )
    {
        return __copy_backward_aux( First, Last, Result, _BothPtrType<I, O>::_Answer() );
    }

    template <class I, class T>
    inline void fill( I First, I Last, const T& Value )
    {
        for ( ; First != Last; ++First ) {
            *First = Value;
        }
    }

    template <class O, class Size, class T>
    inline O fill_n( O First, Size Count, const T& Value )
    {
        for ( ; Count > 0; --Count, ++First ) {
            *First = Value;
        }
        return First;
    }

    // ---- copies into storage that holds no elements yet

    template <class I, class O>
    inline O __uninitialized_copy( I First, I Last, O Result, const __true_type& )
    {
        return __copy_aux( First, Last, Result, _BothPtrType<I, O>::_Answer() );
    }

    template <class I, class O>
    inline O __uninitialized_copy( I First, I Last, O Result, const __false_type& )
    {
        O Current = Result;

        try {
            for ( ; First != Last; ++First, ++Current ) {
                _Construct( &*Current, *First );
            }
        } catch ( ... ) {
            _Destroy( Result, Current );
            throw;
        }
        return Current;
    }

    template <class I, class O>
    inline O uninitialized_copy( I First, I Last, O Result )
    {
        return __uninitialized_copy( First, Last, Result, _Is_POD( value_type( Result ) )._Ret() );
    }

    inline char* uninitialized_copy( const char* First, const char* Last, char* Result )
    {
        return (char*)__copy_trivial( First, Last, Result );
    }

    template <class O, class Size, class T>
    inline O __uninitialized_fill_n( O First, Size Count, const T& Value, const __true_type& )
    {
        return fill_n( First, Count, Value );
    }

    template <class O, class Size, class T>
    inline O __uninitialized_fill_n( O First, Size Count, const T& Value, const __false_type& )
    {
        O Current = First;

        try {
            for ( ; Count > 0; --Count, ++Current ) {
                _Construct( &*Current, Value );
            }
        } catch ( ... ) {
            _Destroy( First, Current );
            throw;
        }
        return Current;
    }

    template <class O, class Size, class T>
    inline O uninitialized_fill_n( O First, Size Count, const T& Value )
    {
        return __uninitialized_fill_n( First, Count, Value, _Is_POD( value_type( First ) )._Ret() );
    }

    // ---- allocators

    // allocator: the library's default allocator, over the free lists.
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

        T* allocate( size_t Count, const void* = 0 ) const
        {
            return Count != 0
                ? (T*)__node_alloc<true, 0>::allocate( Count * sizeof( T ) )
                : 0;
        }

        void deallocate( T* Memory, size_t Count ) const
        {
            if ( Memory != 0 ) {
                __node_alloc<true, 0>::deallocate( Memory, Count * sizeof( T ) );
            }
        }
    };

    // __stl_alloc_rebind: the same allocator, for another type.
    template <class T1, class T2>
    inline allocator<T2>& __stl_alloc_rebind( allocator<T1>& Allocator, const T2* )
    {
        return (allocator<T2>&)Allocator;
    }

    template <class T1, class T2>
    inline ExtAlloc::Allocator<T2>& __stl_alloc_rebind(
        ExtAlloc::Allocator<T1>& Allocator, const T2* )
    {
        return (ExtAlloc::Allocator<T2>&)Allocator;
    }

    template <class T1, class T2>
    inline const ExtAlloc::Allocator<T2>& __stl_alloc_rebind(
        const ExtAlloc::Allocator<T1>& Allocator, const T2* )
    {
        return (const ExtAlloc::Allocator<T2>&)Allocator;
    }

    // _STLP_alloc_proxy: a value stored together with the allocator that owns it.
    template <class V, class T, class A>
    class _STLP_alloc_proxy : public A {
    public:
        _STLP_alloc_proxy( const A& Allocator, V Data )
            : A( Allocator )
            , _M_data( Data )
        {
        }

        T* allocate( size_t Count )
        {
            return __stl_alloc_rebind( (A&)*this, (T*)0 ).allocate( Count, 0 );
        }

        void deallocate( T* Memory, size_t Count )
        {
            __stl_alloc_rebind( (A&)*this, (T*)0 ).deallocate( Memory, Count );
        }

        V _M_data;
    };

    // ---- pairs and comparisons

    template <class T1, class T2>
    struct pair {
        typedef T1 first_type;
        typedef T2 second_type;

        T1 first;
        T2 second;

        pair()
            : first( T1() )
            , second( T2() )
        {
        }

        pair( const T1& First, const T2& Second )
            : first( First )
            , second( Second )
        {
        }

        template <class U1, class U2>
        pair( const pair<U1, U2>& Other )
            : first( Other.first )
            , second( Other.second )
        {
        }

        pair( const pair<T1, T2>& Other )
            : first( Other.first )
            , second( Other.second )
        {
        }
    };

    template <class T1, class T2>
    inline pair<T1, T2> __cdecl make_pair( const T1& First, const T2& Second )
    {
        return pair<T1, T2>( First, Second );
    }

    template <class T>
    struct less {
        bool operator()( const T& First, const T& Second ) const
        {
            return First < Second;
        }
    };

    template <class T>
    struct equal_to {
        bool operator()( const T& First, const T& Second ) const
        {
            return First == Second;
        }
    };

    // _Select1st and _Identity: what a map and a set take the key of an element with.
    template <class V>
    struct _Select1st {
        const typename V::first_type& operator()( const V& Value ) const
        {
            return Value.first;
        }
    };

    template <class T>
    struct _Identity {
        const T& operator()( const T& Value ) const
        {
            return Value;
        }
    };

    // _Nonconst_traits and _Const_traits: what an iterator gives access to.
    template <class T>
    struct _Nonconst_traits {
        typedef T value_type;
        typedef T& reference;
        typedef T* pointer;
        typedef _Nonconst_traits<T> _Non_const_traits;
    };

    template <class T>
    struct _Const_traits {
        typedef T value_type;
        typedef const T& reference;
        typedef const T* pointer;
        typedef _Nonconst_traits<T> _Non_const_traits;
    };
}

#endif
