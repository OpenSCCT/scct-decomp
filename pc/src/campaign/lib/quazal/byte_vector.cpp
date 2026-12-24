// byte_vector.cpp -- the growing array of bytes, used by StationURL
#include <vector>

#include "mem_allocator.h"

template class std::vector<unsigned char, Quazal::MemAllocator<unsigned char> >;
