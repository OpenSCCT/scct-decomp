// wide_char_array_destructor_users.cpp -- ordinary callers for the character array destructor
#include "containers.h"

// Scaffolding for the link, not part of the units.
void DestroyCharArrays(FArray *Array, TArray<unsigned short> *Characters)
{
    Array->~FArray();
    Characters->~TArray();
}
void (*GDestroyCharArrays)(FArray *, TArray<unsigned short> *) = &DestroyCharArrays;
