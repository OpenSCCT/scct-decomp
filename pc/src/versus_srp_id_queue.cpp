// versus_srp_id_queue.cpp -- the queue of identifiers of the ubi.com reliable protocol

#include "versus_stlport_deque.h"

template class _STL::deque_base<unsigned short, ExtAlloc::Allocator<unsigned short> >;
template class _STL::deque<unsigned short, ExtAlloc::Allocator<unsigned short> >;
