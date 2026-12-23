// versus_srp_window.h -- the sliding windows of the ubi.com reliable protocol

#ifndef VERSUS_SRP_WINDOW_H
#define VERSUS_SRP_WINDOW_H

#include "versus_srp_packet.h"
#include "versus_stlport_vector_members.h"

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
        for ( SrpWindowSlot* Slot = Slots.begin();
            Slot != Slots.end(); ++Slot ) {
            delete Slot->Packet;
            Slot->Packet = 0;
        }
    }

    // Clear: empties the window and gives up its slots.
    void Clear()
    {
        First = Last = Count = Capacity = Size = 0;
        Slots.clear();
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
    ExtAlloc::vector<SrpWindowSlot> Slots;
};

#endif
