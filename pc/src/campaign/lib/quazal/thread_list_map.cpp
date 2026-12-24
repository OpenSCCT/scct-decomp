// thread_list_map.cpp -- the map from a thread to its list, for a ThreadVariable of SystemComponents
#include <map>
#include <list>

#include "mem_allocator.h"
#include "list.h"

namespace Quazal {

class SystemComponent;

} // namespace Quazal

template class std::map<unsigned int, Quazal::List<Quazal::SystemComponent *>, std::less<unsigned int>,
    Quazal::MemAllocator<std::pair<const unsigned int, Quazal::List<Quazal::SystemComponent *> > > >;
