// versus_stlport_tree.h -- STLport's red-black tree and the map built on it
//
// Included by versus_stlport_containers.h. Written after STLport 4.5.

#ifndef VERSUS_STLPORT_TREE_H
#define VERSUS_STLPORT_TREE_H

namespace _STL {
    enum { _S_rb_tree_red = false, _S_rb_tree_black = true };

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
        static _Rb_tree_node_base* __cdecl _M_increment( _Rb_tree_node_base* Node );
        static _Rb_tree_node_base* __cdecl _M_decrement( _Rb_tree_node_base* Node );
        static void __cdecl _Rotate_left( _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root );
        static void __cdecl _Rotate_right( _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root );
        static void __cdecl _Rebalance( _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root );
        static _Rb_tree_node_base* __cdecl _Rebalance_for_erase( _Rb_tree_node_base* Node,
            _Rb_tree_node_base*& Root, _Rb_tree_node_base*& Leftmost,
            _Rb_tree_node_base*& Rightmost );
    };

    typedef _Rb_global<bool> _Rb_global_inst;

    // _Rb_global::_M_increment: the next node in order.
    template <class Dummy>
    _Rb_tree_node_base* __cdecl _Rb_global<Dummy>::_M_increment( _Rb_tree_node_base* Node )
    {
        if ( Node->_M_right != 0 ) {
            Node = Node->_M_right;
            while ( Node->_M_left != 0 ) {
                Node = Node->_M_left;
            }
        } else {
            _Rb_tree_node_base* Parent = Node->_M_parent;

            while ( Node == Parent->_M_right ) {
                Node = Parent;
                Parent = Parent->_M_parent;
            }
            // A one-node tree whose root is the leftmost node has already come to the header.
            if ( Node->_M_right != Parent ) {
                Node = Parent;
            }
        }
        return Node;
    }

    // _Rb_global::_M_decrement: the node before in order.
    template <class Dummy>
    _Rb_tree_node_base* __cdecl _Rb_global<Dummy>::_M_decrement( _Rb_tree_node_base* Node )
    {
        if ( Node->_M_color == _S_rb_tree_red && Node->_M_parent->_M_parent == Node ) {
            Node = Node->_M_right;
        } else if ( Node->_M_left != 0 ) {
            _Rb_tree_node_base* Before = Node->_M_left;

            while ( Before->_M_right != 0 ) {
                Before = Before->_M_right;
            }
            Node = Before;
        } else {
            _Rb_tree_node_base* Parent = Node->_M_parent;

            while ( Node == Parent->_M_left ) {
                Node = Parent;
                Parent = Parent->_M_parent;
            }
            Node = Parent;
        }
        return Node;
    }

    // _Rb_global::_Rotate_left and _Rotate_right: turn a node with the child on one side.
    template <class Dummy>
    inline void __cdecl _Rb_global<Dummy>::_Rotate_left(
        _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root )
    {
        _Rb_tree_node_base* Child = Node->_M_right;

        Node->_M_right = Child->_M_left;
        if ( Child->_M_left != 0 ) {
            Child->_M_left->_M_parent = Node;
        }
        Child->_M_parent = Node->_M_parent;
        if ( Node == Root ) {
            Root = Child;
        } else if ( Node == Node->_M_parent->_M_left ) {
            Node->_M_parent->_M_left = Child;
        } else {
            Node->_M_parent->_M_right = Child;
        }
        Child->_M_left = Node;
        Node->_M_parent = Child;
    }

    template <class Dummy>
    inline void __cdecl _Rb_global<Dummy>::_Rotate_right(
        _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root )
    {
        _Rb_tree_node_base* Child = Node->_M_left;

        Node->_M_left = Child->_M_right;
        if ( Child->_M_right != 0 ) {
            Child->_M_right->_M_parent = Node;
        }
        Child->_M_parent = Node->_M_parent;
        if ( Node == Root ) {
            Root = Child;
        } else if ( Node == Node->_M_parent->_M_right ) {
            Node->_M_parent->_M_right = Child;
        } else {
            Node->_M_parent->_M_left = Child;
        }
        Child->_M_right = Node;
        Node->_M_parent = Child;
    }

    // FAKEMATCH: the original is _Rotate_right itself. _M_insert inlines the first two of the four
    // rotations; written plainly the compiler takes only the first.
    __forceinline void __cdecl _Rotate_right_inline(
        _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root )
    {
        _Rb_tree_node_base* Child = Node->_M_left;

        Node->_M_left = Child->_M_right;
        if ( Child->_M_right != 0 ) {
            Child->_M_right->_M_parent = Node;
        }
        Child->_M_parent = Node->_M_parent;
        if ( Node == Root ) {
            Root = Child;
        } else if ( Node == Node->_M_parent->_M_right ) {
            Node->_M_parent->_M_right = Child;
        } else {
            Node->_M_parent->_M_left = Child;
        }
        Child->_M_right = Node;
        Node->_M_parent = Child;
    }

    // _Rb_global::_Rebalance: restores the colour rules above a new node.
    template <class Dummy>
    void __cdecl _Rb_global<Dummy>::_Rebalance(
        _Rb_tree_node_base* Node, _Rb_tree_node_base*& Root )
    {
        Node->_M_color = _S_rb_tree_red;
        while ( Node != Root && Node->_M_parent->_M_color == _S_rb_tree_red ) {
            if ( Node->_M_parent == Node->_M_parent->_M_parent->_M_left ) {
                _Rb_tree_node_base* Uncle = Node->_M_parent->_M_parent->_M_right;

                if ( Uncle && Uncle->_M_color == _S_rb_tree_red ) {
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Uncle->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    Node = Node->_M_parent->_M_parent;
                } else {
                    if ( Node == Node->_M_parent->_M_right ) {
                        Node = Node->_M_parent;
                        _Rotate_left( Node, Root );
                    }
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    _Rotate_right_inline( Node->_M_parent->_M_parent, Root );
                }
            } else {
                _Rb_tree_node_base* Uncle = Node->_M_parent->_M_parent->_M_left;

                if ( Uncle && Uncle->_M_color == _S_rb_tree_red ) {
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Uncle->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    Node = Node->_M_parent->_M_parent;
                } else {
                    if ( Node == Node->_M_parent->_M_left ) {
                        Node = Node->_M_parent;
                        _Rotate_right( Node, Root );
                    }
                    Node->_M_parent->_M_color = _S_rb_tree_black;
                    Node->_M_parent->_M_parent->_M_color = _S_rb_tree_red;
                    _Rotate_left( Node->_M_parent->_M_parent, Root );
                }
            }
        }
        Root->_M_color = _S_rb_tree_black;
    }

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

        bool operator==( const _Rb_tree_base_iterator& Other ) const
        {
            return _M_node == Other._M_node;
        }

        bool operator!=( const _Rb_tree_base_iterator& Other ) const
        {
            return _M_node != Other._M_node;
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

        V* operator->() const
        {
            return &( operator*() );
        }

        _Self& operator++()
        {
            _M_node = _Rb_global_inst::_M_increment( _M_node );
            return *this;
        }

        _Self operator++( int )
        {
            _Self Before = *this;

            _M_node = _Rb_global_inst::_M_increment( _M_node );
            return Before;
        }

        _Self& operator--()
        {
            _M_node = _Rb_global_inst::_M_decrement( _M_node );
            return *this;
        }
    };

    inline bidirectional_iterator_tag iterator_category( const _Rb_tree_base_iterator& )
    {
        return bidirectional_iterator_tag();
    }

    // distance: how many steps lead from one iterator to another.
    template <class I>
    inline int __distance( const I& First, const I& Last, const input_iterator_tag& )
    {
        int Count = 0;
        I Current( First );

        while ( Current != Last ) {
            ++Current;
            ++Count;
        }
        return Count;
    }

    template <class I>
    inline int distance( const I& First, const I& Last )
    {
        return __distance( First, Last, iterator_category( First ) );
    }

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

        ~_Rb_tree()
        {
            clear();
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

        iterator end()
        {
            return iterator( _M_header._M_data );
        }

        bool empty() const
        {
            return _M_node_count == 0;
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
        void _M_erase( _Link_type Node );

        void erase( iterator Position )
        {
            _Link_type Node = (_Link_type)_Rb_global_inst::_Rebalance_for_erase( Position._M_node,
                _M_header._M_data->_M_parent, _M_header._M_data->_M_left,
                _M_header._M_data->_M_right );

            _Destroy( &Node->_M_value_field );
            _M_header.deallocate( Node, 1 );
            --_M_node_count;
        }

        void erase( iterator First, iterator Last );

        size_t erase( const K& Key )
        {
            pair<iterator, iterator> Range = equal_range( Key );
            size_t Count = distance( Range.first, Range.second );

            erase( Range.first, Range.second );
            return Count;
        }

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

        _Link_type _M_find( const K& Key ) const
        {
            _Link_type Found = _M_header._M_data;
            _Link_type Current = _M_root();

            while ( Current != 0 ) {
                if ( !_M_key_compare( _S_key( Current ), Key ) ) {
                    Found = Current;
                    Current = _S_left( Current );
                } else {
                    Current = _S_right( Current );
                }
            }
            if ( Found == _M_header._M_data || _M_key_compare( Key, _S_key( Found ) ) ) {
                Found = _M_header._M_data;
            }
            return Found;
        }

        _Link_type _M_lower_bound( const K& Key ) const
        {
            _Link_type Found = _M_header._M_data;
            _Link_type Current = _M_root();

            while ( Current != 0 ) {
                if ( !_M_key_compare( _S_key( Current ), Key ) ) {
                    Found = Current;
                    Current = _S_left( Current );
                } else {
                    Current = _S_right( Current );
                }
            }
            return Found;
        }

        _Link_type _M_upper_bound( const K& Key ) const
        {
            _Link_type Found = _M_header._M_data;
            _Link_type Current = _M_root();

            while ( Current != 0 ) {
                if ( _M_key_compare( Key, _S_key( Current ) ) ) {
                    Found = Current;
                    Current = _S_left( Current );
                } else {
                    Current = _S_right( Current );
                }
            }
            return Found;
        }

        iterator find( const K& Key )
        {
            return iterator( _M_find( Key ) );
        }

        iterator lower_bound( const K& Key )
        {
            return iterator( _M_lower_bound( Key ) );
        }

        iterator upper_bound( const K& Key )
        {
            return iterator( _M_upper_bound( Key ) );
        }

        pair<iterator, iterator> equal_range( const K& Key )
        {
            return pair<iterator, iterator>( lower_bound( Key ), upper_bound( Key ) );
        }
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

    // _Rb_tree::_M_erase: frees a subtree without rebalancing.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    void _Rb_tree<K, V, KeyOfValue, Compare, A>::_M_erase( _Link_type Node )
    {
        while ( Node != 0 ) {
            _Link_type Left;

            _M_erase( _S_right( Node ) );
            Left = _S_left( Node );
            _Destroy( &Node->_M_value_field );
            _M_header.deallocate( Node, 1 );
            Node = Left;
        }
    }

    template <class K, class V, class KeyOfValue, class Compare, class A>
    void _Rb_tree<K, V, KeyOfValue, Compare, A>::erase( iterator First, iterator Last )
    {
        if ( First == begin() && Last == end() ) {
            clear();
        } else {
            while ( First != Last ) {
                erase( First++ );
            }
        }
    }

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

        iterator begin()
        {
            return _M_t.begin();
        }

        iterator end()
        {
            return _M_t.end();
        }

        bool empty() const
        {
            return _M_t.empty();
        }

        pair<iterator, bool> insert( const value_type& Value )
        {
            return _M_t.insert_unique( Value );
        }

        void erase( iterator Position )
        {
            _M_t.erase( Position );
        }

        size_t erase( const K& Key )
        {
            return _M_t.erase( Key );
        }

        void clear()
        {
            _M_t.clear();
        }

        iterator find( const K& Key )
        {
            return _M_t.find( Key );
        }
    };
}

#endif
