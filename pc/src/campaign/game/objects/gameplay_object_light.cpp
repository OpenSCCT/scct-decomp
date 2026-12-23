// gameplay_object_light.cpp -- virtual function 80 of AEGameplayObjectLight.

#include "../../core/allocator_global.h"

// Method at VA 0x10bf2b60: calls the method at VA 0x10a93120, then for every 12-byte entry of the
// array at 0x3fc (count at 0x400) whose pointer is set, calls the method at VA 0x10c17fe0 on that
// pointer with this object and whether the entry's byte at 0x04 is zero; finally sets bit 1 of the
// word at 0x34. The class, member and method names are invented; the offsets and the addresses are
// the binary's.

class UnkType_10bf2b60;

class UnkType_10bf2b60_Item
{
public:
    void Unk_10c17fe0(UnkType_10bf2b60* Owner, int Flag);
};

class UnkType_10bf2b60_Entry
{
public:
    UnkType_10bf2b60_Item* unk_00;
    unsigned char unk_04;
    unsigned char unk_05[0x0c - 0x05];
};

class UnkType_10bf2b60
{
public:
    void Unk_10bf2b60();
    void Unk_10a93120();

private:
    unsigned char unk_00[0x34];
    int unk_34;
    unsigned char unk_38[0x3fc - 0x38];
    UnkType_10bf2b60_Entry* unk_3fc;
    int unk_400;
};

// UnkType_10bf2b60::Unk_10bf2b60
void UnkType_10bf2b60::Unk_10bf2b60()
{
    Unk_10a93120();
    for ( int Index = 0; Index < unk_400; Index++ )
    {
        UnkType_10bf2b60_Entry& Entry = unk_3fc[Index];
        if ( Entry.unk_00 )
        {
            Entry.unk_00->Unk_10c17fe0(this, !Entry.unk_04);
        }
    }
    unk_34 |= 2;
}

// Method at VA 0x10bf2f80: makes a function-local static name L"s_On" on first use (through the
// name constructor at VA 0x10cd4790 with 2); returns 0 when bit 0 of the word at 0x40c is set, the
// object at 0x6c is set and the name its method at VA 0x10cee180 returns differs from that one;
// otherwise returns what the method at VA 0x10be9a30 returns. The class, member and method names
// are invented; the offsets, the string and the addresses are the binary's.

class UnkType_10bf2f80_Name
{
public:
    UnkType_10bf2f80_Name(const unsigned short* Text, int FindType);

    int operator!=(const UnkType_10bf2f80_Name& Other) const
    {
        return unk_00 != Other.unk_00;
    }

private:
    int unk_00;
};

class UnkType_10bf2f80_6c
{
public:
    UnkType_10bf2f80_Name Unk_10cee180();
};

class UnkType_10bf2f80
{
public:
    int Unk_10bf2f80();
    int Unk_10be9a30();

private:
    unsigned char unk_00[0x6c];
    UnkType_10bf2f80_6c* unk_6c;
    unsigned char unk_70[0x40c - 0x70];
    int unk_40c;
};

// UnkType_10bf2f80::Unk_10bf2f80
int UnkType_10bf2f80::Unk_10bf2f80()
{
    static UnkType_10bf2f80_Name On(L"s_On", 2);
    if ( ( unk_40c & 1 ) && unk_6c && unk_6c->Unk_10cee180() != On )
    {
        return 0;
    }
    return Unk_10be9a30();
}

// A member function at VA 0x10bf3490: when the pointer at 0x420 is not null it calls virtual slot 9
// of its object; it then clears the pointer. The class, method and member names are invented; the
// offsets and the slot are the binary's.

class UnkType_10bf3490_Item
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
};

class UnkType_10bf3490
{
public:
    void Unk_10bf3490();

private:
    unsigned char unk_000[0x420];
    UnkType_10bf3490_Item* unk_420;
};

// UnkType_10bf3490::Unk_10bf3490
void UnkType_10bf3490::Unk_10bf3490()
{
    if ( unk_420 )
    {
        unk_420->VirtualSlot9();
    }
    unk_420 = 0;
}

// File offset 0x33a680, VA 0x10c3a680: a destructor: it installs the vtable at 0x110ef388, calls
// the method at 0x10cd7a30, destroys the array at 0x3fc (removing its 0xc-byte elements with the
// method at 0x10bf3270 and freeing its data through the allocator at 0x111c88a0) and ends in the
// base destructor at 0x10bee4f0. The class, method and member names are invented; the offsets and
// the bytes are the binary's.

class UnkType_10c3a680_Base
{
public:
    virtual ~UnkType_10c3a680_Base();

    unsigned char unk_4[0x3f8];
};

class UnkType_10bf3270
{
public:
    ~UnkType_10bf3270()
    {
        Unk_10bf3270(0, unk_4, 0xc);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10bf3270(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c3a680 : public UnkType_10c3a680_Base
{
public:
    virtual ~UnkType_10c3a680();
    void Unk_10cd7a30();

    UnkType_10bf3270 unk_3fc;
};

// UnkType_10c3a680::~UnkType_10c3a680
UnkType_10c3a680::~UnkType_10c3a680()
{
    Unk_10cd7a30();
}
