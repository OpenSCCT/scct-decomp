// versus_ubi_key_server_node.cpp -- a node of the map of CD key servers, host names with ports
//
// Written after STLport 4.5. The type information of the image names the namespaces, the
// templates and the allocator. Only the members the node uses are declared.
//
// The node's unwind section is recorded from this file: its clean-up calls a __cdecl placement
// delete. The function has a record from versus_ubi_cd_key_process.cpp too, whose header leaves
// that delete's convention to the compiler switches.

#include <stddef.h>
#include <string.h>

void* __stdcall UbiAllocate( size_t Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

inline void* __cdecl operator new( size_t, void* Where )
{
    return Where;
}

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

    // __true_type: what the copying functions choose their overloads by.
    struct __true_type {
    };

    // __stl_alloc_rebind: the same allocator, for another type.
    template <class T1, class T2>
    inline ExtAlloc::Allocator<T2>& __stl_alloc_rebind(
        ExtAlloc::Allocator<T1>& Allocator, const T2* )
    {
        return (ExtAlloc::Allocator<T2>&)Allocator;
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

    // __copy_trivial: moves bytes and gives back the end of the copy.
    inline void* __copy_trivial( const void* First, const void* Last, void* Result )
    {
        return Last == First
            ? Result
            : (char*)memmove( Result, First, (const char*)Last - (const char*)First )
                + ( (const char*)Last - (const char*)First );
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

    // _Destroy: takes the elements of a range down; characters need no work.
    inline void _Destroy( char*, char* )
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
    };

    // _String_base: the storage of a string: first, end and end of storage.
    template <class T, class A>
    class _String_base {
    public:
        T* _M_start;
        T* _M_finish;
        _STLP_alloc_proxy<T*, T, A> _M_end_of_storage;

        void _M_allocate_block( size_t Count );

        void _M_deallocate_block()
        {
            _M_end_of_storage.deallocate( _M_start, _M_end_of_storage._M_data - _M_start );
        }

        _String_base( const A& Allocator )
            : _M_start( 0 )
            , _M_finish( 0 )
            , _M_end_of_storage( Allocator, (T*)0 )
        {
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
        typedef A allocator_type;

        allocator_type get_allocator() const
        {
            return (const allocator_type&)_M_end_of_storage;
        }

        basic_string( const T* Text, const allocator_type& Allocator = allocator_type() )
            : _String_base<T, A>( Allocator )
        {
            _M_range_initialize( Text, Text + Traits::length( Text ) );
        }

        basic_string( const _Self& Other )
            : _String_base<T, A>( Other.get_allocator() )
        {
            _M_range_initialize( Other._M_start, Other._M_finish );
        }

        ~basic_string()
        {
            _Destroy( _M_start, _M_finish + 1 );
        }

        const T* begin() const
        {
            return _M_start;
        }

        const T* end() const
        {
            return _M_finish;
        }

        static int __cdecl _M_compare(
            const T* First1, const T* Last1, const T* First2, const T* Last2 );

    private:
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

    template <class T, class Traits, class A>
    inline bool __cdecl operator<(
        const basic_string<T, Traits, A>& First, const basic_string<T, Traits, A>& Second )
    {
        return basic_string<T, Traits, A>::_M_compare(
                   First.begin(), First.end(), Second.begin(), Second.end() )
            < 0;
    }

    // _Construct: makes a value in storage that holds none.
    template <class T1, class T2>
    inline void _Construct( T1* Where, const T2& Value )
    {
        new ( Where ) T1( Value );
    }

    template <class T1, class T2>
    struct pair {
        typedef T1 first_type;
        typedef T2 second_type;

        T1 first;
        T2 second;

        pair( const T1& First, const T2& Second )
            : first( First )
            , second( Second )
        {
        }

        pair( const pair<T1, T2>& Other )
            : first( Other.first )
            , second( Other.second )
        {
        }
    };

    // _Select1st: what a map takes its keys with.
    template <class P>
    struct _Select1st {
        const typename P::first_type& operator()( const P& Value ) const
        {
            return Value.first;
        }
    };

    template <class T>
    struct less {
        bool operator()( const T& First, const T& Second ) const
        {
            return First < Second;
        }
    };

    struct _Rb_tree_node_base {
        bool _M_color;
        _Rb_tree_node_base* _M_parent;
        _Rb_tree_node_base* _M_left;
        _Rb_tree_node_base* _M_right;
    };

    template <class V>
    struct _Rb_tree_node : public _Rb_tree_node_base {
        V _M_value_field;
    };

    // _Rb_global: the operations that need no knowledge of the value.
    template <class Dummy>
    class _Rb_global {
    public:
        static _Rb_tree_node_base* __cdecl _M_decrement( _Rb_tree_node_base* Node );
        static void __cdecl _Rebalance( _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root );
    };

    typedef _Rb_global<bool> _Rb_global_inst;

    struct _Rb_tree_base_iterator {
        _Rb_tree_node_base* _M_node;

        _Rb_tree_base_iterator( _Rb_tree_node_base* Node )
            : _M_node( Node )
        {
        }

        bool operator==( const _Rb_tree_base_iterator& Other ) const
        {
            return _M_node == Other._M_node;
        }
    };

    template <class V>
    struct _Rb_tree_iterator : public _Rb_tree_base_iterator {
        typedef _Rb_tree_iterator<V> _Self;
        typedef _Rb_tree_node<V>* _Link_type;

        _Rb_tree_iterator( _Link_type Node )
            : _Rb_tree_base_iterator( Node )
        {
        }

        _Rb_tree_iterator( const _Self& Other )
            : _Rb_tree_base_iterator( Other._M_node )
        {
        }

        _Self& operator--()
        {
            _M_node = _Rb_global_inst::_M_decrement( _M_node );
            return *this;
        }
    };

    // _Rb_tree_base: the header node, which stands for the end of the tree.
    template <class V, class A>
    class _Rb_tree_base {
    public:
        typedef _Rb_tree_node<V> _Node;
        typedef ExtAlloc::Allocator<_Node> _Node_allocator;

        _STLP_alloc_proxy<_Node*, _Node, _Node_allocator> _M_header;
    };

    // _Rb_tree: the tree under the library's sets and maps.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    class _Rb_tree : public _Rb_tree_base<V, A> {
    public:
        typedef _Rb_tree_node_base* _Base_ptr;
        typedef _Node* _Link_type;
        typedef _Rb_tree_iterator<V> iterator;

        size_t _M_node_count;
        Compare _M_key_compare;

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

        static _Link_type& __cdecl _S_parent( _Link_type Node )
        {
            return (_Link_type&)Node->_M_parent;
        }

        static V& __cdecl _S_value( _Link_type Node )
        {
            return Node->_M_value_field;
        }

        static const K& __cdecl _S_key( _Link_type Node )
        {
            return KeyOfValue()( _S_value( Node ) );
        }

        static const K& __cdecl _S_key( _Base_ptr Node )
        {
            return KeyOfValue()( _S_value( (_Link_type)Node ) );
        }

        iterator begin()
        {
            return iterator( _M_leftmost() );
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

        iterator _M_insert( _Base_ptr Child, _Base_ptr Parent, const V& Value, _Base_ptr Hint = 0 );
        pair<iterator, bool> insert_unique( const V& Value );
    };

    // _Rb_tree::_M_insert: hangs a new node under Parent and rebalances.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    _Rb_tree_iterator<V> _Rb_tree<K, V, KeyOfValue, Compare, A>::_M_insert(
        _Base_ptr InChild, _Base_ptr InParent, const V& Value, _Base_ptr InHint )
    {
        _Link_type Hint = (_Link_type)InHint;
        _Link_type Child = (_Link_type)InChild;
        _Link_type Parent = (_Link_type)InParent;
        _Link_type Created;

        if ( Parent == _M_header._M_data
            || ( Hint == 0
                && ( Child != 0 || _M_key_compare( KeyOfValue()( Value ), _S_key( Parent ) ) ) ) ) {
            Created = _M_create_node( Value );
            _S_left( Parent ) = Created;
            if ( Parent == _M_header._M_data ) {
                _M_root() = Created;
                _M_rightmost() = Created;
            } else if ( Parent == _M_leftmost() ) {
                _M_leftmost() = Created;
            }
        } else {
            Created = _M_create_node( Value );
            _S_right( Parent ) = Created;
            if ( Parent == _M_rightmost() ) {
                _M_rightmost() = Created;
            }
        }
        _S_parent( Created ) = Parent;
        _S_left( Created ) = 0;
        _S_right( Created ) = 0;
        _Rb_global_inst::_Rebalance( Created, _M_header._M_data->_M_parent );
        ++_M_node_count;
        return iterator( Created );
    }

    // _Rb_tree::insert_unique: adds a value unless its key is there already.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    pair<_Rb_tree_iterator<V>, bool> _Rb_tree<K, V, KeyOfValue, Compare, A>::insert_unique(
        const V& Value )
    {
        _Link_type Parent = _M_header._M_data;
        _Link_type Child = _M_root();
        bool bLess = true;

        while ( Child != 0 ) {
            Parent = Child;
            bLess = _M_key_compare( KeyOfValue()( Value ), _S_key( Child ) );
            Child = bLess ? _S_left( Child ) : _S_right( Child );
        }

        iterator Before = iterator( Parent );

        if ( bLess ) {
            if ( Before == begin() ) {
                return pair<iterator, bool>( _M_insert( Parent, Parent, Value ), true );
            } else {
                --Before;
            }
        }
        if ( _M_key_compare( _S_key( Before._M_node ), KeyOfValue()( Value ) ) ) {
            return pair<iterator, bool>( _M_insert( Child, Parent, Value ), true );
        }
        return pair<iterator, bool>( Before, false );
    }
}

// clDataText: a string of the library's allocator.
typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

// A CD key server: its host name and its port.
typedef _STL::pair<const clDataText, unsigned short> NamedPort;
typedef _STL::_Rb_tree<clDataText, NamedPort, _STL::_Select1st<NamedPort>, _STL::less<clDataText>,
    ExtAlloc::Allocator<NamedPort> > NamedPortTree;

// Scaffolding, not part of the unit: CCDKeyProcess adds a server by its name, and the compiler
// reaches the node's function through that insertion.
void AddPort( NamedPortTree& Ports, const char* Host, unsigned short Port )
{
    clDataText Name( Host );

    Ports.insert_unique( NamedPort( Name, Port ) );
}
