// versus_srp_endpoint_map.cpp -- lookups in the map from a port to its shared socket, for the
// ubi.com reliable protocol

#include "versus_srp_endpoint.h"

typedef _STL::pair<const unsigned short, SrpEndpoint*> EndpointEntry;

template struct _STL::hashtable_iterator<EndpointEntry, unsigned short,
    _STL::hash<unsigned short>, _STL::select_first<EndpointEntry, unsigned short>,
    _STL::equal_to<unsigned short>, ExtAlloc::Allocator<EndpointEntry> >;
template class _STL::hash_map<unsigned short, SrpEndpoint*>;
