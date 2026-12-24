// do_class_map.cpp -- the map from the number of a class of duplicated objects to its entry
#include <map>

#include "mem_allocator.h"

namespace Quazal {

class DOClass;

} // namespace Quazal

template class std::map<unsigned char, Quazal::DOClass *, std::less<unsigned char>,
    Quazal::MemAllocator<std::pair<const unsigned char, Quazal::DOClass *> > >;
