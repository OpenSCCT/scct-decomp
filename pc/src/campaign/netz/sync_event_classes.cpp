// sync_event_classes.cpp -- functions at file offsets 0x19f210 to 0x1a0470.

#include "netz_globals.h"

// Free function at VA 0x10a9f210: calls the free function at VA 0x10d86a90 with the value of the
// global at VA 0x111fa6d0 and its argument, and returns the result. The function and global names
// are invented; the addresses are the binary's.

int Unk_10d86a90(int Value, int Arg);

// Unk_10a9f210
int Unk_10a9f210(int Arg)
{
    return Unk_10d86a90(GUnk_111fa6d0, Arg);
}

// Free function at VA 0x10a9fcb0: calls the free function at VA 0x10d86a90 with the value of the
// global at VA 0x111fa6d4 and its argument, and returns the result. The function and global names
// are invented; the addresses are the binary's.

// Unk_10a9fcb0
int Unk_10a9fcb0(int Arg)
{
    return Unk_10d86a90(GUnk_111fa6d4, Arg);
}

// Free function at VA 0x10aa0470: calls the free function at VA 0x10d86a90 with the value of the
// global at VA 0x111fa6d8 and its argument, and returns the result. The function and global names
// are invented; the addresses are the binary's.

// Unk_10aa0470
int Unk_10aa0470(int Arg)
{
    return Unk_10d86a90(GUnk_111fa6d8, Arg);
}
