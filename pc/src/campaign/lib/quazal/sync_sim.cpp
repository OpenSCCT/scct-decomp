// sync_sim.cpp -- functions at file offsets 0x4f2380 to 0x4f3660.

#include "quazal_globals.h"

// Method at VA 0x10df2380: if the pointer at 0x00 is null it reports the code 0xa0030004 through
// the function at VA 0x10d977f0 and returns false; otherwise it looks up an object from bits 22-31
// of the pointee's member at 0x2c (function at VA 0x10d83ac0), calls its virtual slot 15 with the
// global at VA 0x1131b384, and on a false result reports 0xe003000c and returns false. The class,
// method and member names are invented; the codes, slot and addresses are the binary's.

class UnkType_10df2380_Target
{
public:
    unsigned char unk_00[0x2c];
    unsigned int unk_2c;
};

class UnkType_10df2380_Found
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual bool VirtualSlot15(UnkType_1131b384* Value);
};

void Unk_10d977f0(int Arg0, int Arg1, unsigned int Code, int Arg3);

UnkType_10df2380_Found* Unk_10d83ac0(unsigned int Index);

class UnkType_10df2380
{
public:
    bool Unk_10df2380();

    UnkType_10df2380_Target* unk_00;
};

// UnkType_10df2380::Unk_10df2380
bool UnkType_10df2380::Unk_10df2380()
{
    if ( unk_00 == 0 )
    {
        Unk_10d977f0(0, 0, 0xa0030004, 0);
        return false;
    }
    if ( !Unk_10d83ac0(unk_00->unk_2c >> 22)->VirtualSlot15(GUnk_1131b384) )
    {
        Unk_10d977f0(0, 0, 0xe003000c, 0);
        return false;
    }
    return true;
}

// File offset 0x4f2840, VA 0x10df2840: it returns the int at offset 0 when the method at 0x10df2380
// returns true, and 0 otherwise. The class, method and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_10df2840
{
public:
    int unk_0;

    bool Unk_10df2380();
    int Unk_10df2840();
};

// UnkType_10df2840::Unk_10df2840
int UnkType_10df2840::Unk_10df2840()
{
    if ( !Unk_10df2380() )
    {
        return 0;
    }
    return unk_0;
}

// File offset 0x4f2860, VA 0x10df2860: it returns the int at offset 0 when the method at 0x10df2380
// returns true, and 0 otherwise; the same bytes as 0x4f2840. The class, method and member names are
// invented; the offset and the bytes are the binary's.

class UnkType_10df2860
{
public:
    int unk_0;

    bool Unk_10df2380();
    int Unk_10df2860();
};

// UnkType_10df2860::Unk_10df2860
int UnkType_10df2860::Unk_10df2860()
{
    if ( !Unk_10df2380() )
    {
        return 0;
    }
    return unk_0;
}

// File offset 0x4f28a0, VA 0x10df28a0: it returns the int at offset 0 when the method at 0x10df2550
// returns true, and 0 otherwise. The class, method and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_10df28a0
{
public:
    int unk_0;

    bool Unk_10df2550();
    int Unk_10df28a0();
};

// UnkType_10df28a0::Unk_10df28a0
int UnkType_10df28a0::Unk_10df28a0()
{
    if ( !Unk_10df2550() )
    {
        return 0;
    }
    return unk_0;
}

// File offset 0x4f2d70, VA 0x10df2d70: when the halfword Id differs from the last one kept at 0xa0
// (or none is kept, byte at 0xa2 clear) it keeps Id and marks slot Index modulo 40 of the four-byte
// entries at 0x0 with a set byte and Id. It returns true. The class, method, structure, member and
// parameter names are invented; the offsets and the bytes are the binary's.

struct UnkType_10df2d70_Slot
{
    unsigned char unk_0;
    unsigned char unk_1;
    unsigned short unk_2;
};

class UnkType_10df2d70
{
public:
    bool Unk_10df2d70(const unsigned int& Index, const unsigned short& Id);

    UnkType_10df2d70_Slot unk_0[40];
    unsigned short unk_a0;
    unsigned char unk_a2;
};

// UnkType_10df2d70::Unk_10df2d70
bool UnkType_10df2d70::Unk_10df2d70(const unsigned int& Index, const unsigned short& Id)
{
    if ( unk_a2 == 0 || unk_a0 != Id )
    {
        UnkType_10df2d70_Slot* Slot;

        unk_a2 = 1;
        unk_a0 = Id;
        Slot = &unk_0[Index % 40];
        Slot->unk_0 = 1;
        Slot->unk_2 = Id;
    }
    return true;
}

// Method at VA 0x10df3660: fills a local object through the method at VA 0x10df3050 with its first
// argument and, when that succeeds, returns the local's method at VA 0x10d94df0 called with its
// second argument; otherwise returns false. The class, method and parameter names are invented; the
// addresses are the binary's.

class UnkType_10df3660_Local
{
public:
    UnkType_10df3660_Local();
    ~UnkType_10df3660_Local();
    bool Unk_10d94df0(int Arg);

    unsigned char unk_00[0x5c];
};

class UnkType_10df3660
{
public:
    bool Unk_10df3660(int Arg0, int Arg1);
    bool Unk_10df3050(UnkType_10df3660_Local* Local, int Arg);
};

// UnkType_10df3660::Unk_10df3660
bool UnkType_10df3660::Unk_10df3660(int Arg0, int Arg1)
{
    UnkType_10df3660_Local Local;
    if ( Unk_10df3050(&Local, Arg0) )
    {
        return Local.Unk_10d94df0(Arg1);
    }
    return false;
}
