// versus_ubi_text_elements.h -- texts as elements of the ubi.com library's containers
//
// The part of versus_ubi_text_stl.h that builds texts in the storage of vectors and maps, for
// the units with the unwind code of those functions. It stands in for that header, whose guard
// it takes, because of one declaration: the library's placement delete keeps the C convention
// when the library is built with /Gz. Written after STLport 4.5; the type information of the
// image names the namespaces, the templates and the allocator.

#ifndef VERSUS_UBI_TEXT_STL_H
#define VERSUS_UBI_TEXT_STL_H

#include <stddef.h>
#include <stdexcpt.h>
#include <string.h>

#include "versus_stlport_node_alloc.h"

void* __stdcall UbiAllocate( size_t Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

// The match of the placement new in versus_stlport_node_alloc.h.
inline void __cdecl operator delete( void*, void* )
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

    template <class I>
    inline void __distance( const I& First, const I& Last, ptrdiff_t& Count,
        const random_access_iterator_tag& )
    {
        Count += Last - First;
    }

    template <class I>
    inline ptrdiff_t __cdecl distance( const I& First, const I& Last )
    {
        ptrdiff_t Count = 0;

        __distance( First, Last, Count, iterator_category( First ) );
        return Count;
    }

    // _Destroy: takes the elements of a range down; characters need no work.
    inline void _Destroy( char*, char* )
    {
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
    inline O copy( I First, I Last, O Result )
    {
        return __copy_aux( First, Last, Result, _BothPtrType<I, O>::_Answer() );
    }

    template <class I, class O>
    inline O __uninitialized_copy( I First, I Last, O Result, const __true_type& )
    {
        return copy( First, Last, Result );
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
            : _String_base<T, A>( allocator_type(), 8 )
        {
            _M_terminate_string();
        }

        basic_string( const _Self& Other )
            : _String_base<T, A>( Other.get_allocator() )
        {
            _M_range_initialize( Other._M_start, Other._M_finish );
        }

        basic_string( const T* First, const T* Last, const allocator_type& Allocator )
            : _String_base<T, A>( Allocator )
        {
            _M_range_initialize( First, Last );
        }

        basic_string( const T* Text, const allocator_type& Allocator = allocator_type() )
            : _String_base<T, A>( Allocator )
        {
            _M_range_initialize( Text, Text + Traits::length( Text ) );
        }

        ~basic_string()
        {
            _Destroy( _M_start, _M_finish + 1 );
        }

        const T* c_str() const
        {
            return _M_start;
        }

        size_t size() const
        {
            return _M_finish - _M_start;
        }

        bool empty() const
        {
            return _M_start == _M_finish;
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

namespace ExtAlloc {
    // OverrideAllocOperators: sends new and delete to the library's allocator.
    class OverrideAllocOperators {
    public:
        static void* __stdcall operator new( size_t Size )
        {
            return UbiAllocate( Size );
        }

        static void __stdcall operator delete( void* Memory )
        {
            UbiRelease( Memory );
        }

    protected:
        OverrideAllocOperators()
        {
        }

        OverrideAllocOperators( const OverrideAllocOperators& )
        {
        }

        ~OverrideAllocOperators()
        {
        }
    };
}

namespace _STL {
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
}

namespace _STL {
    enum { _S_rb_tree_red = false, _S_rb_tree_black = true };

    struct _Rb_tree_node_base {
        bool _M_color;
        _Rb_tree_node_base* _M_parent;
        _Rb_tree_node_base* _M_left;
        _Rb_tree_node_base* _M_right;

        static _Rb_tree_node_base* __cdecl _S_minimum( _Rb_tree_node_base* Node )
        {
            while ( Node->_M_left != 0 ) {
                Node = Node->_M_left;
            }
            return Node;
        }

        static _Rb_tree_node_base* __cdecl _S_maximum( _Rb_tree_node_base* Node )
        {
            while ( Node->_M_right != 0 ) {
                Node = Node->_M_right;
            }
            return Node;
        }
    };

    template <class V>
    struct _Rb_tree_node : public _Rb_tree_node_base {
        V _M_value_field;
    };

    struct _Rb_tree_base_iterator {
        _Rb_tree_node_base* _M_node;

        _Rb_tree_base_iterator()
            : _M_node( 0 )
        {
        }

        _Rb_tree_base_iterator( _Rb_tree_node_base* Node )
            : _M_node( Node )
        {
        }
    };

    template <class V>
    struct _Rb_tree_iterator : public _Rb_tree_base_iterator {
        typedef _Rb_tree_iterator<V> _Self;
        typedef _Rb_tree_node<V>* _Link_type;

        _Rb_tree_iterator()
        {
        }

        _Rb_tree_iterator( _Link_type Node )
            : _Rb_tree_base_iterator( Node )
        {
        }

        _Rb_tree_iterator( const _Self& Other )
            : _Rb_tree_base_iterator( Other._M_node )
        {
        }

        V& operator*() const
        {
            return ( (_Link_type)_M_node )->_M_value_field;
        }
    };

    template <class V>
    struct _Select1st {
        const typename V::first_type& operator()( const V& Value ) const
        {
            return Value.first;
        }
    };

    // _Rb_tree_base: the header node, which stands for the end of the tree.
    template <class V, class A>
    class _Rb_tree_base {
    public:
        typedef _Rb_tree_node<V> _Node;
        typedef ExtAlloc::Allocator<_Node> _Node_allocator;

        _Rb_tree_base( const A& Allocator )
            : _M_header( __stl_alloc_rebind( Allocator, (_Node*)0 ), (_Node*)0 )
        {
            _M_header._M_data = _M_header.allocate( 1 );
        }

        ~_Rb_tree_base()
        {
            _M_header.deallocate( _M_header._M_data, 1 );
        }

        A get_allocator() const
        {
            return __stl_alloc_rebind( (const _Node_allocator&)_M_header, (V*)0 );
        }

        _STLP_alloc_proxy<_Node*, _Node, _Node_allocator> _M_header;
    };

    template <class K, class V, class KeyOfValue, class Compare, class A>
    class _Rb_tree : public _Rb_tree_base<V, A> {
    public:
        typedef _Rb_tree_node_base* _Base_ptr;
        typedef _Node* _Link_type;
        typedef _Rb_tree_iterator<V> iterator;

        size_t _M_node_count;
        Compare _M_key_compare;

        _Rb_tree( const Compare& InCompare, const A& Allocator )
            : _Rb_tree_base<V, A>( Allocator )
            , _M_node_count( 0 )
            , _M_key_compare( InCompare )
        {
            _M_empty_initialize();
        }

        _Rb_tree( const _Rb_tree& Other )
            : _Rb_tree_base<V, A>( Other.get_allocator() )
            , _M_node_count( 0 )
            , _M_key_compare( Other._M_key_compare )
        {
            if ( Other._M_root() == 0 ) {
                _M_empty_initialize();
            } else {
                _S_color( _M_header._M_data ) = _S_rb_tree_red;
                _M_root() = _M_copy( Other._M_root(), _M_header._M_data );
                _M_leftmost() = _S_minimum( _M_root() );
                _M_rightmost() = _S_maximum( _M_root() );
            }
            _M_node_count = Other._M_node_count;
        }

        ~_Rb_tree()
        {
            clear();
        }

        // _M_copy: copies a subtree; only the right branches recurse.
        _Link_type _M_copy( _Link_type From, _Link_type Parent )
        {
            _Link_type Top = _M_clone_node( From );

            Top->_M_parent = Parent;
            try {
                if ( From->_M_right != 0 ) {
                    Top->_M_right = _M_copy( _S_right( From ), Top );
                }
                Parent = Top;
                From = _S_left( From );
                while ( From != 0 ) {
                    _Link_type Copy = _M_clone_node( From );

                    Parent->_M_left = Copy;
                    Copy->_M_parent = Parent;
                    if ( From->_M_right != 0 ) {
                        Copy->_M_right = _M_copy( _S_right( From ), Copy );
                    }
                    Parent = Copy;
                    From = _S_left( From );
                }
            } catch ( ... ) {
                _M_erase( Top );
                throw;
            }
            return Top;
        }

        _Link_type _M_clone_node( _Link_type Node )
        {
            _Link_type Copy = _M_create_node( Node->_M_value_field );

            Copy->_M_color = Node->_M_color;
            Copy->_M_left = 0;
            Copy->_M_right = 0;
            return Copy;
        }

        static bool& __cdecl _S_color( _Link_type Node )
        {
            return Node->_M_color;
        }

        static _Link_type __cdecl _S_minimum( _Link_type Node )
        {
            return (_Link_type)_Rb_tree_node_base::_S_minimum( Node );
        }

        static _Link_type __cdecl _S_maximum( _Link_type Node )
        {
            return (_Link_type)_Rb_tree_node_base::_S_maximum( Node );
        }

        void _M_empty_initialize()
        {
            _M_header._M_data->_M_color = _S_rb_tree_red;
            _M_root() = 0;
            _M_leftmost() = _M_header._M_data;
            _M_rightmost() = _M_header._M_data;
        }

        _Link_type& _M_root() const
        {
            return (_Link_type&)_M_header._M_data->_M_parent;
        }

        _Link_type& _M_leftmost() const
        {
            return (_Link_type&)_M_header._M_data->_M_left;
        }

        _Link_type& _M_rightmost() const
        {
            return (_Link_type&)_M_header._M_data->_M_right;
        }

        static _Link_type& __cdecl _S_left( _Link_type Node )
        {
            return (_Link_type&)Node->_M_left;
        }

        static _Link_type& __cdecl _S_right( _Link_type Node )
        {
            return (_Link_type&)Node->_M_right;
        }

        _Link_type _M_create_node( const V& Value )
        {
            _Link_type Created = _M_header.allocate( 1 );

            try {
                _Construct( &Created->_M_value_field, Value );
            } catch ( ... ) {
                _M_header.deallocate( Created, 1 );
                throw;
            }
            return Created;
        }

        pair<iterator, bool> insert_unique( const V& Value );
        void _M_erase( _Link_type Node );

        void clear()
        {
            if ( _M_node_count != 0 ) {
                _M_erase( _M_root() );
                _M_leftmost() = _M_header._M_data;
                _M_root() = 0;
                _M_rightmost() = _M_header._M_data;
                _M_node_count = 0;
            }
        }
    };

    template <class K, class T, class Compare, class A>
    class map {
    public:
        typedef pair<const K, T> value_type;
        typedef _Rb_tree<K, value_type, _Select1st<value_type>, Compare, A> _Rep_type;
        typedef typename _Rep_type::iterator iterator;

        _Rep_type _M_t;

        map()
            : _M_t( Compare(), A() )
        {
        }

        pair<iterator, bool> insert( const value_type& Value )
        {
            return _M_t.insert_unique( Value );
        }
    };
}

namespace ExtAlloc {
    // map: the container with the library's own new and delete.
    template <class K, class T, class Compare = _STL::less<K> >
    class map : public _STL::map<K, T, Compare, Allocator<_STL::pair<const K, T> > >,
        public virtual OverrideAllocOperators {
    public:
        map()
        {
        }

        map( const map& Other )
            : _STL::map<K, T, Compare, Allocator<_STL::pair<const K, T> > >( Other )
        {
        }

        ~map()
        {
        }
    };
}

namespace _STL {
    // _Destroy: takes down the elements of a range.
    template <class I>
    inline void __destroy_aux( I First, I Last )
    {
        for ( ; First != Last; ++First ) {
            _Destroy( &*First );
        }
    }

    template <class I>
    inline void __destroy( I First, I Last )
    {
        __destroy_aux( First, Last );
    }

    template <class T>
    inline void _Destroy( T* First, T* Last )
    {
        __destroy( First, Last );
    }

    // __uninitialized_copy: copies elements into storage that holds none yet.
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

    // __uninitialized_fill_n: the same with copies of one value.
    template <class I, class Size, class T>
    inline I __uninitialized_fill_n( I First, Size Count, const T& Value, const __false_type& )
    {
        I Current = First;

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
                    _M_start, _M_end_of_storage._M_data - _M_start );
            }
        }

        T* _M_start;
        T* _M_finish;
        _STLP_alloc_proxy<T*, T, A> _M_end_of_storage;
    };

    template <class T, class A>
    class vector : public _Vector_base<T, A> {
    public:
        typedef T* iterator;
        typedef const T* const_iterator;

        explicit vector( const A& Allocator = A() )
            : _Vector_base<T, A>( Allocator )
        {
        }

        ~vector()
        {
            _Destroy( _M_start, _M_finish );
        }

        iterator begin()
        {
            return _M_start;
        }

        iterator end()
        {
            return _M_finish;
        }

        size_t size() const
        {
            return size_t( _M_finish - _M_start );
        }

        void push_back( const T& Value )
        {
            if ( _M_finish != _M_end_of_storage._M_data ) {
                _Construct( _M_finish, Value );
                ++_M_finish;
            } else {
                _M_insert_overflow( _M_finish, Value, __false_type(), 1UL, true );
            }
        }

    protected:
        // _M_insert_overflow: moves to larger storage and adds the new elements on the way.
        void _M_insert_overflow( T* Position, const T& Value, const __false_type&,
            size_t FillLength, bool bAtEnd = false )
        {
            const size_t OldSize = size();
            const size_t Length = OldSize + max( OldSize, FillLength );
            T* NewStart = _M_end_of_storage.allocate( Length );
            T* NewFinish = NewStart;

            try {
                NewFinish = __uninitialized_copy( _M_start, Position, NewStart, __false_type() );
                if ( FillLength == 1 ) {
                    _Construct( NewFinish, Value );
                    ++NewFinish;
                } else {
                    NewFinish = __uninitialized_fill_n(
                        NewFinish, FillLength, Value, __false_type() );
                }
                if ( !bAtEnd ) {
                    NewFinish = __uninitialized_copy(
                        Position, _M_finish, NewFinish, __false_type() );
                }
            } catch ( ... ) {
                _Destroy( NewStart, NewFinish );
                _M_end_of_storage.deallocate( NewStart, Length );
                throw;
            }
            _M_clear();
            _M_set( NewStart, NewFinish, NewStart + Length );
        }

        void _M_clear()
        {
            _Destroy( _M_start, _M_finish );
            _M_end_of_storage.deallocate( _M_start, _M_end_of_storage._M_data - _M_start );
        }

        void _M_set( T* Start, T* Finish, T* EndOfStorage )
        {
            _M_start = Start;
            _M_finish = Finish;
            _M_end_of_storage._M_data = EndOfStorage;
        }
    };
}

namespace ExtAlloc {
    // vector: the container with the library's own new and delete.
    template <class T>
    class vector : public _STL::vector<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        vector()
        {
        }
    };
}

#endif
