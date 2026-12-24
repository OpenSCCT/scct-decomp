// list.h -- the list of the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_LIST_H
#define CAMPAIGN_QUAZAL_LIST_H

#include <list>

#include "mem_allocator.h"
#include "root_object.h"

namespace Quazal {

// A standard list that lives on the library's heap with its nodes. The name is invented.
template<class T> class List : public std::list<T, MemAllocator<T> >, public RootObject {
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_LIST_H
