// srp_packet_queue.cpp -- the queue of received packets of the ubi.com reliable protocol

#include "../lib/stlport/stlport_deque.h"

template class _STL::deque_base<unsigned short, ExtAlloc::Allocator<unsigned short> >;
template class _STL::deque<unsigned short, ExtAlloc::Allocator<unsigned short> >;

class SrpPacket;

template class _STL::deque_base<SrpPacket*, ExtAlloc::Allocator<SrpPacket*> >;
template class _STL::deque<SrpPacket*, ExtAlloc::Allocator<SrpPacket*> >;
