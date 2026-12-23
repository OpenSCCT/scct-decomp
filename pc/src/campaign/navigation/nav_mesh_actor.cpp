// nav_mesh_actor.cpp -- virtual function 42 of ANavMeshActor.

#include "../core/allocator_global.h"

// Method at VA 0x109c6930 taking a key and flags: when flag 0x2000 is set, looks the key up through
// the method at VA 0x10990be0 of the member at 0x340 and returns 0 when that succeeds; otherwise
// returns the method at VA 0x109906e0 called with the key and the flags with 0x10000 added. The
// class, member and method names are invented; the offsets, the flag values and the addresses are
// the binary's.

class UnkType_109c6930_Map
{
public:
    int Unk_10990be0(int& Key, int& Value);
};

class UnkType_109c6930
{
public:
    int Unk_109c6930(int Key, int Flags);
    int Unk_109906e0(int Key, int Flags);

private:
    unsigned char unk_00[0x340];
    UnkType_109c6930_Map unk_340;
};

// UnkType_109c6930::Unk_109c6930
int UnkType_109c6930::Unk_109c6930(int Key, int Flags)
{
    if ( Flags & 0x2000 )
    {
        int Value = 0;
        int Found = Key;
        if ( unk_340.Unk_10990be0(Found, Value) )
        {
            return 0;
        }
    }
    return Unk_109906e0(Key, Flags | 0x10000);
}

// Destructor at VA 0x109c6a20 of a class with two dynamic arrays (data pointer, count, capacity) at
// 0x04 and 0x10: destroys them in reverse order; each passes 0, its count and the element size 4 to
// the method at VA 0x10929170, frees its data (when set) through virtual slot 2 of the allocator
// global at VA 0x111c88a0 and zeroes its three members. The class, member and method names are
// invented; the offsets and the addresses are the binary's.

class UnkType_109c6a20_Array
{
public:
    ~UnkType_109c6a20_Array()
    {
        Unk_10929170(0, unk_04, 4);
        if ( unk_00 )
        {
            GUnk_111c88a0->Free(unk_00);
        }
        unk_00 = 0;
        unk_04 = unk_08 = 0;
    }

    void Unk_10929170(int Index, int Count, int ElementSize);

private:
    void* unk_00;
    int unk_04;
    int unk_08;
};

class UnkType_109c6a20
{
public:
    ~UnkType_109c6a20();

private:
    int unk_00;
    UnkType_109c6a20_Array unk_04;
    UnkType_109c6a20_Array unk_10;
};

// UnkType_109c6a20::~UnkType_109c6a20
UnkType_109c6a20::~UnkType_109c6a20()
{
}
