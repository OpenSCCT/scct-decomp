#ifndef VERSUS_MAGMA_CONTAINERS_H
#define VERSUS_MAGMA_CONTAINERS_H

// The Magma library's standard containers: they allocate through the engine's operator new
// and delete, not through the C++ library DLL, so their members are Magma's own copies.

#include "unreal_types.h"
#include "versus_mgm_heap.h"

#endif
