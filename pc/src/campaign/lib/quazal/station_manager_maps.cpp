// station_manager_maps.cpp -- the maps of StationManager by the number of a station
#include <map>
#include <list>

#include "mem_allocator.h"
#include "list.h"

namespace Quazal {

struct StationSlot;

} // namespace Quazal

template class std::map<unsigned int, Quazal::StationSlot *, std::less<unsigned int>,
    Quazal::MemAllocator<std::pair<const unsigned int, Quazal::StationSlot *> > >;

template class std::map<unsigned int, Quazal::List<unsigned int>, std::less<unsigned int>,
    Quazal::MemAllocator<std::pair<const unsigned int, Quazal::List<unsigned int> > > >;
