// call_context_map.cpp -- the map from the number of a call to its context
#include <map>

#include "mem_allocator.h"

namespace Quazal {

class CallContext;

} // namespace Quazal

template class std::map<unsigned int, Quazal::CallContext *, std::less<unsigned int>,
    Quazal::MemAllocator<std::pair<const unsigned int, Quazal::CallContext *> > >;
