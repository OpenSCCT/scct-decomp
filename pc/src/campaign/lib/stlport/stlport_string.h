// stlport_string.h -- STLport's basic_string and the exceptions that carry one
//
// Written after STLport 4.5, see lib/stlport/stlport_memory.h.

#ifndef CAMPAIGN_LIB_STLPORT_STLPORT_STRING_H
#define CAMPAIGN_LIB_STLPORT_STLPORT_STRING_H

#include <stdexcpt.h>

#include "stlport_memory.h"

namespace _STL {
    template <class T>
    struct char_traits;

    template <>
    struct char_traits<char> {
        static void __cdecl assign( char& To, const char& From )
        {
            To = From;
        }

        static char* __cdecl assign( char* To, size_t Count, char Value )
        {
            return (char*)memset( To, Value, Count );
        }

        static int __cdecl compare( const char* First, const char* Second, size_t Count )
        {
            return memcmp( First, Second, Count );
        }

        static size_t __cdecl length( const char* Text )
        {
            return strlen( Text );
        }

        static char* __cdecl move( char* To, const char* From, size_t Count )
        {
            if ( Count == 0 ) {
                return To;
            }
            return (char*)memmove( To, From, Count );
        }

        static char* __cdecl copy( char* To, const char* From, size_t Count )
        {
            return Count == 0 ? To : (char*)memcpy( To, From, Count );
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

        basic_string()
            : _String_base<T, A>( allocator_type() )
        {
            _M_start = _M_end_of_storage.allocate( 8 );
            _M_finish = _M_start;
            _M_end_of_storage._M_data = _M_start + 8;
            _M_terminate_string();
        }

        // _Reserve_t: asks for an empty string with room for a number of characters.
        struct _Reserve_t {};

        basic_string(
            _Reserve_t, size_t Count, const allocator_type& Allocator = allocator_type() )
            : _String_base<T, A>( Allocator, Count + 1 )
        {
            _M_terminate_string();
        }

        basic_string( const _Self& Other );

        basic_string( const T* Text, const allocator_type& Allocator = allocator_type() )
            : _String_base<T, A>( Allocator )
        {
            _M_range_initialize( Text, Text + Traits::length( Text ) );
        }

        basic_string( size_t Count, T Value, const allocator_type& Allocator = allocator_type() )
            : _String_base<T, A>( Allocator, Count + 1 )
        {
            _M_finish = uninitialized_fill_n( _M_start, Count, Value );
            _M_terminate_string();
        }

        ~basic_string()
        {
            _Destroy( _M_start, _M_finish + 1 );
        }

        _Self& operator=( const _Self& Other )
        {
            if ( &Other != this ) {
                assign( Other._M_start, Other._M_finish );
            }
            return *this;
        }

        _Self& operator=( const T* Text )
        {
            return assign( Text, Text + Traits::length( Text ) );
        }

        const T* begin() const
        {
            return _M_start;
        }

        const T* end() const
        {
            return _M_finish;
        }

        const T* c_str() const
        {
            return _M_start;
        }

        const T* data() const
        {
            return _M_start;
        }

        size_t size() const
        {
            return _M_finish - _M_start;
        }

        size_t capacity() const
        {
            return ( _M_end_of_storage._M_data - _M_start ) - 1;
        }

        bool empty() const
        {
            return _M_start == _M_finish;
        }

        void reserve( size_t Count );

        // operator=: makes the text one character.
        _Self& operator=( T Value )
        {
            return assign( (size_t)1, Value );
        }

        // assign: makes the text one character, repeated.
        _Self& assign( size_t Count, T Value )
        {
            if ( Count <= size() ) {
                Traits::assign( _M_start, Count, Value );
                erase( _M_start + Count, _M_finish );
            } else {
                Traits::assign( _M_start, size(), Value );
                append( Count - size(), Value );
            }
            return *this;
        }

        // append: adds one character, repeated.
        _Self& append( size_t Count, T Value )
        {
            if ( Count > max_size() || size() > max_size() - Count ) {
                _M_throw_length_error();
            }
            if ( size() + Count > capacity() ) {
                reserve( size() + max( size(), Count ) );
            }
            if ( Count > 0 ) {
                uninitialized_fill_n( _M_finish + 1, Count - 1, Value );
                try {
                    _M_construct_null( _M_finish + Count );
                } catch ( ... ) {
                    _Destroy( _M_finish + 1, _M_finish + Count );
                    throw;
                }
                Traits::assign( *_M_finish, Value );
                _M_finish += Count;
            }
            return *this;
        }

        // _M_append: adds a range, with more storage when it does not fit.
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
            typedef typename _Is_integer<I>::_Integral _Integral;

            return _M_append_dispatch( First, Last, _Integral() );
        }

