// call_register_map.cpp -- the map from the number of a remote call to its context, for CallRegister
#include <map>

#include "mem_allocator.h"

namespace Quazal {

class CallContext;

} // namespace Quazal

template class std::map<unsigned short, Quazal::CallContext *, std::less<unsigned short>,
    Quazal::MemAllocator<std::pair<const unsigned short, Quazal::CallContext *> > >;
