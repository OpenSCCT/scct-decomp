// vector.h -- the growing array of the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_VECTOR_H
#define CAMPAIGN_QUAZAL_VECTOR_H

#include <vector>

#include "mem_allocator.h"
#include "root_object.h"

namespace Quazal {

// A standard vector that lives on the library's heap with its elements. The name is invented.
template<class T> class Vector : public std::vector<T, MemAllocator<T> >, public RootObject {
public:
    Vector() {}
    explicit Vector(unsigned int count) : std::vector<T, MemAllocator<T> >(count) {}
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_VECTOR_H