        _Self& append( const _Self& Text )
        {
            return append( Text._M_start, Text._M_finish );
        }

        _Self& append( const T* Text )
        {
            return append( Text, Text + Traits::length( Text ) );
        }

        // push_back: adds one character, doubling the storage when it is full.
        void push_back( T Value )
        {
            if ( _M_finish + 1 == _M_end_of_storage._M_data ) {
                reserve( size() + max( size(), (size_t)1 ) );
            }
            _M_construct_null( _M_finish + 1 );
            Traits::assign( *_M_finish, Value );
            ++_M_finish;
        }

        // assign: overwrites what is there, then cuts it short or appends the rest.
        template <class I>
        _Self& _M_assign_dispatch( I First, I Last, const __false_type& )
        {
            T* Current = _M_start;

            while ( First != Last && Current != _M_finish ) {
                Traits::assign( *Current, *First );
                ++First;
                ++Current;
            }
            if ( First == Last ) {
                erase( Current, _M_finish );
            } else {
                append( First, Last );
            }
            return *this;
        }

        template <class I>
        _Self& assign( I First, I Last )
        {
            typedef typename _Is_integer<I>::_Integral _Integral;

            return _M_assign_dispatch( First, Last, _Integral() );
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

    // operator+: a new string with room for both parts.
    template <class T, class Traits, class A>
    inline basic_string<T, Traits, A> __cdecl operator+(
        const basic_string<T, Traits, A>& Left, const basic_string<T, Traits, A>& Right )
    {
        typedef basic_string<T, Traits, A> _Str;
        _Str Result( _Str::_Reserve_t(), Left.size() + Right.size() );

        Result.append( Left );
        Result.append( Right );
        return Result;
    }

    template <class T, class Traits, class A>
    inline basic_string<T, Traits, A> __cdecl operator+(
        const basic_string<T, Traits, A>& Left, T Right )
    {
        typedef basic_string<T, Traits, A> _Str;
        _Str Result( _Str::_Reserve_t(), Left.size() + 1, Left.get_allocator() );

        Result.append( Left );
        Result.push_back( Right );
        return Result;
    }

    // basic_string::reserve: moves the text to a larger block.
    template <class T, class Traits, class A>
    void basic_string<T, Traits, A>::reserve( size_t Count )
    {
        if ( Count >= capacity() ) {
            if ( Count > max_size() ) {
                _M_throw_length_error();
            }

            const size_t Length = Count + 1;
            T* NewStart = _M_end_of_storage.allocate( Length );
            T* NewFinish = NewStart;

            try {
                NewFinish = uninitialized_copy( _M_start, _M_finish, NewStart );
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
        }
    }

    // basic_string::assign: the same for a range of characters, which move as bytes.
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

    template <class T, class Traits, class A>
    basic_string<T, Traits, A>::basic_string( const _Self& Other )
        : _String_base<T, A>( Other.get_allocator() )
    {
        _M_range_initialize( Other._M_start, Other._M_finish );
    }

    template <class T, class Traits, class A>
    inline bool __cdecl operator<(
        const basic_string<T, Traits, A>& First, const basic_string<T, Traits, A>& Second )
    {
        return basic_string<T, Traits, A>::_M_compare(
                   First.begin(), First.end(), Second.begin(), Second.end() )
            < 0;
    }

    typedef basic_string<char, char_traits<char>, allocator<char> > string;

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

// clDataText: a string of the library's own allocator. The name is invented.
typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

#endif
