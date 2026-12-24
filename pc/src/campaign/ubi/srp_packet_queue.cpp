// srp_packet_queue.cpp -- the queue of received packets of the ubi.com reliable protocol

#include "../lib/stlport/stlport_deque.h"

template class _STL::deque_base<unsigned short, ExtAlloc::Allocator<unsigned short> >;
template class _STL::deque<unsigned short, ExtAlloc::Allocator<unsigned short> >;

class clSegment;

template class _STL::deque_base<clSegment*, ExtAlloc::Allocator<clSegment*> >;
template class _STL::deque<clSegment*, ExtAlloc::Allocator<clSegment*> >;
