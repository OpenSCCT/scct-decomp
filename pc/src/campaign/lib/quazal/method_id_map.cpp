// method_id_map.cpp -- the map from the name of a method to its number, for MethodIDGenerator
#include <map>

#include "mem_allocator.h"
#include "quazal_string.h"

namespace Quazal {

} // namespace Quazal

template class std::map<Quazal::String, unsigned short, std::less<Quazal::String>,
    Quazal::MemAllocator<std::pair<const Quazal::String, unsigned short> > >;
