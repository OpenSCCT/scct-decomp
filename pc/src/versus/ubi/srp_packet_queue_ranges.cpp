// srp_packet_queue_ranges.cpp -- iterator arithmetic and range helpers of the queue of
// received packets of the ubi.com reliable protocol

#include "../lib/stlport/stlport_deque.h"

class SrpPacket;

template struct _STL::deque_iterator<SrpPacket*>;
template void _STL::_Destroy( _STL::deque_iterator<SrpPacket*>, _STL::deque_iterator<SrpPacket*> );
template _STL::deque_iterator<SrpPacket*> _STL::copy( _STL::deque_iterator<SrpPacket*>,
    _STL::deque_iterator<SrpPacket*>, _STL::deque_iterator<SrpPacket*> );
