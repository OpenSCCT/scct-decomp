// versus_ubi_group_stl.h -- the ubi.com library's list and map, with what copying a map needs
//
// versus_ubi_stl.h with the copies of Rb_tree and map, a node colour of one byte, increment as an inline
// template member and distance dispatched on the iterator's category.

#ifndef VERSUS_UBI_GROUP_STL_H
#define VERSUS_UBI_GROUP_STL_H

// The class names _STL::list, _STL::map, _List_base, _STL::pair and less, and ExtAlloc's
// Allocator, list, map and OverrideAllocOperators, are in the program's type information.
// guess: the members are written after STLport 4.5; only those this program instantiates are
// declared, and their names are STLport's without its prefixes.
typedef unsigned int size_t;

// The library's allocation functions, recorded by address elsewhere.
void* __stdcall UbiAllocate( size_t Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

inline void* operator new( size_t, void* Where )
{
    return Where;
}

inline void operator delete( void*, void* )
{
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

    // Allocator: the stateless allocator every container is given.
    template <class T>
    class Allocator {
    public:
        typedef T value_type;

        Allocator()
        {
        }

        Allocator( const Allocator<T>& )
        {
        }

        ~Allocator()
        {
        }

        T* allocate( size_t Count, const void* = 0 )
        {
            return (T*)UbiAllocate( Count * sizeof( T ) );
        }

        void deallocate( T* Memory, size_t )
        {
            UbiRelease( Memory );
        }
    };
}

namespace _STL {
    struct true_type {};
    struct false_type {};

    template <class T1, class T2>
    struct pair {
        pair()
        {
        }

        pair( const T1& A, const T2& B )
            : first( A )
            , second( B )
        {
        }

        T1 first;
        T2 second;
    };

    template <class T>
    struct less {
        bool operator()( const T& A, const T& B ) const
        {
            return A < B;
        }
    };

    // Select1st: the key of a map's value.
    template <class P, class K>
    struct Select1st {
        const K& operator()( const P& Value ) const
        {
            return Value.first;
        }
    };

    // Is_integer: tells a range of iterators from a count and a value.
    template <class T>
    struct Is_integer {
        typedef false_type Integral;
    };

    struct input_iterator_tag {};
    struct forward_iterator_tag : public input_iterator_tag {};
    struct bidirectional_iterator_tag : public forward_iterator_tag {};

    template <class I>
    inline int __cdecl distance( const I& First, const I& Last, const input_iterator_tag& )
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
    inline bidirectional_iterator_tag iterator_category( const I& )
    {
        return bidirectional_iterator_tag();
    }

    template <class I>
    inline int __cdecl distance( const I& First, const I& Last )
    {
        return distance( First, Last, iterator_category( First ) );
    }

    template <class T1, class T2>
    inline void construct( T1* Where, const T2& Value )
    {
        new ( Where ) T1( Value );
    }

    template <class T>
    inline void destroy( T* Where )
    {
        Where->~T();
    }

    // stl_alloc_rebind: the same allocator, for another type.
    template <class T1, class T2>
    inline ExtAlloc::Allocator<T2>& stl_alloc_rebind( ExtAlloc::Allocator<T1>& Allocator,
        const T2* )
    {
        return (ExtAlloc::Allocator<T2>&)Allocator;
    }

    template <class T1, class T2>
    inline const ExtAlloc::Allocator<T2>& stl_alloc_rebind(
        const ExtAlloc::Allocator<T1>& Allocator, const T2* )
    {
        return (const ExtAlloc::Allocator<T2>&)Allocator;
    }

    // alloc_proxy: a value stored together with the allocator that owns it.
    template <class V, class T, class A>
    class alloc_proxy : public A {
    public:
        alloc_proxy( const A& InAllocator, V InData )
            : A( InAllocator )
            , Data( InData )
        {
        }

        T* allocate( size_t Count )
        {
            return stl_alloc_rebind( (A&)*this, (T*)0 ).allocate( Count, 0 );
        }

        void deallocate( T* Memory, size_t Count )
        {
            stl_alloc_rebind( (A&)*this, (T*)0 ).deallocate( Memory, Count );
        }

        V Data;
    };

    // ---- list

    struct List_node_base {
        List_node_base* Next;
        List_node_base* Prev;
    };

    template <class T>
    struct List_node : public List_node_base {
        T Data;
    };

    struct List_iterator_base {
        List_iterator_base( List_node_base* InNode )
            : Node( InNode )
        {
        }

        List_iterator_base()
        {
        }

        void incr()
        {
            Node = Node->Next;
        }

        void decr()
        {
            Node = Node->Prev;
        }

        bool operator==( const List_iterator_base& Other ) const
        {
            return Node == Other.Node;
        }

        bool operator!=( const List_iterator_base& Other ) const
        {
            return Node != Other.Node;
        }

        List_node_base* Node;
    };

    template <class T>
    struct Nonconst_traits {
        typedef T& reference;
        typedef Nonconst_traits<T> Non_const_traits;
    };

    template <class T>
    struct Const_traits {
        typedef const T& reference;
        typedef Nonconst_traits<T> Non_const_traits;
    };

    template <class T, class Traits>
    struct List_iterator : public List_iterator_base {
        typedef List_iterator<T, Nonconst_traits<T> > iterator;
        typedef List_iterator<T, Traits> self;
        typedef typename Traits::reference reference;

        List_iterator( List_node<T>* InNode )
            : List_iterator_base( InNode )
        {
        }

        List_iterator()
        {
        }

        List_iterator( const iterator& Other )
            : List_iterator_base( Other.Node )
        {
        }

        reference operator*() const
        {
            return ( (List_node<T>*)Node )->Data;
        }

        self& operator++()
        {
            incr();
            return *this;
        }

        self operator++( int )
        {
            self Previous = *this;

            incr();
            return Previous;
        }

        self& operator--()
        {
            decr();
            return *this;
        }

        self operator--( int )
        {
            self Previous = *this;

            decr();
            return Previous;
        }
    };

    template <class T, class A>
    class _List_base {
    public:
        typedef List_node<T> Node;
        typedef ExtAlloc::Allocator<Node> Node_allocator;
        typedef A allocator_type;

        allocator_type get_allocator() const
        {
            return stl_alloc_rebind( (const Node_allocator&)Header, (T*)0 );
        }

        _List_base( const allocator_type& InAllocator )
            : Header( stl_alloc_rebind( InAllocator, (Node*)0 ), (Node*)0 )
        {
            Node* Created = Header.allocate( 1 );

            Created->Next = Created;
            Created->Prev = Created;
            Header.Data = Created;
        }

        ~_List_base()
        {
            clear();
            Header.deallocate( Header.Data, 1 );
        }

        void clear();

        alloc_proxy<Node*, Node, Node_allocator> Header;
    };

    template <class T, class A>
    void _List_base<T, A>::clear()
    {
        Node* Current = (Node*)Header.Data->Next;

        while ( Current != Header.Data ) {
            Node* Unlinked = Current;

            Current = (Node*)Current->Next;
            destroy( &Unlinked->Data );
            Header.deallocate( Unlinked, 1 );
        }
        Header.Data->Next = Header.Data;
        Header.Data->Prev = Header.Data;
    }

    template <class T, class A>
    class list : public _List_base<T, A> {
    public:
        typedef list<T, A> self;
        typedef List_iterator<T, Nonconst_traits<T> > iterator;
        typedef List_iterator<T, Const_traits<T> > const_iterator;

        explicit list( const A& InAllocator = A() )
            : _List_base<T, A>( InAllocator )
        {
        }

        list( const self& Other )
            : _List_base<T, A>( Other.get_allocator() )
        {
            insert( begin(), Other.begin(), Other.end() );
        }

        ~list()
        {
        }

        iterator begin()
        {
            return iterator( (Node*)( Header.Data->Next ) );
        }

        const_iterator begin() const
        {
            return const_iterator( (Node*)( Header.Data->Next ) );
        }

        iterator end()
        {
            return Header.Data;
        }

        const_iterator end() const
        {
            return Header.Data;
        }

        bool empty() const
        {
            return Header.Data->Next == Header.Data;
        }

        size_t size() const
        {
            size_t Count = distance( begin(), end() );

            return Count;
        }

        T& front()
        {
            return *begin();
        }

        T& back()
        {
            return *( --end() );
        }

        iterator insert( iterator Position, const T& Value )
        {
            Node* Created = create_node( Value );
            List_node_base* NextNode = Position.Node;
            List_node_base* PrevNode = NextNode->Prev;

            Created->Next = NextNode;
            Created->Prev = PrevNode;
            PrevNode->Next = Created;
            NextNode->Prev = Created;
            return Created;
        }

        template <class I>
        void insert( iterator Position, I First, I Last )
        {
            typedef typename Is_integer<I>::Integral Integral;

            insert_dispatch( Position, First, Last, Integral() );
        }

        template <class I>
        void insert_dispatch( iterator Position, I First, I Last, const false_type& )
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
            List_node_base* NextNode = Position.Node->Next;
            List_node_base* PrevNode = Position.Node->Prev;
            Node* Unlinked = (Node*)Position.Node;

            PrevNode->Next = NextNode;
            NextNode->Prev = PrevNode;
            destroy( &Unlinked->Data );
            Header.deallocate( Unlinked, 1 );
            return iterator( (Node*)NextNode );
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
        Node* create_node( const T& Value )
        {
            Node* Created = Header.allocate( 1 );

            try {
                construct( &Created->Data, Value );
            } catch ( ... ) {
                Header.deallocate( Created, 1 );
                throw;
            }
            return Created;
        }
    };

    // ---- red-black tree

    struct Rb_tree_node_base {
        bool Color;
        Rb_tree_node_base* Parent;
        Rb_tree_node_base* Left;
        Rb_tree_node_base* Right;
    };

    template <class V>
    struct Rb_tree_node : public Rb_tree_node_base {
        V Value;
    };

    // Rb_global: the parts of the tree that do not depend on the value.
    template <class Dummy>
    class Rb_global {
    public:
        static void __cdecl Rebalance( Rb_tree_node_base* Node, Rb_tree_node_base*& Root );
        static Rb_tree_node_base* __cdecl Rebalance_for_erase( Rb_tree_node_base* Node,
            Rb_tree_node_base*& Root, Rb_tree_node_base*& Leftmost, Rb_tree_node_base*& Rightmost );
        static Rb_tree_node_base* __cdecl increment( Rb_tree_node_base* Node );
        static Rb_tree_node_base* __cdecl decrement( Rb_tree_node_base* Node );
    };

    template <class Dummy>
    Rb_tree_node_base* __cdecl Rb_global<Dummy>::increment( Rb_tree_node_base* Node )
    {
        if ( Node->Right != 0 ) {
            Node = Node->Right;
            while ( Node->Left != 0 ) {
                Node = Node->Left;
            }
        } else {
            Rb_tree_node_base* Above = Node->Parent;

            while ( Node == Above->Right ) {
                Node = Above;
                Above = Above->Parent;
            }
            if ( Node->Right != Above ) {
                Node = Above;
            }
        }
        return Node;
    }

    typedef Rb_global<bool> Rb_global_inst;

    struct Rb_tree_base_iterator {
        Rb_tree_base_iterator()
            : Node( 0 )
        {
        }

        Rb_tree_base_iterator( Rb_tree_node_base* InNode )
            : Node( InNode )
        {
        }

        bool operator==( const Rb_tree_base_iterator& Other ) const
        {
            return Node == Other.Node;
        }

        bool operator!=( const Rb_tree_base_iterator& Other ) const
        {
            return Node != Other.Node;
        }

        Rb_tree_node_base* Node;
    };

    template <class V, class Traits>
    struct Rb_tree_iterator : public Rb_tree_base_iterator {
        typedef typename Traits::reference reference;
        typedef Rb_tree_iterator<V, Nonconst_traits<V> > iterator;
        typedef Rb_tree_iterator<V, Traits> self;

        Rb_tree_iterator()
        {
        }

        Rb_tree_iterator( Rb_tree_node_base* InNode )
            : Rb_tree_base_iterator( InNode )
        {
        }

        Rb_tree_iterator( const iterator& Other )
            : Rb_tree_base_iterator( Other.Node )
        {
        }

        reference operator*() const
        {
            return ( (Rb_tree_node<V>*)Node )->Value;
        }

        self& operator++()
        {
            Node = Rb_global_inst::increment( Node );
            return *this;
        }

        self operator++( int )
        {
            self Previous = *this;

            ++( *this );
            return Previous;
        }

        self& operator--()
        {
            Node = Rb_global_inst::decrement( Node );
            return *this;
        }
    };

    template <class V, class A>
    class Rb_tree_base {
    public:
        typedef Rb_tree_node<V> Node;
        typedef ExtAlloc::Allocator<Node> Node_allocator;
        typedef A allocator_type;

        allocator_type get_allocator() const
        {
            return stl_alloc_rebind( (const Node_allocator&)Header, (V*)0 );
        }

        Rb_tree_base( const allocator_type& InAllocator )
            : Header( stl_alloc_rebind( InAllocator, (Node*)0 ), (Node*)0 )
        {
            Header.Data = Header.allocate( 1 );
        }

        ~Rb_tree_base()
        {
            Header.deallocate( Header.Data, 1 );
        }

        alloc_proxy<Node*, Node, Node_allocator> Header;
    };

    template <class K, class V, class KeyOfValue, class Compare, class A>
    class Rb_tree : public Rb_tree_base<V, A> {
    public:
        typedef Rb_tree_iterator<V, Nonconst_traits<V> > iterator;
        typedef Rb_tree_iterator<V, Const_traits<V> > const_iterator;
        typedef Rb_tree<K, V, KeyOfValue, Compare, A> self;

    protected:
        Node* create_node( const V& Value )
        {
            Node* Created = Header.allocate( 1 );

            try {
                construct( &Created->Value, Value );
            } catch ( ... ) {
                Header.deallocate( Created, 1 );
                throw;
            }
            return Created;
        }

        void destroy_node( Node* Destroyed )
        {
            destroy( &Destroyed->Value );
            Header.deallocate( Destroyed, 1 );
        }

        size_t Node_count;
        Compare Key_compare;

        Node*& root() const
        {
            return (Node*&)Header.Data->Parent;
        }

        Node*& leftmost() const
        {
            return (Node*&)Header.Data->Left;
        }

        Node*& rightmost() const
        {
            return (Node*&)Header.Data->Right;
        }

        static Node*& left( Node* Of )
        {
            return (Node*&)Of->Left;
        }

        static Node*& right( Node* Of )
        {
            return (Node*&)Of->Right;
        }

        static Node*& parent( Node* Of )
        {
            return (Node*&)Of->Parent;
        }

        static V& value( Node* Of )
        {
            return Of->Value;
        }

        static const K& key( Node* Of )
        {
            return KeyOfValue()( value( Of ) );
        }

        static Node*& left( Rb_tree_node_base* Of )
        {
            return (Node*&)Of->Left;
        }

        static Node*& right( Rb_tree_node_base* Of )
        {
            return (Node*&)Of->Right;
        }

        static V& value( Rb_tree_node_base* Of )
        {
            return ( (Node*)Of )->Value;
        }

        static const K& key( Rb_tree_node_base* Of )
        {
            return KeyOfValue()( value( (Node*)Of ) );
        }

        iterator insert( Rb_tree_node_base* InX, Rb_tree_node_base* InY, const V& Value,
            Rb_tree_node_base* InW = 0 );
        void erase_branch( Node* Branch );
        Node* copy( Node* From, Node* Above );

        Node* clone_node( Node* From )
        {
            Node* Created = create_node( From->Value );

            Created->Color = From->Color;
            Created->Left = 0;
            Created->Right = 0;
            return Created;
        }

        static Node* minimum( Node* Of )
        {
            while ( Of->Left != 0 ) {
                Of = (Node*)Of->Left;
            }
            return Of;
        }

        static Node* maximum( Node* Of )
        {
            while ( Of->Right != 0 ) {
                Of = (Node*)Of->Right;
            }
            return Of;
        }

        void empty_initialize()
        {
            Header.Data->Color = 0;
            root() = 0;
            leftmost() = Header.Data;
            rightmost() = Header.Data;
        }

    public:
        Rb_tree( const Compare& InCompare, const A& InAllocator )
            : Rb_tree_base<V, A>( InAllocator )
            , Node_count( 0 )
            , Key_compare( InCompare )
        {
            empty_initialize();
        }

        Rb_tree( const self& Other )
            : Rb_tree_base<V, A>( Other.get_allocator() )
            , Node_count( 0 )
            , Key_compare( Other.Key_compare )
        {
            if ( Other.root() == 0 ) {
                empty_initialize();
            } else {
                Header.Data->Color = false;
                root() = copy( Other.root(), Header.Data );
                leftmost() = minimum( root() );
                rightmost() = maximum( root() );
            }
            Node_count = Other.Node_count;
        }

        ~Rb_tree()
        {
            clear();
        }

        iterator begin()
        {
            return iterator( leftmost() );
        }

        const_iterator begin() const
        {
            return const_iterator( leftmost() );
        }

        iterator end()
        {
            return iterator( Header.Data );
        }

        const_iterator end() const
        {
            return const_iterator( Header.Data );
        }

        bool empty() const
        {
            return Node_count == 0;
        }

        size_t size() const
        {
            return Node_count;
        }

        pair<iterator, bool> insert_unique( const V& Value );
        iterator insert_unique( iterator Position, const V& Value );

        void erase( iterator Position )
        {
            Node* Unlinked = (Node*)Rb_global_inst::Rebalance_for_erase( Position.Node,
                Header.Data->Parent, Header.Data->Left, Header.Data->Right );

            destroy_node( Unlinked );
            --Node_count;
        }

        void clear()
        {
            if ( Node_count != 0 ) {
                erase_branch( root() );
                leftmost() = Header.Data;
                root() = 0;
                rightmost() = Header.Data;
                Node_count = 0;
            }
        }

        // The node with a key, or the header.
        Rb_tree_node_base* find_node( const K& Key ) const
        {
            Node* Last = Header.Data;
            Node* Current = root();

            while ( Current != 0 ) {
                if ( !Key_compare( key( Current ), Key ) ) {
                    Last = Current;
                    Current = left( Current );
                } else {
                    Current = right( Current );
                }
            }
            if ( Last == Header.Data || Key_compare( Key, key( Last ) ) ) {
                Last = Header.Data;
            }
            return Last;
        }

        // The first node whose key is not less, or the header.
        Node* lower_bound_node( const K& Key ) const
        {
            Node* Last = Header.Data;
            Node* Current = root();

            while ( Current != 0 ) {
                if ( !Key_compare( key( Current ), Key ) ) {
                    Last = Current;
                    Current = left( Current );
                } else {
                    Current = right( Current );
                }
            }
            return Last;
        }

        iterator find( const K& Key )
        {
            return iterator( find_node( Key ) );
        }

        const_iterator find( const K& Key ) const
        {
            return const_iterator( find_node( Key ) );
        }

        iterator lower_bound( const K& Key )
        {
            return iterator( lower_bound_node( Key ) );
        }
    };

    // Rb_tree::insert: puts a new node under Y; X or W not zero settle the side.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    Rb_tree<K, V, KeyOfValue, Compare, A>::iterator Rb_tree<K, V, KeyOfValue, Compare, A>::insert(
        Rb_tree_node_base* InX, Rb_tree_node_base* InY, const V& Value, Rb_tree_node_base* InW )
    {
        Node* W = (Node*)InW;
        Node* X = (Node*)InX;
        Node* Y = (Node*)InY;
        Node* Z;

        if ( Y == Header.Data
            || ( W == 0 && ( X != 0 || Key_compare( KeyOfValue()( Value ), key( Y ) ) ) ) ) {
            Z = create_node( Value );
            left( Y ) = Z;
            if ( Y == Header.Data ) {
                root() = Z;
                rightmost() = Z;
            } else if ( Y == leftmost() ) {
                leftmost() = Z;
            }
        } else {
            Z = create_node( Value );
            right( Y ) = Z;
            if ( Y == rightmost() ) {
                rightmost() = Z;
            }
        }
        parent( Z ) = Y;
        left( Z ) = 0;
        right( Z ) = 0;
        Rb_global_inst::Rebalance( Z, Header.Data->Parent );
        ++Node_count;
        return iterator( Z );
    }

    // Rb_tree::insert_unique: inserts a value unless its key is present.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    pair<Rb_tree<K, V, KeyOfValue, Compare, A>::iterator, bool>
    Rb_tree<K, V, KeyOfValue, Compare, A>::insert_unique( const V& Value )
    {
        Node* Y = Header.Data;
        Node* X = root();
        bool bLess = true;

        while ( X != 0 ) {
            Y = X;
            bLess = Key_compare( KeyOfValue()( Value ), key( X ) );
            X = bLess ? left( X ) : right( X );
        }

        iterator J = iterator( Y );

        if ( bLess ) {
            if ( J == begin() ) {
                return pair<iterator, bool>( insert( Y, Y, Value ), true );
            } else {
                --J;
            }
        }
        if ( Key_compare( key( J.Node ), KeyOfValue()( Value ) ) ) {
            return pair<iterator, bool>( insert( X, Y, Value ), true );
        }
        return pair<iterator, bool>( J, false );
    }

    // Rb_tree::insert_unique: the same, starting from a position that may be right already.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    Rb_tree<K, V, KeyOfValue, Compare, A>::iterator
    Rb_tree<K, V, KeyOfValue, Compare, A>::insert_unique( iterator Position, const V& Value )
    {
        if ( Position.Node == Header.Data->Left ) {
            if ( size() <= 0 ) {
                return insert_unique( Value ).first;
            }
            if ( Key_compare( KeyOfValue()( Value ), key( Position.Node ) ) ) {
                return insert( Position.Node, Position.Node, Value );
            } else {
                bool bPositionLess = Key_compare( key( Position.Node ), KeyOfValue()( Value ) );

                if ( bPositionLess == false ) {
                    return Position;
                }

                iterator After = Position;

                ++After;
                if ( After.Node == Header.Data ) {
                    return insert( 0, Position.Node, Value, Position.Node );
                }
                if ( Key_compare( KeyOfValue()( Value ), key( After.Node ) ) ) {
                    if ( right( Position.Node ) == 0 ) {
                        return insert( 0, Position.Node, Value, Position.Node );
                    } else {
                        return insert( After.Node, After.Node, Value );
                    }
                } else {
                    return insert_unique( Value ).first;
                }
            }
        } else if ( Position.Node == Header.Data ) {
            if ( Key_compare( key( rightmost() ), KeyOfValue()( Value ) ) ) {
                return insert( 0, rightmost(), Value, Position.Node );
            } else {
                return insert_unique( Value ).first;
            }
        } else {
            iterator Before = Position;

            --Before;

            bool bValueLess = Key_compare( KeyOfValue()( Value ), key( Position.Node ) );

            if ( bValueLess && Key_compare( key( Before.Node ), KeyOfValue()( Value ) ) ) {
                if ( right( Before.Node ) == 0 ) {
                    return insert( 0, Before.Node, Value, Before.Node );
                } else {
                    return insert( Position.Node, Position.Node, Value );
                }
            } else {
                iterator After = Position;

                ++After;

                bool bPositionLess = !bValueLess;

                if ( !bValueLess ) {
                    bPositionLess = Key_compare( key( Position.Node ), KeyOfValue()( Value ) );
                }
                if ( !bValueLess && bPositionLess
                    && ( After.Node == Header.Data
                        || Key_compare( KeyOfValue()( Value ), key( After.Node ) ) ) ) {
                    if ( right( Position.Node ) == 0 ) {
                        return insert( 0, Position.Node, Value, Position.Node );
                    } else {
                        return insert( After.Node, After.Node, Value );
                    }
                } else {
                    if ( bValueLess == bPositionLess ) {
                        return Position;
                    } else {
                        return insert_unique( Value ).first;
                    }
                }
            }
        }
    }

    // Rb_tree::erase_branch: destroys a subtree without rebalancing.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    void Rb_tree<K, V, KeyOfValue, Compare, A>::erase_branch( Node* Branch )
    {
        while ( Branch != 0 ) {
            erase_branch( right( Branch ) );

            Node* Next = left( Branch );

            destroy( &Branch->Value );
            Header.deallocate( Branch, 1 );
            Branch = Next;
        }
    }

    // Rb_tree::copy: copies a subtree and hangs the copy under Above.
    template <class K, class V, class KeyOfValue, class Compare, class A>
    Rb_tree<K, V, KeyOfValue, Compare, A>::Node*
    Rb_tree<K, V, KeyOfValue, Compare, A>::copy( Node* From, Node* Above )
    {
        Node* Top = clone_node( From );

        Top->Parent = Above;
        try {
            if ( From->Right != 0 ) {
                Top->Right = copy( right( From ), Top );
            }
            Above = Top;
            From = left( From );
            while ( From != 0 ) {
                Node* Created = clone_node( From );

                Above->Left = Created;
                Created->Parent = Above;
                if ( From->Right != 0 ) {
                    Created->Right = copy( right( From ), Created );
                }
                Above = Created;
                From = left( From );
            }
        } catch ( ... ) {
            erase_branch( Top );
            throw;
        }
        return Top;
    }

    // ---- map

    template <class K, class T, class Compare, class A>
    class map {
    public:
        typedef pair<const K, T> value_type;
        typedef Rb_tree<K, value_type, Select1st<value_type, K>, Compare, A> Rep_type;
        typedef typename Rep_type::iterator iterator;
        typedef typename Rep_type::const_iterator const_iterator;

        map()
            : Tree( Compare(), A() )
        {
        }

        map( const map<K, T, Compare, A>& Other )
            : Tree( Other.Tree )
        {
        }

        iterator begin()
        {
            return Tree.begin();
        }

        iterator end()
        {
            return Tree.end();
        }

        bool empty() const
        {
            return Tree.empty();
        }

        size_t size() const
        {
            return Tree.size();
        }

        T& operator[]( const K& Key )
        {
            iterator Found = lower_bound( Key );

            if ( Found == end() || Compare()( Key, ( *Found ).first ) ) {
                Found = insert( Found, value_type( Key, T() ) );
            }
            return ( *Found ).second;
        }

        pair<iterator, bool> insert( const value_type& Value )
        {
            return Tree.insert_unique( Value );
        }

        iterator insert( iterator Position, const value_type& Value )
        {
            return Tree.insert_unique( Position, Value );
        }

        void erase( iterator Position )
        {
            Tree.erase( Position );
        }

        void clear()
        {
            Tree.clear();
        }

        iterator find( const K& Key )
        {
            return Tree.find( Key );
        }

        iterator lower_bound( const K& Key )
        {
            return Tree.lower_bound( Key );
        }

        Rep_type Tree;
    };
}

namespace ExtAlloc {
    // list and map: STLport's, with the library's own new and delete.
    template <class T>
    class list : public _STL::list<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        list()
        {
        }
    };

    template <class K, class T, class Compare>
    class map : public _STL::map<K, T, Compare, Allocator<_STL::pair<const K, T> > >,
        public virtual OverrideAllocOperators {
    public:
        map()
        {
        }

        map( const map<K, T, Compare>& Other )
            : _STL::map<K, T, Compare, Allocator<_STL::pair<const K, T> > >( Other )
        {
        }
    };
}

#endif
