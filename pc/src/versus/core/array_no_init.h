// array_no_init.h -- the type of an array member of a script class
//
// The class defaults have already filled the array when the constructor of its class runs, so the
// constructor of this type leaves it alone. Its destructor is the compiler's own and calls the one
// of TArray: the unwind code of the script classes reaches their arrays through such a function.
#ifndef VERSUS_CORE_ARRAY_NO_INIT_H
#define VERSUS_CORE_ARRAY_NO_INIT_H

#include "../../unreal_types.h"
#include "containers.h"

#endif
