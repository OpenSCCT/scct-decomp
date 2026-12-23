// byte_array_link.cpp -- the byte array's destructor, linked in as context
//
// The body follows the unit versus-vd-147e0. Never a unit of its own; noinline stands for the
// callers this link does not have.

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_free.h"

// template TArray::~TArray
template<> __declspec(noinline) TArray<BYTE>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(BYTE));
}
