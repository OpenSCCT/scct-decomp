// magma_singletons.cpp -- functions at file offsets 0x4259a0 to 0x439570.

#include "magma_globals.h"

// Free function at VA 0x10d259a0: deletes the object the global at VA 0x11317ab0 points to through
// its virtual destructor and clears the global. All names are invented.

// Unk_10d259a0
void Unk_10d259a0()
{
    delete GUnk_11317ab0;
    GUnk_11317ab0 = 0;
}

// Free function at VA 0x10d38ec0: deletes the object the global at VA 0x11317d04 points to through
// its virtual destructor and clears the global. All names are invented.

// Unk_10d38ec0
void Unk_10d38ec0()
{
    delete GUnk_11317d04;
    GUnk_11317d04 = 0;
}

// Free function at VA 0x10d39570: deletes the object the global at VA 0x11317d30 points to through
// its virtual destructor and clears the global. All names are invented.

// Unk_10d39570
void Unk_10d39570()
{
    delete GUnk_11317d30;
    GUnk_11317d30 = 0;
}
