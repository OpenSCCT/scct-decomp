// sim_station.cpp -- functions at file offsets 0x4f6820 to 0x4f7a80.

#include "quazal_globals.h"

// File offset 0x4f6820, VA 0x10df6820: a constructor: it zeroes a two-word pair at 0x4, an array of
// twenty such pairs at 0x10 and the words at 0x0 and 0xb0. The class, structure and member names
// are invented; the offsets and the bytes are the binary's.

struct UnkType_10df6820_Pair
{
    UnkType_10df6820_Pair()
    {
        unk_0 = 0;
        unk_4 = 0;
    }

    int unk_0;
    int unk_4;
};

class UnkType_10df6820
{
public:
    UnkType_10df6820();

    int unk_0;
    UnkType_10df6820_Pair unk_4;
    int unk_c;
    UnkType_10df6820_Pair unk_10[20];
    int unk_b0;
};

// UnkType_10df6820::UnkType_10df6820
UnkType_10df6820::UnkType_10df6820()
{
    unk_0 = 0;
    unk_b0 = 0;
}

// Method at VA 0x10df7400: if the pointer at 0x00 is null it reports the code 0xa0030004 through
// the function at VA 0x10d977f0 and returns false; otherwise it looks up an object from bits 22-31
// of the pointee's member at 0x2c (function at VA 0x10d83ac0), calls its virtual slot 15 with the
// global at VA 0x1131b3ac, and on a false result reports 0xe003000c and returns false. The class,
// method and member names are invented; the codes, slot and addresses are the binary's.

class UnkType_10df7400_Target
{
public:
    unsigned char unk_00[0x2c];
    unsigned int unk_2c;
};

class UnkType_10df7400_Found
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
    virtual bool VirtualSlot15(UnkType_1131b3ac* Value);
};

void Unk_10d977f0(int Arg0, int Arg1, unsigned int Code, int Arg3);

UnkType_10df7400_Found* Unk_10d83ac0(unsigned int Index);

class UnkType_10df7400
{
public:
    bool Unk_10df7400();

    UnkType_10df7400_Target* unk_00;
};

// UnkType_10df7400::Unk_10df7400
bool UnkType_10df7400::Unk_10df7400()
{
    if ( unk_00 == 0 )
    {
        Unk_10d977f0(0, 0, 0xa0030004, 0);
        return false;
    }
    if ( !Unk_10d83ac0(unk_00->unk_2c >> 22)->VirtualSlot15(GUnk_1131b3ac) )
    {
        Unk_10d977f0(0, 0, 0xe003000c, 0);
        return false;
    }
    return true;
}

// File offset 0x4f7750, VA 0x10df7750: it returns the int at offset 0 when the method at 0x10df7400
// returns true, and 0 otherwise. The class, method and member names are invented; the offset and
// the bytes are the binary's.

class UnkType_10df7750
{
public:
    int unk_0;

    bool Unk_10df7400();
    int Unk_10df7750();
};

// UnkType_10df7750::Unk_10df7750
int UnkType_10df7750::Unk_10df7750()
{
    if ( !Unk_10df7400() )
    {
        return 0;
    }
    return unk_0;
}

// Method at VA 0x10df7a80: when virtual slot 1 of its argument returns 5 and the pointer selected
// by the index from the function at VA 0x10d98f30 (the global at VA 0x1131b3bc for index zero, else
// an entry of the array at VA 0x1131b3b8) is this object, it clears that pointer. The class and
// method names are invented; the slot, the value and the addresses are the binary's.

class UnkType_10df7a80_Arg
{
public:
    virtual void VirtualSlot0();
    virtual int VirtualSlot1();
};

int Unk_10d98f30();

class UnkType_10df7a80
{
public:
    void Unk_10df7a80(UnkType_10df7a80_Arg* Arg);
};

// UnkType_10df7a80::Unk_10df7a80
void UnkType_10df7a80::Unk_10df7a80(UnkType_10df7a80_Arg* Arg)
{
    if ( Arg->VirtualSlot1() == 5 )
    {
        int Index = Unk_10d98f30();
        void** Slot = Index == 0 ? &GUnk_1131b3bc : &GUnk_1131b3b8[Index];
        if ( this == *Slot )
        {
            Index = Unk_10d98f30();
            if ( Index == 0 )
            {
                GUnk_1131b3bc = 0;
            }
            else
            {
                GUnk_1131b3b8[Index] = 0;
            }
        }
    }
}
