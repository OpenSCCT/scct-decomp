// srp_window.cpp -- the sliding windows of the ubi.com reliable protocol

#include "srp_window.h"

template class _STL::vector<SrpWindowSlot, ExtAlloc::Allocator<SrpWindowSlot> >;

// SrpWindow::TakeFirst: gives up the first packet, if it has come, and moves on.
bool SrpWindow::TakeFirst( clSegment*& Packet )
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
