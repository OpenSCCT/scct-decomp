// versus_stlport_containers.h -- STLport's list and map as the ubi.com library derives from them
//
// Written after STLport 4.5. The type information of the image names the namespaces, the
// templates, the allocator and clPointerList; the names of its members are invented.

#ifndef VERSUS_STLPORT_CONTAINERS_H
#define VERSUS_STLPORT_CONTAINERS_H

#include "versus_stlport_string.h"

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

    template <class T>
    struct _List_iterator : public _List_iterator_base {
        typedef _List_iterator<T> _Self;
        typedef _List_node<T> _Node;

        _List_iterator( _Node* Node )
            : _List_iterator_base( Node )
        {
        }

        _List_iterator()
        {
        }

        _List_iterator( const _Self& Other )
            : _List_iterator_base( Other._M_node )
        {
        }

        T& operator*() const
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
    };

    // _List_base: the ring of nodes; the header node carries no value.
    template <class T, class A>
    class _List_base {
    public:
        typedef _List_node<T> _Node;
        typedef ExtAlloc::Allocator<_Node> _Node_allocator;

        _List_base( const A& Allocator )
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
            _Node* Node = Current;

            Current = (_Node*)Current->_M_next;
            _Destroy( &Node->_M_data );
            _M_node.deallocate( Node, 1 );
        }
        _M_node._M_data->_M_next = _M_node._M_data;
        _M_node._M_data->_M_prev = _M_node._M_data;
    }

    template <class T, class A>
    class list : public _List_base<T, A> {
    public:
        typedef _List_iterator<T> iterator;

        explicit list( const A& Allocator = A() )
            : _List_base<T, A>( Allocator )
        {
        }

        ~list()
        {
        }

        iterator begin()
        {
            return iterator( (_Node*)_M_node._M_data->_M_next );
        }

        iterator end()
        {
            return iterator( _M_node._M_data );
        }

        bool empty() const
        {
            return _M_node._M_data->_M_next == _M_node._M_data;
        }

        T& front()
        {
            return *begin();
        }

        T& back()
        {
            return *( --end() );
        }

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

        iterator insert( iterator Position, const T& Value )
        {
            _Node* Created = _M_create_node( Value );
            _List_node_base* Next = Position._M_node;
            _List_node_base* Previous = Next->_M_prev;

            Created->_M_next = Next;
            Created->_M_prev = Previous;
            Previous->_M_next = Created;
            Next->_M_prev = Created;
            return iterator( Created );
        }

        void push_back( const T& Value )
        {
            insert( end(), Value );
        }

        iterator erase( iterator Position )
        {
            _List_node_base* Next = Position._M_node->_M_next;
            _List_node_base* Previous = Position._M_node->_M_prev;
            _Node* Node = (_Node*)Position._M_node;

            Previous->_M_next = Next;
            Next->_M_prev = Previous;
            _Destroy( &Node->_M_data );
            _M_node.deallocate( Node, 1 );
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
    };
}

#include "versus_stlport_tree.h"

namespace ExtAlloc {
    // list and map: the containers with the library's own new and delete.
    template <class T>
    class list : public _STL::list<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        list()
        {
        }
    };

    template <class K, class T, class Compare = _STL::less<K> >
    class map : public _STL::map<K, T, Compare, Allocator<_STL::pair<const K, T> > >,
        public virtual OverrideAllocOperators {
    public:
        map()
        {
        }
    };
}

// clPointerList: a list that owns the objects its elements point at.
template <class T>
class clPointerList : public ExtAlloc::list<T> {
public:
    typedef _STL::_List_iterator<T> iterator;

    clPointerList()
    {
    }

    virtual ~clPointerList()
    {
        RemoveAll();
    }

    virtual void RemoveAll()
    {
        Erase( begin(), end() );
    }

    virtual void RemoveFirst()
    {
        if ( begin() != end() ) {
            delete front();
            pop_front();
        }
    }

    virtual void RemoveLast()
    {
        if ( begin() != end() ) {
            delete back();
            pop_back();
        }
    }

    virtual iterator Erase( iterator Position )
    {
        if ( Position != end() ) {
            delete *Position;
        }
        return erase( Position );
    }

    virtual iterator Erase( iterator First, iterator Last )
    {
        for ( iterator Position = First; Position != Last && Position != end(); ++Position ) {
            delete *Position;
        }
        return erase( First, Last );
    }
};

#endif
