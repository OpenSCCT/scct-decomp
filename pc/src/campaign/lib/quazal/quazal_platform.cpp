// quazal_platform.cpp -- functions at file offsets 0x498190 to 0x498210.

#include "quazal_globals.h"

// File offset 0x498190, VA 0x10d98190: it copies eight bytes from Source to Dest in reverse order.
// It has no this pointer. The function and parameter names are invented; the bytes are the
// binary's.

// Unk_10d98190
void Unk_10d98190(const unsigned char* Source, unsigned char* Dest)
{
    Dest[0] = Source[7];
    Dest[1] = Source[6];
    Dest[2] = Source[5];
    Dest[3] = Source[4];
    Dest[4] = Source[3];
    Dest[5] = Source[2];
    Dest[6] = Source[1];
    Dest[7] = Source[0];
}

// quazal_platform.cpp -- free function at VA 0x10d98200: passes its argument to the method
// at VA 0x10dc73d0 of the global object at VA 0x1131a730. All names are invented.

// Unk_10d98200
void Unk_10d98200(int Value)
{
    GUnk_1131a730.Unk_10dc73d0(Value);
}

// quazal_platform.cpp -- free function at VA 0x10d98210: passes its argument to the method
// at VA 0x10dc74f0 of the global object at VA 0x1131a730. All names are invented.

// Unk_10d98210
void Unk_10d98210(int Value)
{
    GUnk_1131a730.Unk_10dc74f0(Value);
}
