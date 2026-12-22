// versus_srp_window.h -- the sliding windows of the ubi.com reliable protocol

#ifndef VERSUS_SRP_WINDOW_H
#define VERSUS_SRP_WINDOW_H

#include "versus_srp_packet.h"

// The parts of STLport's vector that elements with a constructor and a destructor use. The
// class is kept apart from the vector of versus_stlport_vector.h, whose elements move whole.
namespace _STL {
    template <class T>
    inline T* value_pointer( T* )
    {
        return (T*)0;
    }

    template <class T>
    inline false_type record_answer( T* )
    {
        return false_type();
    }

    template <class T>
    inline random_access_iterator_tag record_category( T* )
    {
        return random_access_iterator_tag();
    }

    template <class T>
    inline void destroy_record( T* Object )
    {
        Object->~T();
    }

    template <class T>
    inline void destroy_records_aux( T* First, T* Last, const false_type& )
    {
        for ( ; First != Last; ++First ) {
            destroy( &*First );
        }
    }

    template <class T>
    inline void destroy_records_range( T* First, T* Last, T* )
    {
        destroy_records_aux( First, Last, false_type() );
    }

    template <class T>
    inline void destroy_records( T* First, T* Last )
    {
        destroy_records_range( First, Last, (T*)0 );
    }

    template <class T>
    inline T* copy_records( T* First, T* Last, T* Result, const random_access_iterator_tag&,
        ptrdiff_t* )
    {
        for ( ptrdiff_t Count = Last - First; Count > 0; --Count ) {
            *Result = *First;
            ++First;
            ++Result;
        }
        return Result;
    }

    template <class T>
    inline T* copy_records_dispatch( T* First, T* Last, T* Result, const false_type& )
    {
        return copy_records( First, Last, Result, record_category( First ), (ptrdiff_t*)0 );
    }

    template <class T>
    inline T* copy_record_range( T* First, T* Last, T* Result )
    {
        return copy_records_dispatch( First, Last, Result, record_answer( First ) );
    }

    template <class T>
    inline T* copy_records_backward( T* First, T* Last, T* Result,
        const random_access_iterator_tag&, ptrdiff_t* )
    {
        for ( ptrdiff_t Count = Last - First; Count > 0; --Count ) {
            *--Result = *--Last;
        }
        return Result;
    }

    template <class T>
    inline T* copy_record_range_backward( T* First, T* Last, T* Result, const false_type& )
    {
        return copy_records_backward( First, Last, Result, record_category( First ),
            (ptrdiff_t*)0 );
    }

    template <class T>
    inline void fill_records( T* First, T* Last, const T& Value )
    {
        for ( ; First != Last; ++First ) {
            *First = Value;
        }
    }

    template <class T>
    inline T* uninitialized_copy_records( T* First, T* Last, T* Result, const false_type& )
    {
        T* Current = Result;

        try {
            for ( ; First != Last; ++First, ++Current ) {
                construct( &*Current, *First );
            }
        } catch ( ... ) {
            destroy_records( Result, Current );
            throw;
        }
        return Current;
    }

    template <class T>
    inline T* uninitialized_fill_records_aux( T* First, size_t Count, const T& Value,
        const false_type& )
    {
        T* Current = First;

        try {
            for ( ; Count > 0; --Count, ++Current ) {
                construct( &*Current, Value );
            }
        } catch ( ... ) {
            destroy_records( First, Current );
            throw;
        }
        return Current;
    }

    template <class T>
    inline T* uninitialized_fill_records( T* First, size_t Count, const T& Value )
    {
        return uninitialized_fill_records_aux( First, Count, Value,
            record_answer( value_pointer( First ) ) );
    }

    template <class T, class A>
    class record_vector_base {
    public:
        record_vector_base( const A& InAllocator )
            : Start( 0 )
            , Finish( 0 )
            , EndOfStorage( InAllocator, 0 )
        {
        }

        ~record_vector_base()
        {
            if ( Start != 0 ) {
                EndOfStorage.deallocate( Start, EndOfStorage.Data - Start );
            }
        }

        T* Start;
        T* Finish;
        alloc_proxy<T*, T, A> EndOfStorage;
    };

    template <class T, class A = allocator<T> >
    class record_vector : public record_vector_base<T, A> {
    public:
        typedef T* iterator;

        explicit record_vector( const A& InAllocator = A() )
            : record_vector_base<T, A>( InAllocator )
        {
        }

        ~record_vector()
        {
            destroy_records( Start, Finish );
        }

