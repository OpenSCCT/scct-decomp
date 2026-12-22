// versus_stlport_list.h -- the STLport list the ubi.com library's queues of pointers use

#ifndef VERSUS_STLPORT_LIST_H
#define VERSUS_STLPORT_LIST_H

#include "versus_stlport_memory.h"

namespace _STL {
    template <class T>
    struct list_node {
        list_node<T>* Next;
        list_node<T>* Prev;
        T Value;
    };

    template <class T>
    struct list_iterator {
        typedef list_iterator<T> self;

        list_iterator()
        {
        }

        list_iterator( list_node<T>* InNode )
            : Node( InNode )
        {
        }

        list_iterator( const self& Other )
            : Node( Other.Node )
        {
        }

        T& operator*() const
        {
            return Node->Value;
        }

        self& operator++()
        {
            Node = Node->Next;
            return *this;
        }

        bool operator==( const self& Other ) const
        {
            return Node == Other.Node;
        }

        bool operator!=( const self& Other ) const
        {
            return Node != Other.Node;
        }

        list_node<T>* Node;
    };

    template <class T, class A>
    class list_base {
    public:
        typedef list_node<T> node;
        typedef allocator<node> node_allocator;

        list_base( const A& InAllocator )
            : Header( rebind_allocator( InAllocator, (node*)0 ), (node*)0 )
        {
            node* Created = Header.allocate( 1 );

            Created->Next = Created;
            Created->Prev = Created;
            Header.Data = Created;
        }

        ~list_base()
        {
            clear();
            put_node( Header.Data );
        }

        // put_node: gives a node back without destroying its value.
        void put_node( node* Node )
        {
            Header.deallocate( Node, 1 );
        }

        void clear();

        alloc_proxy<node*, node, node_allocator> Header;
    };

    template <class T, class A = allocator<T> >
    class list : public list_base<T, A> {
    public:
        typedef list_iterator<T> iterator;

        explicit list( const A& InAllocator = A() )
            : list_base<T, A>( InAllocator )
        {
        }

        ~list()
        {
        }

        iterator begin()
        {
            return iterator( Header.Data->Next );
        }

        iterator end()
        {
            return iterator( Header.Data );
        }

        bool empty() const
        {
            return Header.Data->Next == Header.Data;
        }

        T& front()
        {
            return Header.Data->Next->Value;
        }

        node* create_node( const T& Value );

        iterator insert( iterator Position, const T& Value )
        {
            node* Created = create_node( Value );
            node* Next = Position.Node;
            node* Prev = Next->Prev;

            Created->Next = Next;
            Created->Prev = Prev;
            Prev->Next = Created;
            Next->Prev = Created;
            return Created;
        }

        void push_back( const T& Value )
        {
            insert( end(), Value );
        }

        iterator erase( iterator Position )
        {
            node* Next = Position.Node->Next;
            node* Prev = Position.Node->Prev;

            Prev->Next = Next;
            Next->Prev = Prev;
            destroy( &Position.Node->Value );
            Header.deallocate( Position.Node, 1 );
            return iterator( Next );
        }

        void pop_front()
        {
            erase( begin() );
        }
    };

    template <class T, class A>
    void list_base<T, A>::clear()
    {
        node* Current = Header.Data->Next;

        while ( Current != Header.Data ) {
            node* Node = Current;

            Current = Current->Next;
            destroy( &Node->Value );
            Header.deallocate( Node, 1 );
        }
        Header.Data->Next = Header.Data;
        Header.Data->Prev = Header.Data;
    }

    template <class T, class A>
    list_node<T>* list<T, A>::create_node( const T& Value )
    {
        node* Created = Header.allocate( 1 );

        try {
            construct( &Created->Value, Value );
        } catch ( ... ) {
            Header.deallocate( Created, 1 );
            throw;
        }
        return Created;
    }
}

#endif
