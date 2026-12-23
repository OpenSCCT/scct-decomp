// no_init_byte_array_users.cpp -- ordinary callers for the byte array members of script
// classes
//
// Compiled without link-time code generation, as other retail objects that destroy these arrays
// are, so both destructors keep their ordinary convention.
#include "containers.h"

// Scaffolding for the link, not part of any unit.
void DestroyBytes(TArray<unsigned char> *Bytes, TArrayNoInit<unsigned char> *Members)
{
    Bytes->~TArray();
    Members->~TArrayNoInit();
}
void (*GNoInitDestroyBytes)(TArray<unsigned char> *, TArrayNoInit<unsigned char> *) =
    &DestroyBytes;
