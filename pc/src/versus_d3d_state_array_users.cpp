// versus_d3d_state_array_users.cpp -- an ordinary caller of FArray::Add, as link context
//
// Retail's copy of FArray::Add (0x44e0) comes from an object that was built without link-time code
// generation. Compiled without /GL, this caller holds the function to the ordinary convention in
// the same way: a caller that does not expand it has to give up eax, ecx and edx.
#include "versus_d3d_setups.h"

INT AddOne(FArray *Array, INT Count, INT ElementSize)
{
    return Array->Add(Count, ElementSize);
}
