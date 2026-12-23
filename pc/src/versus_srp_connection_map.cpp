// versus_srp_connection_map.cpp -- the hash tables from an identifier to a connection and from a
// port to its socket, instantiated for the ubi.com reliable protocol

#include "versus_srp_endpoint.h"

template class _STL::vector<void*,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, SrpConnection*> > >;
template class _STL::hashtable<_STL::pair<const unsigned short, SrpConnection*>, unsigned short,
    _STL::hash<unsigned short>,
    _STL::select_first<_STL::pair<const unsigned short, SrpConnection*>, unsigned short>,
    _STL::equal_to<unsigned short>,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, SrpConnection*> > >;
template class _STL::hashtable<_STL::pair<const unsigned short, SrpEndpoint*>, unsigned short,
    _STL::hash<unsigned short>,
    _STL::select_first<_STL::pair<const unsigned short, SrpEndpoint*>, unsigned short>,
    _STL::equal_to<unsigned short>,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, SrpEndpoint*> > >;