        iterator begin()
        {
            return Start;
        }

        iterator end()
        {
            return Finish;
        }

        size_t size() const
        {
            return size_t( Finish - Start );
        }

        T& operator[]( size_t Index )
        {
            return *( Start + Index );
        }

        iterator erase( iterator First, iterator Last )
        {
            iterator NewFinish = copy_record_range( Last, Finish, First );

            destroy_records( NewFinish, Finish );
            Finish = NewFinish;
            return First;
        }

        void clear()
        {
            erase( begin(), end() );
        }

        void insert( iterator Position, size_t Count, const T& Value )
        {
            fill_insert( Position, Count, Value );
        }

        void resize( size_t Count, T Value )
        {
            if ( Count < size() ) {
                erase( begin() + Count, end() );
            } else {
                insert( end(), Count - size(), Value );
            }
        }

        void fill_insert( iterator Position, size_t Count, const T& Value );

    protected:
        void insert_overflow( T* Position, const T& Value, const false_type&, size_t Count,
            bool AtEnd = false );
    };

    template <class T, class A>
    void record_vector<T, A>::fill_insert( iterator Position, size_t Count, const T& Value )
    {
        if ( Count != 0 ) {
            if ( size_t( EndOfStorage.Data - Finish ) >= Count ) {
                T Copy = Value;
                const size_t After = Finish - Position;
                T* OldFinish = Finish;

                if ( After > Count ) {
                    uninitialized_copy_records( Finish - Count, Finish, Finish, false_type() );
                    Finish += Count;
                    copy_record_range_backward( Position, OldFinish - Count, OldFinish,
                        false_type() );
                    fill_records( Position, Position + Count, Copy );
                } else {
                    uninitialized_fill_records( Finish, Count - After, Copy );
                    Finish += Count - After;
                    uninitialized_copy_records( Position, OldFinish, Finish, false_type() );
                    Finish += After;
                    fill_records( Position, OldFinish, Copy );
                }
            } else {
                insert_overflow( Position, Value, false_type(), Count );
            }
        }
    }

    template <class T, class A>
    void record_vector<T, A>::insert_overflow( T* Position, const T& Value, const false_type&,
        size_t Count, bool AtEnd )
    {
        const size_t OldSize = size();
        const size_t NewCapacity = OldSize + max( OldSize, Count );
        T* NewStart = EndOfStorage.allocate( NewCapacity );
        T* NewFinish = NewStart;

        try {
            NewFinish = uninitialized_copy_records( Start, Position, NewStart, false_type() );
            if ( Count == 1 ) {
                construct( NewFinish, Value );
                ++NewFinish;
            } else {
                NewFinish = uninitialized_fill_records_aux( NewFinish, Count, Value,
                    false_type() );
            }
            if ( !AtEnd ) {
                NewFinish = uninitialized_copy_records( Position, Finish, NewFinish,
                    false_type() );
            }
        } catch ( ... ) {
            destroy_records( NewStart, NewFinish );
            EndOfStorage.deallocate( NewStart, NewCapacity );
            throw;
        }
        destroy_records( Start, Finish );
        EndOfStorage.deallocate( Start, EndOfStorage.Data - Start );
        Start = NewStart;
        Finish = NewFinish;
        EndOfStorage.Data = NewStart + NewCapacity;
    }
}

// guess: one place of a window: the packet, which the slot owns, and when it was sent and is
// due again. Copying a slot copies the pointer; assigning to one deletes the packet it held.
// The names are invented.
struct SrpWindowSlot {
    SrpWindowSlot( SrpPacket* InPacket = 0, unsigned int InSendTime = 0,
        unsigned int InResendTime = 0 )
        : Packet( InPacket )
        , SendTime( InSendTime )
        , ResendTime( InResendTime )
    {
    }

    ~SrpWindowSlot()
    {
        delete Packet;
    }

    SrpWindowSlot& operator=( const SrpWindowSlot& Other )
    {
        delete Packet;
        Packet = Other.Packet;
        SendTime = Other.SendTime;
        ResendTime = Other.ResendTime;
        return *this;
    }

    void Set( SrpPacket* InPacket )
    {
        delete Packet;
        Packet = InPacket;
        SendTime = 0;
        ResendTime = 0;
    }

    SrpPacket* Packet;
    unsigned int SendTime;
    unsigned int ResendTime;
};

template <class T>
class TSrpVector : public _STL::record_vector<T>, public virtual ExtAlloc::OverrideAllocOperators {
public:
};

