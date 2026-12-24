// protocol_map.cpp -- the map from the number of a protocol to the protocol, for ProtocolRequestBroker
#include <map>

#include "mem_allocator.h"

namespace Quazal {

class Protocol;

} // namespace Quazal

template class std::map<unsigned char, Quazal::Protocol *, std::less<unsigned char>,
    Quazal::MemAllocator<std::pair<const unsigned char, Quazal::Protocol *> > >;
