// station_address_map.cpp -- the map from a station to its addresses, for StationManager
#include <map>

#include "station_address.h"

#include "do_handle.h"
#include "list.h"
#include "mem_allocator.h"

template class std::map<Quazal::DOHandle, Quazal::List<Quazal::StationURL>, std::less<Quazal::DOHandle>,
    Quazal::MemAllocator<std::pair<const Quazal::DOHandle, Quazal::List<Quazal::StationURL> > > >;
