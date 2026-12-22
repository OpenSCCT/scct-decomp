// versus_srp_window.cpp -- the sliding windows of the ubi.com reliable protocol

#include "versus_srp_window.h"

enum {
    MaxWindowSize = 0x7ffe
};

// SrpWindow::SetSendSize: empties the window and gives it room for the packets asked for.
bool SrpWindow::SetSendSize( unsigned short InSize )
{
    if ( InSize > MaxWindowSize ) {
        return false;
    }
    First = Last = Count = Capacity = Size = 0;
    Slots.clear();
    Capacity = InSize * 2;
    Size = InSize;

    SrpWindowSlot Empty;

    Slots.insert( Slots.end(), Capacity, Empty );
    return true;
}

// SrpWindow::SetReceiveSize: the same, and the last slot is a whole window past the first.
bool SrpWindow::SetReceiveSize( unsigned short InSize )
{
    if ( InSize > MaxWindowSize ) {
        return false;
    }
    First = Last = Count = Capacity = Size = 0;
    Slots.clear();
    Capacity = InSize * 2;
    Size = InSize;

    SrpWindowSlot Empty;

    Slots.insert( Slots.end(), Capacity, Empty );
    Last = Wrapped( First + Size );
    return true;
}

// SrpWindow::TakeFirst: gives up the first packet, if it has come, and moves on.
bool SrpWindow::TakeFirst( SrpPacket*& Packet )
{
    SrpWindowSlot& Slot = Slots[First];

    Packet = Slot.Packet;
    if ( Packet == 0 ) {
        return false;
    }
    Slot.Packet = 0;
    First = Following( First );
    Last = Following( Last );
    return true;
}
