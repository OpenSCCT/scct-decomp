// versus_stlport_deque.h -- the STLport deque the ubi.com library's queues use

#ifndef VERSUS_STLPORT_DEQUE_H
#define VERSUS_STLPORT_DEQUE_H

#include "versus_stlport_memory.h"

namespace _STL {
    // deque_iterator_base: a position in a deque, which keeps its elements in blocks of
    // 128 bytes and the blocks' addresses in a map.
    template <class T>
    struct deque_iterator_base {
        enum { BufferSize = 128 / sizeof( T ) };

        deque_iterator_base()
            : Cur( 0 )
            , First( 0 )
            , Last( 0 )
            , Node( 0 )
        {
        }

        deque_iterator_base( T* InCur, T** InNode )
            : Cur( InCur )
            , First( *InNode )
            , Last( *InNode + BufferSize )
            , Node( InNode )
        {
        }

        ptrdiff_t subtract( const deque_iterator_base<T>& Other ) const
        {
            return ptrdiff_t( BufferSize ) * ( Node - Other.Node - 1 )
                + ( Cur - First ) + ( Other.Last - Other.Cur );
        }

        void increment()
        {
            ++Cur;
            if ( Cur == Last ) {
                set_node( Node + 1 );
                Cur = First;
            }
        }

        void decrement()
        {
            if ( Cur == First ) {
                set_node( Node - 1 );
                Cur = Last;
            }
            --Cur;
        }

        void advance( ptrdiff_t Count )
        {
            ptrdiff_t Offset = Count + ( Cur - First );

            if ( Offset >= 0 && Offset < ptrdiff_t( BufferSize ) ) {
                Cur += Count;
            } else {
                ptrdiff_t NodeOffset = Offset > 0
                    ? Offset / BufferSize
                    : -ptrdiff_t( ( -Offset - 1 ) / BufferSize ) - 1;

                set_node( Node + NodeOffset );
                Cur = First + ( Offset - NodeOffset * ptrdiff_t( BufferSize ) );
            }
        }

        void set_node( T** NewNode )
        {
            Node = NewNode;
            First = *NewNode;
            Last = First + ptrdiff_t( BufferSize );
        }

        T* Cur;
        T* First;
        T* Last;
        T** Node;
    };

    template <class T>
    struct deque_iterator : public deque_iterator_base<T> {
        typedef deque_iterator<T> Self;

        deque_iterator()
        {
        }

        deque_iterator( T* InCur, T** InNode )
            : deque_iterator_base<T>( InCur, InNode )
        {
        }

        deque_iterator( const Self& Other )
            : deque_iterator_base<T>( Other )
        {
        }

        T& operator*() const
        {
            return *Cur;
        }

        ptrdiff_t operator-( const Self& Other ) const
        {
            return subtract( Other );
        }

        Self& operator++()
        {
            ++Cur;
            if ( Cur == Last ) {
                set_node( Node + 1 );
                Cur = First;
            }
            return *this;
        }

        Self& operator--()
        {
            decrement();
            return *this;
        }

        Self& operator+=( ptrdiff_t Count )
        {
            advance( Count );
            return *this;
        }

        Self operator+( ptrdiff_t Count ) const
        {
            Self Result = *this;

            Result += Count;
            return Result;
        }

        Self& operator-=( ptrdiff_t Count )
        {
            return *this += -Count;
        }

        Self operator-( ptrdiff_t Count ) const
        {
            Self Result = *this;

            Result -= Count;
            return Result;
        }

        bool operator==( const Self& Other ) const
        {
            return Cur == Other.Cur;
        }

        bool operator!=( const Self& Other ) const
        {
            return Cur != Other.Cur;
        }
    };

    template <class T>
    inline T* value_type( const deque_iterator<T>& )
    {
        return (T*)0;
    }

    template <class T>
    inline T* value_type( const T* )
    {
        return (T*)0;
    }

    template <class T>
    inline ptrdiff_t* distance_type( const deque_iterator<T>& )
    {
        return (ptrdiff_t*)0;
    }

    template <class T>
    inline random_access_iterator_tag iterator_category( const deque_iterator<T>& )
    {
        return random_access_iterator_tag();
    }

    // destroy: runs the destructors of a range; nothing to do for the types used here.
    template <class I>
    inline void destroy_aux( I, I, const true_type& )
    {
    }

    template <class I, class T>
    inline void destroy_range( I First, I Last, T* )
    {
        destroy_aux( First, Last, trivial_answer( (T*)0 ) );
    }

    template <class I>
    inline void destroy( I First, I Last )
    {
        destroy_range( First, Last, value_type( First ) );
    }

