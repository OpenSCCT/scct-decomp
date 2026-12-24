// transport_vector.cpp -- the growing array of the transports of a network
#include <vector>

#include "mem_allocator.h"

namespace Quazal {

class RootTransport;

} // namespace Quazal

template class std::vector<Quazal::RootTransport *, Quazal::MemAllocator<Quazal::RootTransport *> >;
