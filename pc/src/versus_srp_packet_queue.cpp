// versus_srp_packet_queue.cpp -- the queue of received packets of the ubi.com reliable protocol

#include "versus_stlport_deque.h"

class SrpPacket;

template class _STL::deque_base<SrpPacket*, ExtAlloc::Allocator<SrpPacket*> >;
template class _STL::deque<SrpPacket*, ExtAlloc::Allocator<SrpPacket*> >;