    // copy and copy_backward between deques, which go element by element.
    template <class I, class O, class D>
    inline O copy_range( I First, I Last, O Result, const random_access_iterator_tag&, D* )
    {
        for ( D Count = Last - First; Count > 0; --Count ) {
            *Result = *First;
            ++First;
            ++Result;
        }
        return Result;
    }

    template <class I, class O>
    inline O copy_aux( I First, I Last, O Result, const false_type& )
    {
        return copy_range( First, Last, Result, iterator_category( First ),
            distance_type( First ) );
    }

    template <class T>
    inline deque_iterator<T> copy( deque_iterator<T> First, deque_iterator<T> Last,
        deque_iterator<T> Result )
    {
        return copy_aux( First, Last, Result,
            both_pointers<deque_iterator<T>, deque_iterator<T> >::answer() );
    }

    template <class I, class O, class D>
    inline O copy_backward_range( I First, I Last, O Result, const random_access_iterator_tag&,
        D* )
    {
        for ( D Count = Last - First; Count > 0; --Count ) {
            *--Result = *--Last;
        }
        return Result;
    }

    template <class I, class O>
    inline O copy_backward_aux( I First, I Last, O Result, const false_type& )
    {
        return copy_backward_range( First, Last, Result, iterator_category( First ),
            distance_type( First ) );
    }

    template <class T>
    inline deque_iterator<T> copy_backward( deque_iterator<T> First, deque_iterator<T> Last,
        deque_iterator<T> Result )
    {
        return copy_backward_aux( First, Last, Result,
            both_pointers<deque_iterator<T>, deque_iterator<T> >::answer() );
    }

    template <class T, class A>
    class deque_base {
    public:
        typedef deque_iterator<T> iterator;
        typedef allocator<T*> map_allocator;

        deque_base( const A& InAllocator, size_t Count )
            : Start()
            , Finish()
            , Map( rebind_allocator( InAllocator, (T**)0 ), 0 )
            , MapSize( InAllocator, 0 )
        {
            initialize_map( Count );
        }

        ~deque_base();
        void initialize_map( size_t Count );
        void create_nodes( T** First, T** Last );
        void destroy_nodes( T** First, T** Last );

        static size_t buffer_size()
        {
            return iterator::BufferSize;
        }

        enum { InitialMapSize = 8 };

        iterator Start;
        iterator Finish;
        alloc_proxy<T**, T*, map_allocator> Map;
        alloc_proxy<size_t, T, A> MapSize;
    };

    template <class T, class A = allocator<T> >
    class deque : public deque_base<T, A> {
    public:
        explicit deque( const A& InAllocator = A() )
            : deque_base<T, A>( InAllocator, 0 )
        {
        }

        ~deque()
        {
            destroy_range( Start, Finish, (T*)0 );
        }

        iterator begin()
        {
            return Start;
        }

        iterator end()
        {
            return Finish;
        }

        bool empty() const
        {
            return Finish == Start;
        }

        size_t size() const
        {
            return Finish - Start;
        }

        void push_back( const T& Value )
        {
            if ( Finish.Cur != Finish.Last - 1 ) {
                construct( Finish.Cur, Value );
                ++Finish.Cur;
            } else {
                push_back_aux( Value );
            }
        }

        T& front()
        {
            return *Start.Cur;
        }

        void pop_front()
        {
            if ( Start.Cur != Start.Last - 1 ) {
                destroy( Start.Cur );
                ++Start.Cur;
            } else {
                pop_front_aux();
            }
        }

        void clear();
        iterator erase( iterator First, iterator Last );
        void push_back_aux( const T& Value );
        void pop_front_aux();

        void reserve_map_at_back( size_t Count = 1 )
        {
            if ( Count + 1 > MapSize.Data - ( Finish.Node - Map.Data ) ) {
                reallocate_map( Count, false );
            }
        }

        void reallocate_map( size_t Count, bool AtFront );
    };

    template <class T, class A>
    deque_base<T, A>::~deque_base()
    {
        if ( Map.Data != 0 ) {
            destroy_nodes( Start.Node, Finish.Node + 1 );
            Map.deallocate( Map.Data, MapSize.Data );
        }
    }

    template <class T, class A>
    void deque_base<T, A>::initialize_map( size_t Count )
    {
        size_t NodeCount = Count / iterator::BufferSize + 1;

        MapSize.Data = max( (size_t)InitialMapSize, NodeCount + 2 );
        Map.Data = Map.allocate( MapSize.Data );

        T** First = Map.Data + ( MapSize.Data - NodeCount ) / 2;
        T** Last = First + NodeCount;

        try {
            create_nodes( First, Last );
        } catch ( ... ) {
            Map.deallocate( Map.Data, MapSize.Data );
            Map.Data = 0;
            MapSize.Data = 0;
            throw;
        }
        Start.set_node( First );
        Finish.set_node( Last - 1 );
        Start.Cur = Start.First;
        Finish.Cur = Finish.First + Count % iterator::BufferSize;
    }

