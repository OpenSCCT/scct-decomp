// versus_ubi_services_queue.cpp -- the queue of algorithm requests, instantiated on its own
//
// ServiceClient::~ServiceClient, which does not match yet, is what makes the compiler emit
// _List_base::clear.

#include "versus_ubi_services.h"

template class _STL::_List_base<AlgorithmRequest, ExtAlloc::Allocator<AlgorithmRequest> >;
