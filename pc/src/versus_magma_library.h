#ifndef VERSUS_MAGMA_LIBRARY_H
#define VERSUS_MAGMA_LIBRARY_H

// What every source of the Magma library starts from: its allocator and its standard containers.
// They allocate through the engine, not through the C++ library DLL, so their members are Magma's
// own copies. The original had this in a precompiled header, which is why the members the C++
// library DLL exports stay calls.

#include "versus_build.h"
#include "unreal_types.h"

#include "versus_mgm_allocator.h"
#include <list>
#include "versus_mgm_heap.h"

#endif
