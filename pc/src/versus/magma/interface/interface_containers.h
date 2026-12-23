#ifndef VERSUS_MAGMA_INTERFACE_INTERFACE_CONTAINERS_H
#define VERSUS_MAGMA_INTERFACE_INTERFACE_CONTAINERS_H

// The Magma library's standard containers: they allocate through the engine's operator new
// and delete, not through the C++ library DLL, so their members are Magma's own copies.

#include "../../../unreal_types.h"
#include "../heap.h"

#endif
