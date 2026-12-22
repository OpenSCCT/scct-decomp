// versus_ubi_format_text.h -- the string of the ubi.com library, as its log formatting sees it
//
// Written after STLport 4.5, like versus_ubi_stl.h, but with the members the program keeps out
// of line only declared: each of them is recorded, or named, at its own address.

#ifndef VERSUS_UBI_FORMAT_TEXT_H
#define VERSUS_UBI_FORMAT_TEXT_H

#include <string.h>

void __stdcall UbiRelease( void* Memory ) throw();

namespace ExtAlloc {
    template <class T>
    class Allocator {
    public:
        Allocator()
        {
        }

        Allocator( const Allocator<T>& )
        {
        }

        ~Allocator()
        {
        }

        void deallocate( T* Memory, size_t )
        {
            UbiRelease( Memory );
        }
    };

    // OverrideAllocOperators: sends new and delete to the library's allocator.
    class OverrideAllocOperators {
    public:
        static void* __stdcall operator new( size_t Size );
        static void __stdcall operator delete( void* Memory );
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

    struct false_type {
    };

    template <class T>
    inline random_access_iterator_tag iterator_category( const T* )
    {
        return random_access_iterator_tag();
    }

    // uninitialized_fill_n: writes Count copies of a value.
    template <class I, class Size, class T>
    I __stdcall uninitialized_fill_n( I First, Size Count, const T& Value );

    template <class V, class T, class A>
    class alloc_proxy : public A {
    public:
        alloc_proxy( const A& InAllocator, V InData );

        void deallocate( T* Memory, size_t Count )
        {
            A::deallocate( Memory, Count );
        }

        V Data;
    };

    template <class T>
    struct char_traits;

    template <>
    struct char_traits<char> {
        static size_t __cdecl length( const char* Text )
        {
            return strlen( Text );
        }
    };

    // _String_base: the storage of a string: first, end and end of storage.
    template <class T, class A>
    class _String_base {
    public:
        T* _M_start;
        T* _M_finish;
        alloc_proxy<T*, T, A> _M_end_of_storage;

        void _M_allocate_block( size_t Count );

        void _M_deallocate_block()
        {
            _M_end_of_storage.deallocate( _M_start, _M_end_of_storage.Data - _M_start );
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
    };

    // basic_string: always closed by a zero, which the size leaves out.
    template <class T, class Traits, class A>
    class basic_string : protected _String_base<T, A> {
    public:
        typedef basic_string<T, Traits, A> _Self;

        basic_string( size_t Count, T Value, const A& Allocator = A() )
            : _String_base<T, A>( Allocator, Count + 1 )
        {
            _M_finish = uninitialized_fill_n( _M_start, Count, Value );
            *_M_finish = 0;
        }

        ~basic_string()
        {
        }

        template <class I>
        _Self& _M_append( I First, I Last, const forward_iterator_tag& );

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

        const T* c_str() const
        {
            return _M_start;
        }
    };
}

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

// The kinds of data written here. The class names and their bases come from the type
// information of the image; versus_ubi_message_data.h has the rest of them.
class clData : public virtual ExtAlloc::OverrideAllocOperators {
public:
    virtual ~clData();
    virtual void Format( clDataText& Output, unsigned Indent ) const = 0;

    int DataKind;
};

class clDataStr : public clData, public clDataText {
public:
    virtual ~clDataStr();
    virtual void Format( clDataText& Output, unsigned Indent ) const;
};

class clDataStrRef : public clData {
public:
    virtual ~clDataStrRef();
    virtual void Format( clDataText& Output, unsigned Indent ) const;

    const char* Text;
};

class clDataLong : public clData {
public:
    virtual ~clDataLong();
    virtual void Format( clDataText& Output, unsigned Indent ) const;

    unsigned long NetworkValue;
    int HostValue;
};

// Adds the text itself.
clDataText& __stdcall operator<<( clDataText& Output, const clDataStr& Value );

#endif
