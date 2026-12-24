// duplicated_object_map.cpp -- the map from the number of a duplicated object to the object
#include <map>

#include "mem_allocator.h"

namespace Quazal {

class DuplicatedObject;

} // namespace Quazal

template class std::map<unsigned int, Quazal::DuplicatedObject *, std::less<unsigned int>,
    Quazal::MemAllocator<std::pair<const unsigned int, Quazal::DuplicatedObject *> > >;
