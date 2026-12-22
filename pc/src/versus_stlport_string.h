// versus_stlport_string.h -- STLport's basic_string and the exceptions that carry one
//
// Written after STLport 4.5. The type information of the image names the namespace, the string
// template, its traits and the allocator of the ubi.com library's own strings.

#ifndef VERSUS_STLPORT_STRING_H
#define VERSUS_STLPORT_STRING_H

#include <stdexcpt.h>
#include <string.h>

#include "versus_stlport_node_alloc.h"

void* __stdcall UbiAllocate( size_t Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

// The match of the placement new in versus_stlport_node_alloc.h.
inline void operator delete( void*, void* )
{
}

namespace ExtAlloc {
    // Allocator: sends a container to the library's own allocation functions.
    template <class T>
    class Allocator {
    public:
        Allocator() throw()
        {
        }

        Allocator( const Allocator<T>& ) throw()
        {
        }

        ~Allocator() throw()
        {
        }

        T* allocate( size_t Count, const void* = 0 ) const
        {
            return (T*)UbiAllocate( Count * sizeof( T ) );
        }

        void deallocate( T* Memory, size_t ) const
        {
            UbiRelease( Memory );
        }
    };
}

namespace _STL {
    struct input_iterator_tag {
    };

    struct forward_iterator_tag : public input_iterator_tag {
    };

    struct bidirectional_iterator_tag : public forward_iterator_tag {
    };

    struct random_access_iterator_tag : public bidirectional_iterator_tag {
    };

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

        ~allocator()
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

    // __copy_trivial: moves bytes and gives back the end of the copy.
    inline void* __copy_trivial( const void* First, const void* Last, void* Result )
    {
        return Last == First
            ? Result
            : (char*)memmove( Result, First, (const char*)Last - (const char*)First )
                + ( (const char*)Last - (const char*)First );
    }

    // The empty answers the copying functions choose their overloads by.
    struct __true_type {
    };

    struct __false_type {
    };

    template <class T>
    inline T* __cdecl value_type( const T* )
    {
        return (T*)0;
    }

    template <class T>
    inline random_access_iterator_tag __cdecl iterator_category( const T* )
    {
        return random_access_iterator_tag();
    }

    // _BothPtrType: whether two iterators are plain pointers; here they always are.
    template <class I, class O>
    struct _BothPtrType {
        static __true_type __cdecl _Answer()
        {
            return __true_type();
        }
    };

    // _OKToMemCpyType: whether memmove can copy one type to another; here it always can.
    template <class T1, class T2>
    struct _OKToMemCpyType {
        static __true_type __cdecl _Ret()
        {
            return __true_type();
        }
    };

    template <class T1, class T2>
    inline _OKToMemCpyType<T1, T2> _OKToMemCpy( T1*, T2* )
    {
        return _OKToMemCpyType<T1, T2>();
    }

    template <class T>
    struct _Is_PODType {
        static __true_type __cdecl _Ret()
        {
            return __true_type();
        }
    };

    template <class T>
    inline _Is_PODType<T> _Is_POD( T* )
    {
        return _Is_PODType<T>();
    }

    template <class I, class O>
    inline O __copy_ptrs( I First, I Last, O Result, const __true_type& )
    {
        return (O)__copy_trivial( First, Last, Result );
    }

    template <class I, class O>
    inline O __copy_aux( I First, I Last, O Result, const __true_type& )
    {
        return __copy_ptrs( First, Last, Result,
            _OKToMemCpy( value_type( First ), value_type( Result ) )._Ret() );
    }

    template <class I, class O>
    inline O __uninitialized_copy( I First, I Last, O Result, const __true_type& )
    {
        return __copy_aux( First, Last, Result, _BothPtrType<I, O>::_Answer() );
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

    template <class T>
    struct char_traits;

    template <>
    struct char_traits<char> {
        static size_t __cdecl length( const char* Text )
        {
            return strlen( Text );
        }

        static char* __cdecl move( char* To, const char* From, size_t Count )
        {
            return Count == 0 ? To : (char*)memmove( To, From, Count );
        }

        static char* __cdecl copy( char* To, const char* From, size_t Count )
        {
            return Count == 0 ? To : (char*)memcpy( To, From, Count );
        }

        static void __cdecl assign( char& To, const char& From )
        {
            To = From;
        }

        static int __cdecl compare( const char* First, const char* Second, size_t Count )
        {
            return memcmp( First, Second, Count );
        }
    };

    void __cdecl __stl_throw_length_error( const char* Text );

    // _String_base: the storage of a string: first, end and end of storage.
    template <class T, class A>
    class _String_base {
    public:
        typedef A allocator_type;

        T* _M_start;
        T* _M_finish;
        _STLP_alloc_proxy<T*, T, A> _M_end_of_storage;

        void _M_allocate_block( size_t Count )
        {
            if ( Count <= max_size() + 1 && Count > 0 ) {
                _M_start = _M_end_of_storage.allocate( Count );
                _M_finish = _M_start;
                _M_end_of_storage._M_data = _M_start + Count;
            } else {
                _M_throw_length_error();
            }
        }

        void _M_deallocate_block()
        {
            _M_end_of_storage.deallocate( _M_start, _M_end_of_storage._M_data - _M_start );
        }

        size_t max_size() const
        {
            return (size_t)-1 / sizeof( T ) - 1;
        }

        _String_base( const A& Allocator )
            : _M_start( 0 )
            , _M_finish( 0 )
            , _M_end_of_storage( Allocator, (T*)0 )
        {
        }

        _String_base( const A& Allocator, size_t Count )
            : _M_start( 0 )
            , _M_finish( 0 )
            , _M_end_of_storage( Allocator, (T*)0 )
        {
            _M_allocate_block( Count );
        }

        ~_String_base()
        {
            _M_deallocate_block();
        }

        void _M_throw_length_error() const
        {
            __stl_throw_length_error( "basic_string" );
        }
    };

    // _Destroy: characters have nothing to end.
    inline void _Destroy( char*, char* )
    {
    }

    // distance: adds how far one pointer is behind another.
    template <class I, class D>
    inline void __distance(
        const I& First, const I& Last, D& Count, const random_access_iterator_tag& )
    {
        Count += Last - First;
    }

    template <class I, class D>
    inline void distance( const I& First, const I& Last, D& Count )
    {
        __distance( First, Last, Count, iterator_category( First ) );
    }

    // basic_string: always closed by a zero, which the size leaves out.
    template <class T, class Traits, class A>
    class basic_string : protected _String_base<T, A> {
    public:
        typedef _String_base<T, A> _Base;
        typedef basic_string<T, Traits, A> _Self;
        typedef A allocator_type;

        allocator_type get_allocator() const
        {
            return (const allocator_type&)_M_end_of_storage;
        }

        basic_string();

        basic_string( const _Self& Other );

        basic_string( const T* Text, const allocator_type& Allocator = allocator_type() )
            : _String_base<T, A>( Allocator )
        {
            _M_range_initialize( Text, Text + Traits::length( Text ) );
        }

        ~basic_string()
        {
            _Destroy( _M_start, _M_finish + 1 );
        }

        _Self& operator=( const T* Text )
        {
            return assign( Text, Text + Traits::length( Text ) );
        }

        _Self& assign( const T* First, const T* Last );

        T* erase( T* First, T* Last )
        {
            if ( First != Last ) {
                Traits::move( First, Last, ( _M_finish - Last ) + 1 );
                _M_finish = _M_finish - ( Last - First );
            }
            return First;
        }

        // basic_string::_M_append: adds a range, with more storage when it does not fit.
        template <class I>
        _Self& _M_append( I First, I Last, const forward_iterator_tag& )
        {
            if ( First != Last ) {
                const size_t OldSize = size();
                ptrdiff_t Count = 0;

                distance( First, Last, Count );
                if ( (size_t)Count > max_size() || OldSize > max_size() - (size_t)Count ) {
                    _M_throw_length_error();
                }
                if ( OldSize + (size_t)Count > capacity() ) {
                    const size_t Length = OldSize + max( OldSize, (size_t)Count ) + 1;
                    T* NewStart = _M_end_of_storage.allocate( Length );
                    T* NewFinish = NewStart;

                    try {
                        NewFinish = uninitialized_copy( _M_start, _M_finish, NewStart );
                        NewFinish = uninitialized_copy( First, Last, NewFinish );
                        _M_construct_null( NewFinish );
                    } catch ( ... ) {
                        _Destroy( NewStart, NewFinish );
                        _M_end_of_storage.deallocate( NewStart, Length );
                        throw;
                    }
                    _Destroy( _M_start, _M_finish + 1 );
                    _M_deallocate_block();
                    _M_start = NewStart;
                    _M_finish = NewFinish;
                    _M_end_of_storage._M_data = NewStart + Length;
                } else {
                    I Next = First;

                    ++Next;
                    uninitialized_copy( Next, Last, _M_finish + 1 );
                    try {
                        _M_construct_null( _M_finish + Count );
                    } catch ( ... ) {
                        _Destroy( _M_finish + 1, _M_finish + Count );
                        throw;
                    }
                    Traits::assign( *_M_finish, *First );
                    _M_finish += Count;
                }
            }
            return *this;
        }

        template <class I>
        _Self& _M_append_dispatch( I First, I Last, const __false_type& )
        {
            return _M_append( First, Last, iterator_category( First ) );
        }

        template <class I>
        _Self& append( I First, I Last )
        {
            return _M_append_dispatch( First, Last, __false_type() );
        }

        const T* c_str() const
        {
            return _M_start;
        }

        const T* begin() const
        {
            return _M_start;
        }

        const T* end() const
        {
            return _M_finish;
        }

        size_t size() const
        {
            return _M_finish - _M_start;
        }

        size_t capacity() const
        {
            return ( _M_end_of_storage._M_data - _M_start ) - 1;
        }

        static int __cdecl _M_compare(
            const T* First1, const T* Last1, const T* First2, const T* Last2 )
        {
            const ptrdiff_t Size1 = Last1 - First1;
            const ptrdiff_t Size2 = Last2 - First2;
            const int Result = Traits::compare( First1, First2, min( Size1, Size2 ) );

            return Result != 0 ? Result : ( Size1 < Size2 ? -1 : ( Size1 > Size2 ? 1 : 0 ) );
        }

        void _M_construct_null( T* Where )
        {
            *Where = 0;
        }

        void _M_terminate_string()
        {
            _M_construct_null( _M_finish );
        }

        // _M_range_initialize: fills a string that has no storage yet.
        template <class I>
        void _M_range_initialize( I First, I Last, const forward_iterator_tag& )
        {
            ptrdiff_t Count = Last - First;

            _M_allocate_block( Count + 1 );
            _M_finish = uninitialized_copy( First, Last, _M_start );
            _M_terminate_string();
        }

        template <class I>
        void _M_range_initialize( I First, I Last )
        {
            _M_range_initialize( First, Last, iterator_category( First ) );
        }
    };

    // basic_string::basic_string: a copy. It stands outside the class because that decides when it
    // is compiled: before the functions it calls.
    template <class T, class Traits, class A>
    basic_string<T, Traits, A>::basic_string( const _Self& Other )
        : _String_base<T, A>( Other.get_allocator() )
    {
        _M_range_initialize( Other._M_start, Other._M_finish );
    }

    // basic_string::basic_string: an empty string with room for eight characters.
    template <class T, class Traits, class A>
    basic_string<T, Traits, A>::basic_string()
        : _String_base<T, A>( allocator_type() )
    {
        _M_start = _M_end_of_storage.allocate( 8 );
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + 8;
        _M_terminate_string();
    }

    template <class T, class Traits, class A>
    inline bool __cdecl operator<(
        const basic_string<T, Traits, A>& First, const basic_string<T, Traits, A>& Second )
    {
        return basic_string<T, Traits, A>::_M_compare(
                   First.begin(), First.end(), Second.begin(), Second.end() )
            < 0;
    }

    // basic_string::assign: overwrites what is there, then cuts it short or appends the rest.
    template <class T, class Traits, class A>
    basic_string<T, Traits, A>& basic_string<T, Traits, A>::assign(
        const T* First, const T* Last )
    {
        ptrdiff_t Count = Last - First;

        if ( (size_t)Count <= size() ) {
            Traits::copy( _M_start, First, Count );
            erase( _M_start + Count, _M_finish );
        } else {
            Traits::copy( _M_start, First, size() );
            append( First + size(), Last );
        }
        return *this;
    }

    typedef basic_string<char, char_traits<char>, allocator<char> > string;

    const char* __cdecl __get_c_string( const string& Text );

    // __Named_exception: an exception with room for the text it is made with.
    class __Named_exception : public exception {
    public:
        __Named_exception( const string& Text )
        {
            strncpy( _M_name, Text.c_str(), _S_bufsize );
            _M_name[_S_bufsize - 1] = '\0';
        }

        virtual ~__Named_exception()
        {
        }

        virtual const char* what() const
        {
            return _M_name;
        }

    private:
        enum { _S_bufsize = 256 };

        char _M_name[_S_bufsize];
    };

    class logic_error : public __Named_exception {
    public:
        logic_error( const string& Text )
            : __Named_exception( Text )
        {
        }

        virtual ~logic_error()
        {
        }
    };

    class length_error : public logic_error {
    public:
        length_error( const string& Text )
            : logic_error( Text )
        {
        }

        virtual ~length_error()
        {
        }
    };

    inline void __cdecl __stl_throw_length_error( const char* Text )
    {
        throw length_error( string( Text ) );
    }
}

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

#endif
