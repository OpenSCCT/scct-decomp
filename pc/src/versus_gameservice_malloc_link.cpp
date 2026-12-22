// versus_gameservice_malloc_link.cpp -- link context for units that store near a use of GMalloc
//
// This file is never a unit of its own. Retail also reaches GMalloc from objects built without
// link-time code generation, so the linker has to assume that a store through a pointer may change
// it. Its address has the same effect.
#include "versus_gameservice.h"

FMalloc **GMallocLinkAddress = &GMalloc;