// guess: the packets under way in one direction. A window holds twice as many slots as packets
// that may be under way, and a packet's sequence number is the slot it sits in. The protocol
// keeps one for what it sent and has no answer to, and one for what came ahead of its turn.
// The names are invented.
class SrpWindow : public virtual ExtAlloc::OverrideAllocOperators {
public:
    SrpWindow()
        : Size( 0 )
        , Capacity( 0 )
        , Count( 0 )
        , Last( 0 )
        , First( 0 )
    {
    }

    // Reset: forgets every packet.
    void Reset()
    {
        First = Last = Count = 0;
        for ( _STL::record_vector<SrpWindowSlot>::iterator Slot = Slots.begin();
            Slot != Slots.end(); ++Slot ) {
            delete Slot->Packet;
            Slot->Packet = 0;
        }
    }

    // Contains: tells whether a sequence number is inside the window.
    bool Contains( unsigned short Sequence ) const
    {
        if ( First <= Last ) {
            if ( Sequence < First || Sequence >= Last ) {
                return false;
            }
            return true;
        }
        if ( Sequence < Last ) {
            return true;
        }
        if ( Sequence < First || Sequence >= Capacity ) {
            return false;
        }
        return true;
    }

    // Following: the slot after one, going round at the end.
    unsigned short Following( unsigned short Slot ) const
    {
        return ++Slot % Capacity;
    }

    // NextDue: the first packet, from the slot named on, that was to be sent before now. Leaves
    // the slot after it in Index.
    SrpWindowSlot* NextDue( unsigned short& Index, unsigned int Now )
    {
        while ( Contains( Index ) ) {
            SrpWindowSlot& Slot = Slots[Index];

            Index = Following( Index );
            if ( Slot.ResendTime < Now && Slot.Packet != 0 ) {
                return &Slot;
            }
        }
        return 0;
    }

    // Wrapped: the slot of a number past the end.
    unsigned short Wrapped( unsigned int Slot ) const
    {
        return (unsigned short)( Slot % Capacity );
    }

    bool SetSendSize( unsigned short InSize );
    bool SetReceiveSize( unsigned short InSize );

    // Remove: drops an acknowledged packet and every free slot the window then begins with.
    bool Remove( unsigned short Sequence, unsigned int& SendTime )
    {
        if ( !Contains( Sequence ) ) {
            return false;
        }

        SrpWindowSlot& Slot = Slots[Sequence];

        SendTime = Slot.SendTime;
        delete Slot.Packet;
        Slot.Packet = 0;
        if ( Sequence == First ) {
            do {
                --Count;
                First = Following( First );
            } while ( Slots[First].Packet == 0 && First != Last );
        }
        return true;
    }

    // Remove: the same, also telling whether the packet was one that closes the connection.
    bool Remove( unsigned short Sequence, unsigned int& SendTime, bool& bClose )
    {
        if ( !Contains( Sequence ) ) {
            return false;
        }

        SrpWindowSlot& Slot = Slots[Sequence];

        SendTime = Slot.SendTime;
        if ( Slot.Packet ) {
            bClose = Slot.Packet->Header->Flags & 1;
            delete Slot.Packet;
            Slot.Packet = 0;
        }
        if ( Sequence == First ) {
            do {
                --Count;
                First = Following( First );
            } while ( Slots[First].Packet == 0 && First != Last );
        }
        return true;
    }

    // IsFull: whether as many packets as allowed are under way.
    bool IsFull() const
    {
        return Count >= Size;
    }

    // Add: numbers a packet and keeps it until it is acknowledged.
    bool Add( SrpPacket* Packet )
    {
        if ( Count < Size ) {
            Packet->Header->Sequence = Last;
            Slots[Last].Set( Packet );
            Last = Following( Last );
            ++Count;
            return true;
        }
        return false;
    }

    // Keep: keeps a packet in the slot its number names, if the window has it.
    bool Keep( SrpPacket* Packet )
    {
        unsigned short Sequence = Packet->Header->Sequence;

        if ( Contains( Sequence ) ) {
            Slots[Sequence].Set( Packet );
            return true;
        }
        return false;
    }

    // Put: keeps a packet in the slot a number names.
    void Put( unsigned short Sequence, SrpPacket* Packet )
    {
        Slots[Sequence].Set( Packet );
    }

    bool TakeFirst( SrpPacket*& Packet );

    unsigned short Size;
    unsigned short Capacity;
    unsigned short Count;
    unsigned short Last;
    unsigned short First;
    TSrpVector<SrpWindowSlot> Slots;
};

#endif
