// config_cache.cpp -- functions at file offsets 0x22300 to 0x24610.

#include "allocator_global.h"

// Method at VA 0x10922300 taking three values: passes the first two, the value the free function at
// VA 0x10ccb530 returns, 0x400 and the third to its virtual slot 4 (vtable offset 0x10), and
// returns that value. The class and function names are invented; the constant, the slot and the
// address are the binary's.

int Unk_10ccb530();

class UnkType_10922300
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4(int Arg0, int Arg1, int Value, int Size, int Arg2);

    int Unk_10922300(int Arg0, int Arg1, int Arg2);
};

// UnkType_10922300::Unk_10922300
int UnkType_10922300::Unk_10922300(int Arg0, int Arg1, int Arg2)
{
    int Value = Unk_10ccb530();
    VirtualSlot4(Arg0, Arg1, Value, 0x400, Arg2);
    return Value;
}

// Free function at VA 0x10924610: allocates a 0x30-byte object through slot 0 of the allocator the
// global at VA 0x111c88a0 points to, tagged "FConfigCacheIni", constructs it with the constructor
// at VA 0x10922260 when the allocation succeeds and returns it. The class and function names are
// invented; the size, the tag and the addresses are the binary's.

inline void* operator new(unsigned int Size, const unsigned short* Tag)
{
    return GUnk_111c88a0->Malloc(Size, Tag);
}

class UnkType_10922260_024610
{
public:
    UnkType_10922260_024610();

private:
    unsigned char unk_00[0x30];
};

// Unk_10924610
UnkType_10922260_024610* Unk_10924610()
{
    return new(L"FConfigCacheIni") UnkType_10922260_024610;
}
