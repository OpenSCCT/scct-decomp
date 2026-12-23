// services_queue.cpp -- the queue of algorithm requests, instantiated on its own
//
// ServiceClient::~ServiceClient, which does not match yet, is what makes the compiler emit
// _List_base::clear.

#include "services.h"

template class _STL::_List_base<AlgorithmCall, ExtAlloc::Allocator<AlgorithmCall> >;
