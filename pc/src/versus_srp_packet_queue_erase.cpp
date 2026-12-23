// versus_srp_packet_queue_erase.cpp -- deletes the received packets of the ubi.com protocol

#include "versus_srp_packet.h"

template class TUbiOwnedQueue<SrpPacket>;
template class _STL::deque<SrpPacket*, ExtAlloc::Allocator<SrpPacket*> >;
