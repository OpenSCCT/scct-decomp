// versus_array_add_zeroed_link.cpp -- FArray::AddZeroed as the link of its callers sees it
//
// The body follows the unit versus-array-add-zeroed. It clears the new elements with the inline
// assembly of appMemzero, which is why callers pass every argument on the stack.

#include "versus_core_class.h"
#include "versus_app_memzero.h"

// FArray::AddZeroed
__declspec(noinline) INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}
