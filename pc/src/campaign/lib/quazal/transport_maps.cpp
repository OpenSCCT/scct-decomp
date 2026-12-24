// transport_maps.cpp -- the maps of the reliable UDP transport
#include <map>

#include "mem_allocator.h"

namespace Quazal {

class PRUDPEndPoint;
class TransportStream;

} // namespace Quazal

template class std::map<unsigned short, Quazal::PRUDPEndPoint *, std::less<unsigned short>,
    Quazal::MemAllocator<std::pair<const unsigned short, Quazal::PRUDPEndPoint *> > >;

template class std::map<unsigned char, Quazal::TransportStream *, std::greater<unsigned char>,
    Quazal::MemAllocator<std::pair<const unsigned char, Quazal::TransportStream *> > >;
