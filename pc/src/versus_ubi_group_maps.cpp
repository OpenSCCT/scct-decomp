// versus_ubi_group_maps.cpp -- the search of the service proxy's map, instantiated on its own
//
// The caller that makes the compiler emit this copy of _Rb_tree::find is the service proxy's
// answer to a failed connection (0x252200), which does not match yet.
#include "versus_ubi_service_proxy.h"

template class _STL::_Rb_tree<unsigned short, ServiceServerMap::value_type,
    _STL::_Select1st<ServiceServerMap::value_type>, _STL::less<unsigned short>,
    ExtAlloc::Allocator<ServiceServerMap::value_type> >;
