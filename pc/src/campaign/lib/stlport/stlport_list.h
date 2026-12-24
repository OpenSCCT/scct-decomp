// stlport_list.h -- STLport's list, a ring of nodes
//
// Written after STLport 4.5, see lib/stlport/stlport_memory.h.

#ifndef CAMPAIGN_LIB_STLPORT_STLPORT_LIST_H
#define CAMPAIGN_LIB_STLPORT_STLPORT_LIST_H

#include "stlport_memory.h"

namespace _STL {
    struct _List_node_base {
        _List_node_base* _M_next;
        _List_node_base* _M_prev;
    };

    template <class T>
    struct _List_node : public _List_node_base {
        T _M_data;
    };

    struct _List_iterator_base {
        _List_node_base* _M_node;

        _List_iterator_base( _List_node_base* Node )
            : _M_node( Node )
        {
        }

        _List_iterator_base()
        {
        }

        void _M_incr()
        {
            _M_node = _M_node->_M_next;
        }

        void _M_decr()
        {
            _M_node = _M_node->_M_prev;
        }

        bool operator==( const _List_iterator_base& Other ) const
        {
            return _M_node == Other._M_node;
        }

        bool operator!=( const _List_iterator_base& Other ) const
        {
            return _M_node != Other._M_node;
        }
    };

    template <class T, class Traits>
    struct _List_iterator : public _List_iterator_base {
        typedef _List_iterator<T, _Nonconst_traits<T> > iterator;
        typedef _List_iterator<T, Traits> _Self;
        typedef typename Traits::reference reference;
        typedef _List_node<T> _Node;

        _List_iterator( _Node* Node )
            : _List_iterator_base( Node )
        {
        }

        _List_iterator()
        {
        }

        _List_iterator( const iterator& Other )
            : _List_iterator_base( Other._M_node )
        {
        }

        reference operator*() const
        {
            return ( (_Node*)_M_node )->_M_data;
        }

        _Self& operator++()
        {
            _M_incr();
            return *this;
        }

        _Self operator++( int )
        {
            _Self Before = *this;

            _M_incr();
            return Before;
        }

        _Self& operator--()
        {
            _M_decr();
            return *this;
        }

        _Self operator--( int )
        {
            _Self Before = *this;

            _M_decr();
            return Before;
        }
    };

    inline bidirectional_iterator_tag __cdecl iterator_category( const _List_iterator_base& )
    {
        return bidirectional_iterator_tag();
    }

    // _List_base: the ring of nodes; the header node carries no value.
    template <class T, class A>
    class _List_base {
    public:
        typedef _List_node<T> _Node;
        typedef ExtAlloc::Allocator<_Node> _Node_allocator;
        typedef A allocator_type;

        allocator_type get_allocator() const
        {
            return __stl_alloc_rebind( (const _Node_allocator&)_M_node, (T*)0 );
        }

        _List_base( const allocator_type& Allocator )
            : _M_node( __stl_alloc_rebind( Allocator, (_Node*)0 ), (_Node*)0 )
        {
            _Node* Created = _M_node.allocate( 1 );

            Created->_M_next = Created;
            Created->_M_prev = Created;
            _M_node._M_data = Created;
        }

        ~_List_base()
        {
            clear();
            _M_node.deallocate( _M_node._M_data, 1 );
        }

        void clear();

        _STLP_alloc_proxy<_Node*, _Node, _Node_allocator> _M_node;
    };

    template <class T, class A>
    void _List_base<T, A>::clear()
    {
        _Node* Current = (_Node*)_M_node._M_data->_M_next;

        while ( Current != _M_node._M_data ) {
            _Node* Unlinked = Current;

            Current = (_Node*)Current->_M_next;
            _Destroy( &Unlinked->_M_data );
            _M_node.deallocate( Unlinked, 1 );
        }
        _M_node._M_data->_M_next = _M_node._M_data;
        _M_node._M_data->_M_prev = _M_node._M_data;
    }

    template <class T, class A>
    class list : public _List_base<T, A> {
    public:
        typedef list<T, A> _Self;
        typedef _List_iterator<T, _Nonconst_traits<T> > iterator;
        typedef _List_iterator<T, _Const_traits<T> > const_iterator;

        explicit list( const A& Allocator = A() )
            : _List_base<T, A>( Allocator )
        {
        }

        list( const _Self& Other )
            : _List_base<T, A>( Other.get_allocator() )
        {
            insert( begin(), Other.begin(), Other.end() );
        }

        ~list()
        {
        }

        iterator begin()
        {
            return iterator( (_Node*)( _M_node._M_data->_M_next ) );
        }

        const_iterator begin() const
        {
            return const_iterator( (_Node*)( _M_node._M_data->_M_next ) );
        }

        iterator end()
        {
            return _M_node._M_data;
        }

        const_iterator end() const
        {
            return _M_node._M_data;
        }

        bool empty() const
        {
            return _M_node._M_data->_M_next == _M_node._M_data;
        }

        size_t size() const
        {
            size_t Count = distance( begin(), end() );

            return Count;
        }

        T& front()
        {
            return ( (_Node*)_M_node._M_data->_M_next )->_M_data;
        }

        const T& front() const
        {
            return ( (_Node*)_M_node._M_data->_M_next )->_M_data;
        }

        T& back()
        {
            return *( --end() );
        }

        const T& back() const
        {
            return *( --end() );
        }

        iterator insert( iterator Position, const T& Value )
        {
            _Node* Created = _M_create_node( Value );
            _List_node_base* Next = Position._M_node;
            _List_node_base* Previous = Next->_M_prev;

            Created->_M_next = Next;
            Created->_M_prev = Previous;
            Previous->_M_next = Created;
            Next->_M_prev = Created;
            return Created;
        }

        template <class I>
        void insert( iterator Position, I First, I Last )
        {
            typedef typename _Is_integer<I>::_Integral _Integral;

            _M_insert_dispatch( Position, First, Last, _Integral() );
        }

        template <class I>
        void _M_insert_dispatch( iterator Position, I First, I Last, const __false_type& )
        {
            for ( ; First != Last; ++First ) {
                insert( Position, *First );
            }
        }

        void push_front( const T& Value )
        {
            insert( begin(), Value );
        }

        void push_back( const T& Value )
        {
            insert( end(), Value );
        }

        iterator erase( iterator Position )
        {
            _List_node_base* Next = Position._M_node->_M_next;
            _List_node_base* Previous = Position._M_node->_M_prev;
            _Node* Unlinked = (_Node*)Position._M_node;

            Previous->_M_next = Next;
            Next->_M_prev = Previous;
            _Destroy( &Unlinked->_M_data );
            _M_node.deallocate( Unlinked, 1 );
            return iterator( (_Node*)Next );
        }

        iterator erase( iterator First, iterator Last )
        {
            while ( First != Last ) {
                erase( First++ );
            }
            return Last;
        }

        void pop_front()
        {
            erase( begin() );
        }

        void pop_back()
        {
            iterator Last = end();

            erase( --Last );
        }

    protected:
        _Node* _M_create_node( const T& Value )
        {
            _Node* Created = _M_node.allocate( 1 );

            try {
                _Construct( &Created->_M_data, Value );
            } catch ( ... ) {
                _M_node.deallocate( Created, 1 );
                throw;
            }
            return Created;
        }
    };
}

namespace ExtAlloc {
    // list: STLport's, with the library's own new and delete.
    template <class T>
    class list : public _STL::list<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        list()
        {
        }
    };
}

#endif
