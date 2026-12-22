// versus_ubi_group_maps.cpp -- the search of the group manager's map, instantiated on its own
//
// The caller that makes the compiler emit this copy of Rb_tree::find is the group manager's
// answer to a failed connection (0x252200), which does not match yet.
#include "versus_ubi_group_manager.h"

template class _STL::Rb_tree<unsigned short, UbiGroupMap::value_type,
    _STL::Select1st<UbiGroupMap::value_type, unsigned short>, _STL::less<unsigned short>,
    ExtAlloc::Allocator<UbiGroupMap::value_type> >;
