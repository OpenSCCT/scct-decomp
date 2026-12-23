// app_exit.cpp -- functions at file offsets 0x3d0df0 to 0x3d19a0.

#include "core_globals.h"
#include "../lib/win32/kernel32.h"

// A free function at VA 0x10cd0df0: when its argument is not zero it calls the Win32 ExitProcess
// with 1; it then sets the global at VA 0x112327bc to 1. The function, parameter and global names
// are invented; ExitProcess is the import's name.

// Unk_10cd0df0
void Unk_10cd0df0(int Value)
{
    if ( Value )
    {
        ExitProcess(1);
    }
    GUnk_112327bc = 1;
}

// A free function at VA 0x10cd19a0 that stores the address of the function at VA 0x10cd1980 in the
// global at VA 0x111c8d40 and copies the global at VA 0x112d7160 to the one at VA 0x112d716c. The
// names are invented; the addresses are the binary's.

void Unk_10cd1980();

// Unk_10cd19a0
void Unk_10cd19a0()
{
    GUnk_111c8d40 = Unk_10cd1980;
    GUnk_112d716c = GUnk_112d7160;
}