    template <class T, class A>
    void deque_base<T, A>::create_nodes( T** First, T** Last )
    {
        T** Current;

        try {
            for ( Current = First; Current < Last; ++Current ) {
                *Current = MapSize.allocate( iterator::BufferSize );
            }
        } catch ( ... ) {
            destroy_nodes( First, Current );
            throw;
        }
    }

    template <class T, class A>
    void deque_base<T, A>::destroy_nodes( T** First, T** Last )
    {
        for ( T** Current = First; Current < Last; ++Current ) {
            MapSize.deallocate( *Current, iterator::BufferSize );
        }
    }

    template <class T, class A>
    void deque<T, A>::clear()
    {
        for ( T** Node = Start.Node + 1; Node < Finish.Node; ++Node ) {
            destroy( *Node, *Node + iterator::BufferSize );
            MapSize.deallocate( *Node, iterator::BufferSize );
        }
        if ( Start.Node != Finish.Node ) {
            destroy( Start.Cur, Start.Last );
            destroy( Finish.First, Finish.Cur );
            MapSize.deallocate( Finish.First, iterator::BufferSize );
        } else {
            destroy( Start.Cur, Finish.Cur );
        }
        Finish = Start;
    }

    template <class T, class A>
    deque_iterator<T> deque<T, A>::erase( iterator First, iterator Last )
    {
        if ( First == Start && Last == Finish ) {
            clear();
            return Finish;
        } else {
            ptrdiff_t Count = Last - First;
            ptrdiff_t Before = First - Start;

            if ( Before < ptrdiff_t( size() - Count ) / 2 ) {
                copy_backward( Start, First, Last );

                iterator NewStart = Start + Count;

                destroy( Start, NewStart );
                destroy_nodes( Start.Node, NewStart.Node );
                Start = NewStart;
            } else {
                copy( Last, Finish, First );

                iterator NewFinish = Finish - Count;

                destroy( NewFinish, Finish );
                destroy_nodes( NewFinish.Node + 1, Finish.Node + 1 );
                Finish = NewFinish;
            }
            return Start + Before;
        }
    }

    template <class T, class A>
    void deque<T, A>::push_back_aux( const T& Value )
    {
        T Copy = Value;

        reserve_map_at_back();
        *( Finish.Node + 1 ) = MapSize.allocate( iterator::BufferSize );
        try {
            construct( Finish.Cur, Copy );
            Finish.set_node( Finish.Node + 1 );
            Finish.Cur = Finish.First;
        } catch ( ... ) {
            MapSize.deallocate( *( Finish.Node + 1 ), iterator::BufferSize );
            throw;
        }
    }

    template <class T, class A>
    void deque<T, A>::pop_front_aux()
    {
        destroy( Start.Cur );
        MapSize.deallocate( Start.First, iterator::BufferSize );
        Start.set_node( Start.Node + 1 );
        Start.Cur = Start.First;
    }

    template <class T, class A>
    void deque<T, A>::reallocate_map( size_t Count, bool AtFront )
    {
        size_t OldNodeCount = Finish.Node - Start.Node + 1;
        size_t NewNodeCount = OldNodeCount + Count;
        T** NewStart;

        if ( MapSize.Data > 2 * NewNodeCount ) {
            NewStart = Map.Data + ( MapSize.Data - NewNodeCount ) / 2 + ( AtFront ? Count : 0 );
            if ( NewStart < Start.Node ) {
                copy( Start.Node, Finish.Node + 1, NewStart );
            } else {
                copy_backward( Start.Node, Finish.Node + 1, NewStart + OldNodeCount );
            }
        } else {
            size_t NewMapSize = MapSize.Data + max( MapSize.Data, Count ) + 2;
            T** NewMap = Map.allocate( NewMapSize );

            NewStart = NewMap + ( NewMapSize - NewNodeCount ) / 2 + ( AtFront ? Count : 0 );
            copy( Start.Node, Finish.Node + 1, NewStart );
            Map.deallocate( Map.Data, MapSize.Data );
            Map.Data = NewMap;
            MapSize.Data = NewMapSize;
        }
        Start.set_node( NewStart );
        Finish.set_node( NewStart + OldNodeCount - 1 );
    }
}

#endif
