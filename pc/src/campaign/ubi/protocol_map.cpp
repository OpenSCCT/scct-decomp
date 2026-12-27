// protocol_map.cpp -- the tree that finds a protocol of the reliable connection by its number

#include "sr_protocol.h"

template class _STL::_Rb_tree<
    unsigned short, _STL::pair<const unsigned short, clSRProtocol*>,
    _STL::_Select1st<_STL::pair<const unsigned short, clSRProtocol*> >, _STL::less<unsigned short>,
    ExtAlloc::Allocator<_STL::pair<const unsigned short, clSRProtocol*> > >;
