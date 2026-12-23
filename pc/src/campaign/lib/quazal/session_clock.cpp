// session_clock.cpp -- functions at file offsets 0x4f0900 to 0x4f1d10.

#include "quazal_globals.h"

// Function at VA 0x10df0900: sets the setting at VA 0x111cdd68 to its argument, after the one-time
// setup at VA 0x10df08c0 has stored the defaults (10 at 0x111cdd64, 2000 at 0x111cdd60, 10 at
// 0x111cdd68); refuses zero through the function at VA 0x10d977f0 with code 0xe0000012 and returns
// false. The function names are invented; the codes, the defaults and the addresses are the
// binary's.

void Unk_10d977f0(int Arg0, int Arg1, unsigned int Code, int Arg3);

void Unk_10df08c0();

bool Unk_10df0900(unsigned int Value);

inline void Unk_10df08c0_SetB(unsigned int Value)
{
    Unk_10df08c0();
    GUnk_111cdd64 = Value;
}

inline void Unk_10df08c0_SetA(unsigned int Value)
{
    Unk_10df08c0();
    GUnk_111cdd60 = Value;
}

// Unk_10df08c0
void Unk_10df08c0()
{
    static bool Done = false;
    if ( !Done )
    {
        Done = true;
        Unk_10df08c0_SetB(10);
        Unk_10df08c0_SetA(2000);
        Unk_10df0900(10);
    }
}

// Unk_10df0900
bool Unk_10df0900(unsigned int Value)
{
    Unk_10df08c0();
    if ( !( Value > 0 ) )
    {
        Unk_10d977f0(0, 0, 0xe0000012, 0);
        return false;
    }
    GUnk_111cdd68 = Value;
    return true;
}

// File offset 0x4f1d10, VA 0x10df1d10: the constructor passes the address of the function at
// 0x10df1cf0 to the cdecl function at 0x10d830b0. guess: it registers a callback. The class and
// function names are invented; the offset and the bytes are the binary's.

void Unk_10df1cf0();

void Unk_10d830b0(void (*Function)());

class UnkType_10df1d10
{
public:
    UnkType_10df1d10();
};

// UnkType_10df1d10::UnkType_10df1d10
UnkType_10df1d10::UnkType_10df1d10()
{
    Unk_10d830b0(Unk_10df1cf0);
}
