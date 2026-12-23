// class_object.cpp -- functions at file offsets 0x3e3e00 to 0x3e5c50.

#include "../core/allocator_global.h"

// File offset 0x3e3e00, VA 0x10ce3e00: it returns 1 unless one of the flag tests on the word at
// 0x38 holds: bit 0x400 alone, bit 0x800 with the word at 0x24 of Other set, or bit 0x200000 with
// the word at 0x1c of Other set. The class, method, structure and member names are invented; the
// offsets and the bytes are the binary's.

struct UnkType_10ce3e00_Other
{
    unsigned char unk_0[0x1c];
    int unk_1c;
    unsigned char unk_20[0x4];
    int unk_24;
};

class UnkType_10ce3e00
{
public:
    int UnkTest(const UnkType_10ce3e00_Other& Other) const
    {
        return ( unk_38 & 0x400 ) != 0 || ( ( unk_38 & 0x800 ) && Other.unk_24 != 0 )
            || ( ( unk_38 & 0x200000 ) && Other.unk_1c != 0 );
    }

    int Unk_10ce3e00(const UnkType_10ce3e00_Other& Other) const;

    unsigned char unk_0[0x38];
    unsigned int unk_38;
};

// UnkType_10ce3e00::Unk_10ce3e00
int UnkType_10ce3e00::Unk_10ce3e00(const UnkType_10ce3e00_Other& Other) const
{
    return !UnkTest(Other);
}

// A member function at VA 0x10ce4490 that calls the member at VA 0x10cd79f0, its own virtual slot
// 26 and, when the pointer at 0x28 is not null, the member at VA 0x10cd7aa0 of its object. The
// class, method and member names are invented; the offsets, addresses and slot are the binary's.

class UnkType_10cd7aa0
{
public:
    void Unk_10cd7aa0();
};

class UnkType_10ce4490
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
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();

    void Unk_10cd79f0();
    void Unk_10ce4490();

private:
    unsigned char unk_04[0x28 - 4];
    UnkType_10cd7aa0* unk_28;
};

// UnkType_10ce4490::Unk_10ce4490
void UnkType_10ce4490::Unk_10ce4490()
{
    Unk_10cd79f0();
    VirtualSlot26();
    if ( unk_28 )
    {
        unk_28->Unk_10cd7aa0();
    }
}

// File offset 0x3e5ba0, VA 0x10ce5ba0: a destructor: it installs the vtable at 0x11133240, calls
// the method at 0x10cd7a30, destroys the array at 0x50 (removing its 1-byte elements with the
// method at 0x10966210 and freeing its data through the allocator at 0x111c88a0), then runs the
// intermediate base destructor inline (vtable at 0x110cddd8, the method at 0x10cd7a30 again) and
// ends in the base destructor at 0x10cdc460. The class, method and member names are invented; the
// offsets and the bytes are the binary's.

class UnkType_10ce5ba0_Base
{
public:
    virtual ~UnkType_10ce5ba0_Base();
    void Unk_10cd7a30();

    unsigned char unk_4[0x28];
};

class UnkType_10ce5ba0_Middle : public UnkType_10ce5ba0_Base
{
public:
    virtual ~UnkType_10ce5ba0_Middle()
    {
        Unk_10cd7a30();
    }

    unsigned char unk_2c[0x24];
};

class UnkType_10966210
{
public:
    ~UnkType_10966210()
    {
        Unk_10966210(0, unk_4, 1);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10966210(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10ce5ba0 : public UnkType_10ce5ba0_Middle
{
public:
    virtual ~UnkType_10ce5ba0();

    UnkType_10966210 unk_50;
};

// UnkType_10ce5ba0::~UnkType_10ce5ba0
UnkType_10ce5ba0::~UnkType_10ce5ba0()
{
    Unk_10cd7a30();
}

// Constructor of the class at VA 0x10ce5c50: after the base constructor at VA 0x10cd7930 it clears
// the three ints at 0x50. The class names are invented; the offsets and addresses are the binary's.

class UnkType_10cd7930
{
public:
    UnkType_10cd7930();
    virtual ~UnkType_10cd7930();

private:
    unsigned char unk_04[0x50 - 4];
};

class UnkType_10ce5c50 : public UnkType_10cd7930
{
public:
    UnkType_10ce5c50();
    virtual ~UnkType_10ce5c50();

private:
    int unk_50;
    int unk_54;
    int unk_58;
};

// UnkType_10ce5c50::UnkType_10ce5c50
UnkType_10ce5c50::UnkType_10ce5c50()
{
    unk_50 = 0;
    unk_54 = 0;
    unk_58 = 0;
}
