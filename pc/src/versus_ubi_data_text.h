// versus_ubi_data_text.h -- the string and the vector of bytes of the ubi.com library, built on
// STLport's containers
//
// Written after STLport 4.5, like versus_ubi_stl.h; only the members this program uses are
// declared. The names of the templates come from the type information of the image.

#ifndef VERSUS_UBI_DATA_TEXT_H
#define VERSUS_UBI_DATA_TEXT_H

#include <stdexcpt.h>
#include <string.h>

#include "versus_ubi_stl.h"

void* __cdecl operator new( size_t Size );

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
    inline random_access_iterator_tag iterator_category( const T* )
    {
        return random_access_iterator_tag();
    }

    template <class T>
    inline const T& max( const T& First, const T& Second )
    {
        return First < Second ? Second : First;
    }

    // __node_alloc: the default allocator, which keeps small blocks on free lists.
    template <bool Threads, int Instance>
    class __node_alloc {
    public:
        enum { _MAX_BYTES = 128 };

        static void* __cdecl _M_allocate( size_t Size );
        static void __cdecl _M_deallocate( void* Memory, size_t Size );

        static void* __cdecl allocate( size_t Size )
        {
            return Size > (size_t)_MAX_BYTES ? ::operator new( Size ) : _M_allocate( Size );
        }

        static void __cdecl deallocate( void* Memory, size_t Size )
        {
            if ( Size > (size_t)_MAX_BYTES ) {
                ::operator delete( Memory );
            } else {
                _M_deallocate( Memory, Size );
            }
        }
    };

    template <class T>
    class allocator {
    public:
        allocator()
        {
        }

        allocator( const allocator<T>& )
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

    // The same allocator, for another type.
    template <class T1, class T2>
    inline allocator<T2>& stl_alloc_rebind( allocator<T1>& Allocator, const T2* )
    {
        return (allocator<T2>&)Allocator;
    }

    // copy_trivial: moves bytes and gives back the end of the copy.
    inline void* copy_trivial( const void* First, const void* Last, void* Result ) throw()
    {
        return Last == First
            ? Result
            : (char*)memmove( Result, First, (const char*)Last - (const char*)First )
                + ( (const char*)Last - (const char*)First );
    }

    inline void* copy_trivial_backward( const void* First, const void* Last, void* Result )
    {
        const ptrdiff_t Size = (const char*)Last - (const char*)First;

        return Size > 0 ? memmove( (char*)Result - Size, First, Size ) : Result;
    }

    template <class T>
    inline T* uninitialized_copy( const T* First, const T* Last, T* Result, const true_type& )
    {
        return (T*)copy_trivial( First, Last, Result );
    }

    inline char* uninitialized_copy( const char* First, const char* Last, char* Result )
    {
        return (char*)copy_trivial( First, Last, Result );
    }

    // copy_ptrs: a block of plain values moves as bytes, others go one by one.
    template <class T, class U>
    inline U* copy_ptrs( const T* First, const T* Last, U* Result, const true_type& )
    {
        return (U*)copy_trivial( First, Last, Result );
    }

    template <class T, class U>
    inline U* copy_ptrs( const T* First, const T* Last, U* Result, const false_type& )
    {
        for ( ptrdiff_t Count = Last - First; Count > 0; --Count ) {
            *Result = *First;
            ++First;
            ++Result;
        }
        return Result;
    }

    template <class T>
    inline T* copy_backward_ptrs( const T* First, const T* Last, T* Result, const true_type& )
    {
        return (T*)copy_trivial_backward( First, Last, Result );
    }

    template <class T>
    inline T* value_type( const T* )
    {
        return (T*)0;
    }

    // Tag_of: an answer about types, which copies_as_bytes gives for a pair of them.
    template <class Tag>
    struct Tag_of {
        static Tag __cdecl answer()
        {
            return Tag();
        }
    };

    inline Tag_of<true_type> copies_as_bytes( char*, char* )
    {
        return Tag_of<true_type>();
    }

    inline Tag_of<false_type> copies_as_bytes( char*, unsigned char* )
    {
        return Tag_of<false_type>();
    }

    template <class I, class O>
    inline O copy_aux( I First, I Last, O Result, const true_type& )
    {
        return copy_ptrs( First, Last, Result,
            copies_as_bytes( value_type( First ), value_type( Result ) ).answer() );
    }

    template <class T>
    inline true_type is_pointer( const T* )
    {
        return true_type();
    }

    template <class I, class O>
    inline O copy( I First, I Last, O Result )
    {
        return copy_aux( First, Last, Result, is_pointer( First ) );
    }

    template <class T, class Size>
    inline T* fill_n( T* First, Size Count, const T& Value )
    {
        for ( ; Count > 0; --Count, ++First ) {
            *First = Value;
        }
        return First;
    }

    template <class T, class Size>
    inline T* uninitialized_fill_n( T* First, Size Count, const T& Value, const true_type& )
    {
        return fill_n( First, Count, Value );
    }

    template <class T, class Size>
    inline T* uninitialized_fill_n( T* First, Size Count, const T& Value )
    {
        return uninitialized_fill_n( First, Count, Value, true_type() );
    }

    // ---- basic_string

    template <class T>
    inline void destroy_range( T*, T* )
    {
    }


    template <class T>
    struct char_traits;

    template <>
    struct char_traits<char> {
        static size_t __cdecl length( const char* Text )
        {
            return strlen( Text );
        }

        static void __cdecl assign( char& To, const char& From )
        {
            To = From;
        }

        static char* __cdecl move( char* To, const char* From, size_t Count )
        {
            if ( Count == 0 ) {
                return To;
            }
            return (char*)memmove( To, From, Count );
        }
    };

    void __cdecl __stl_throw_length_error( const char* Text );

    // _String_base: the storage of a string: first, end and end of storage.
    template <class T, class A>
    class _String_base {
    public:
        T* _M_start;
        T* _M_finish;
        alloc_proxy<T*, T, A> _M_end_of_storage;

        void _M_allocate_block( size_t Count )
        {
            if ( Count <= max_size() + 1 && Count > 0 ) {
                _M_start = ( (A&)_M_end_of_storage ).allocate( Count );
                _M_finish = _M_start;
                _M_end_of_storage.Data = _M_start + Count;
            } else {
                _M_throw_length_error();
            }
        }

        void _M_deallocate_block()
        {
            _M_end_of_storage.deallocate(
                _M_start, _M_end_of_storage.Data - _M_start );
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
        typedef basic_string<T, Traits, A> _Self;

        A get_allocator() const
        {
            return (const A&)_M_end_of_storage;
        }

        basic_string()
            : _String_base<T, A>( A() )
        {
            _M_start = ( (A&)_M_end_of_storage ).allocate( 8 );
            _M_finish = _M_start;
            _M_end_of_storage.Data = _M_start + 8;
            _M_terminate_string();
        }

        basic_string( const _Self& Other )
            : _String_base<T, A>( Other.get_allocator() )
        {
            _M_range_initialize( Other._M_start, Other._M_finish );
        }

        basic_string( const T* Text, const A& Allocator = A() )
            : _String_base<T, A>( Allocator )
        {
            _M_range_initialize( Text, Text + Traits::length( Text ) );
        }

        basic_string( size_t Count, T Value, const A& Allocator = A() )
            : _String_base<T, A>( Allocator, Count + 1 )
        {
            _M_finish = uninitialized_fill_n( _M_start, Count, Value );
            _M_terminate_string();
        }

        ~basic_string()
        {
            destroy_range( _M_start, _M_finish + 1 );
        }

        _Self& operator=( const _Self& Other )
        {
            if ( &Other != this ) {
                assign( Other._M_start, Other._M_finish );
            }
            return *this;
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

        size_t size() const
        {
            return _M_finish - _M_start;
        }

        size_t capacity() const
        {
            return ( _M_end_of_storage.Data - _M_start ) - 1;
        }

        void reserve( size_t Count );


        // _M_append: adds a range, with more storage when it does not fit.
        template <class I>
        _Self& _M_append( I First, I Last, const forward_iterator_tag& )
        {
            if ( First != Last ) {
                const size_t OldSize = size();
                ptrdiff_t Count = Last - First;

                if ( (size_t)Count > max_size() || OldSize > max_size() - (size_t)Count ) {
                    _M_throw_length_error();
                }
                if ( OldSize + (size_t)Count > capacity() ) {
                    const size_t Length = OldSize + max( OldSize, (size_t)Count ) + 1;
                    T* NewStart = ( (A&)_M_end_of_storage ).allocate( Length );
                    T* NewFinish = NewStart;

                    try {
                        NewFinish = uninitialized_copy( _M_start, _M_finish, NewStart );
                        NewFinish = uninitialized_copy( First, Last, NewFinish );
                        _M_construct_null( NewFinish );
                    } catch ( ... ) {
                        destroy_range( NewStart, NewFinish );
                        _M_end_of_storage.deallocate( NewStart, Length );
                        throw;
                    }
                    destroy_range( _M_start, _M_finish + 1 );
                    _M_deallocate_block();
                    _M_start = NewStart;
                    _M_finish = NewFinish;
                    _M_end_of_storage.Data = NewStart + Length;
                } else {
                    I Next = First;

                    ++Next;
                    uninitialized_copy( Next, Last, _M_finish + 1 );
                    _M_construct_null( _M_finish + Count );
                    Traits::assign( *_M_finish, *First );
                    _M_finish += Count;
                }
            }
            return *this;
        }

        template <class I>
        _Self& _M_append_dispatch( I First, I Last, const false_type& )
        {
            return _M_append( First, Last, iterator_category( First ) );
        }

        template <class I>
        _Self& append( I First, I Last )
        {
            return _M_append_dispatch( First, Last, false_type() );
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
            if ( _M_finish + 1 == _M_end_of_storage.Data ) {
                reserve( size() + max( size(), (size_t)1 ) );
            }
            _M_construct_null( _M_finish + 1 );
            Traits::assign( *_M_finish, Value );
            ++_M_finish;
        }

        // assign: overwrites what is there, then cuts it short or appends the rest.
        _Self& assign( const T* First, const T* Last )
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

        T* erase( T* First, T* Last )
        {
            if ( First != Last ) {
                Traits::move( First, Last, ( _M_finish - Last ) + 1 );
                _M_finish = _M_finish - ( Last - First );
            }
            return First;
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
        void _M_range_initialize( const T* First, const T* Last, const forward_iterator_tag& )
        {
            ptrdiff_t Count = Last - First;

            _M_allocate_block( Count + 1 );
            _M_finish = uninitialized_copy( First, Last, _M_start );
            _M_terminate_string();
        }

        void _M_range_initialize( const T* First, const T* Last )
        {
            _M_range_initialize( First, Last, iterator_category( First ) );
        }
    };

    // basic_string::reserve: moves the text to a larger block.
    template <class T, class Traits, class A>
    void basic_string<T, Traits, A>::reserve( size_t Count )
    {
        if ( Count >= capacity() ) {
            if ( Count > max_size() ) {
                _M_throw_length_error();
            }

            const size_t Length = Count + 1;
            T* NewStart = ( (A&)_M_end_of_storage ).allocate( Length );
            T* NewFinish = NewStart;

            try {
                NewFinish = uninitialized_copy( _M_start, _M_finish, NewStart );
                _M_construct_null( NewFinish );
            } catch ( ... ) {
                destroy_range( NewStart, NewFinish );
                _M_end_of_storage.deallocate( NewStart, Length );
                throw;
            }
            destroy_range( _M_start, _M_finish + 1 );
            _M_deallocate_block();
            _M_start = NewStart;
            _M_finish = NewFinish;
            _M_end_of_storage.Data = NewStart + Length;
        }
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

    // ---- vector

    template <class T, class A>
    class _Vector_base {
    public:
        _Vector_base( const A& Allocator )
            : _M_start( 0 )
            , _M_finish( 0 )
            , _M_end_of_storage( Allocator, (T*)0 )
        {
        }

        ~_Vector_base()
        {
            if ( _M_start != 0 ) {
                _M_end_of_storage.deallocate(
                    _M_start, _M_end_of_storage.Data - _M_start );
            }
        }

        T* _M_start;
        T* _M_finish;
        alloc_proxy<T*, T, A> _M_end_of_storage;
    };

    template <class T, class A>
    class vector : public _Vector_base<T, A> {
    public:
        explicit vector( const A& Allocator = A() )
            : _Vector_base<T, A>( Allocator )
        {
        }

        ~vector()
        {
            destroy_range( _M_start, _M_finish );
        }

        T* begin()
        {
            return _M_start;
        }

        const T* begin() const
        {
            return _M_start;
        }

        T* end()
        {
            return _M_finish;
        }

        const T* end() const
        {
            return _M_finish;
        }

        size_t size() const
        {
            return end() - begin();
        }

        size_t capacity() const
        {
            return _M_end_of_storage.Data - begin();
        }

        T& operator[]( size_t Index )
        {
            return *( begin() + Index );
        }

        const T& operator[]( size_t Index ) const
        {
            return *( begin() + Index );
        }

        vector<T, A>& operator=( const vector<T, A>& Other );

        T* _M_allocate_and_copy( size_t Count, const T* First, const T* Last )
        {
            T* Result = ( (A&)_M_end_of_storage ).allocate( Count );

            try {
                uninitialized_copy( First, Last, Result, true_type() );
                return Result;
            } catch ( ... ) {
                _M_end_of_storage.deallocate( Result, Count );
                throw;
            }
        }

        void _M_range_insert(
            T* Position, const T* First, const T* Last, const forward_iterator_tag& );

        void _M_insert_dispatch( T* Position, const T* First, const T* Last, const false_type& )
        {
            _M_range_insert( Position, First, Last, iterator_category( First ) );
        }

        void insert( T* Position, const T* First, const T* Last )
        {
            _M_insert_dispatch( Position, First, Last, false_type() );
        }

        // _M_insert_overflow: inserts copies of a value into larger storage.
        void _M_insert_overflow( T* Position, const T& Value, const true_type&, size_t Count,
            bool bAtEnd )
        {
            const size_t OldSize = size();
            const size_t Length = OldSize + max( OldSize, Count );
            T* NewStart = ( (A&)_M_end_of_storage ).allocate( Length );
            T* NewFinish = (T*)copy_trivial( _M_start, Position, NewStart );

            NewFinish = fill_n( NewFinish, Count, Value );
            if ( !bAtEnd ) {
                NewFinish = (T*)copy_trivial( Position, _M_finish, NewFinish );
            }
            _M_clear();
            _M_set( NewStart, NewFinish, NewStart + Length );
        }

        void push_back( const T& Value )
        {
            if ( _M_finish != _M_end_of_storage.Data ) {
                construct( _M_finish, Value );
                ++_M_finish;
            } else {
                _M_insert_overflow( _M_finish, Value, true_type(), 1, true );
            }
        }

        // assign: one value after another. No code of this program calls it.
        void _M_assign( const T* First, const T* Last, const input_iterator_tag& )
        {
            clear();
            for ( ; First != Last; ++First ) {
                push_back( *First );
            }
        }

        void assign( const T* First, const T* Last )
        {
            _M_assign( First, Last, input_iterator_tag() );
        }

        // erase: moves what follows the range over it.
        T* erase( T* First, T* Last )
        {
            T* NewFinish = uninitialized_copy( Last, _M_finish, First );

            destroy_range( NewFinish, _M_finish );
            _M_finish = NewFinish;
            return First;
        }

        void clear()
        {
            erase( begin(), end() );
        }

    private:
        void _M_set( T* Start, T* Finish, T* End )
        {
            _M_start = Start;
            _M_finish = Finish;
            _M_end_of_storage.Data = End;
        }

        void _M_clear()
        {
            destroy_range( _M_start, _M_finish );
            _M_end_of_storage.deallocate(
                _M_start, _M_end_of_storage.Data - _M_start );
        }
    };

    // vector::operator=
    template <class T, class A>
    vector<T, A>& vector<T, A>::operator=( const vector<T, A>& Other )
    {
        if ( &Other != this ) {
            const size_t Count = Other.size();

            if ( Count > capacity() ) {
                T* Copied = _M_allocate_and_copy( Count, Other.begin(), Other.end() );

                _M_clear();
                _M_start = Copied;
                _M_end_of_storage.Data = _M_start + Count;
            } else if ( size() >= Count ) {
                T* Copied = copy_ptrs( Other.begin(), Other.end(), _M_start, true_type() );

                destroy_range( Copied, _M_finish );
            } else {
                copy_ptrs( Other.begin(), Other.begin() + size(), _M_start, true_type() );
                uninitialized_copy( Other.begin() + size(), Other.end(), _M_finish, true_type() );
            }
            _M_finish = _M_start + Count;
        }
        return *this;
    }

    // vector::_M_range_insert
    template <class T, class A>
    void vector<T, A>::_M_range_insert(
        T* Position, const T* First, const T* Last, const forward_iterator_tag& )
    {
        if ( First != Last ) {
            size_t Count = Last - First;

            if ( (size_t)( _M_end_of_storage.Data - _M_finish ) >= Count ) {
                const size_t After = _M_finish - Position;
                T* OldFinish = _M_finish;

                if ( After > Count ) {
                    copy( _M_finish - Count, _M_finish, _M_finish );
                    _M_finish += Count;
                    copy_backward_ptrs( Position, OldFinish - Count, OldFinish,
                        copies_as_bytes( value_type( Position ), value_type( OldFinish ) ).answer() );
                    copy( First, Last, Position );
                } else {
                    const T* Middle = First + After;

                    copy( Middle, Last, _M_finish );
                    _M_finish += Count - After;
                    copy( Position, OldFinish, _M_finish );
                    _M_finish += After;
                    copy( First, Middle, Position );
                }
            } else {
                const size_t OldSize = size();
                const size_t Length = OldSize + max( OldSize, Count );
                T* NewStart = ( (A&)_M_end_of_storage ).allocate( Length );
                T* NewFinish = NewStart;

                try {
                    NewFinish = copy( _M_start, Position, NewStart );
                    NewFinish = copy( First, Last, NewFinish );
                    NewFinish = uninitialized_copy( Position, _M_finish, NewFinish );
                } catch ( ... ) {
                    destroy_range( NewStart, NewFinish );
                    _M_end_of_storage.deallocate( NewStart, Length );
                    throw;
                }
                destroy_range( _M_start, _M_finish );
                _M_clear();
                _M_start = NewStart;
                _M_finish = NewFinish;
                _M_end_of_storage.Data = NewStart + Length;
            }
        }
    }
}

namespace ExtAlloc {
    // vector: STLport's, with the library's own new and delete.
    template <class T>
    class vector : public _STL::vector<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        vector()
        {
        }
    };
}

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

#endif
