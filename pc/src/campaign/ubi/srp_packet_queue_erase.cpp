// srp_packet_queue_erase.cpp -- deletes the received packets of the ubi.com protocol

#include "srp_packet.h"

template class clPointerDeque<clSegment>;
template class _STL::deque<clSegment*, ExtAlloc::Allocator<clSegment*> >;
