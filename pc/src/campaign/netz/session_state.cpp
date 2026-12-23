// session_state.cpp -- functions at file offsets 0x5b800 to 0x5b950.

#include "netz_globals.h"
#include "../lib/win32/kernel32.h"

// Free function at VA 0x1095b800: constructs a local object from its argument with the constructor
// at VA 0x10d7cf00, passes it to the free function at VA 0x10d7db50, destroys it with the
// destructor at VA 0x10d7cf40 and returns 1. The class and function names are invented; the
// addresses are the binary's.

class UnkType_10d7cf00_05b800
{
public:
    UnkType_10d7cf00_05b800(int Value);
    ~UnkType_10d7cf00_05b800();

private:
    int unk_00;
};

void Unk_10d7db50(UnkType_10d7cf00_05b800& Value);

// Unk_1095b800
int Unk_1095b800(int Value)
{
    UnkType_10d7cf00_05b800 Local(Value);
    Unk_10d7db50(Local);
    return 1;
}

// Free function at VA 0x1095b880: returns 0 when the global at VA 0x111f559c is null; otherwise
// returns whether the free function at VA 0x10d810c0, which takes no arguments, returns 1. The
// function and global names are invented; the addresses are the binary's.

unsigned char Unk_10d810c0();

// Unk_1095b880
int Unk_1095b880()
{
    if ( GUnk_111f559c )
    {
        return Unk_10d810c0() == 1;
    }
    return 0;
}

// Free function at VA 0x1095b8e0: returns 0 when the global at VA 0x111f55f0 is 0; otherwise reads
// the global at VA 0x111f55ec inside the critical section at VA 0x111f555c and returns it. The
// function name is invented; the addresses are the binary's.

// Unk_1095b8e0
int Unk_1095b8e0()
{
    int Value = 0;
    if ( GUnk_111f55f0 )
    {
        EnterCriticalSection(&GUnk_111f555c);
        Value = GUnk_111f55ec;
        LeaveCriticalSection(&GUnk_111f555c);
    }
    return Value;
}

// Free function at VA 0x1095b950: returns 0 when the global at VA 0x111f55a8 holds no object;
// otherwise sets the global at VA 0x111f55cc and returns, as an int, the byte result of the
// object's method at VA 0x10d85b70 when its method at VA 0x10d844e0 returns true, or of its method
// at VA 0x10d85c20 otherwise. The class and function names are invented; the addresses are the
// binary's.

class UnkType_1095b950_111f55a8
{
public:
    bool Unk_10d844e0();
    unsigned char Unk_10d85b70();
    unsigned char Unk_10d85c20();
};

// Unk_1095b950
int Unk_1095b950()
{
    if ( !GUnk_111f55a8 )
    {
        return 0;
    }
    GUnk_111f55cc = 1;
    if ( static_cast<UnkType_1095b950_111f55a8*>(GUnk_111f55a8)->Unk_10d844e0() )
    {
        return static_cast<UnkType_1095b950_111f55a8*>(GUnk_111f55a8)->Unk_10d85b70();
    }
    return static_cast<UnkType_1095b950_111f55a8*>(GUnk_111f55a8)->Unk_10d85c20();
}
