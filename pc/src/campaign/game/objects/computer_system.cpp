// computer_system.cpp -- functions at file offsets 0x33f1b0 to 0x3416e0.

#include "../../core/allocator_global.h"

// File offset 0x33f1b0, VA 0x10c3f1b0: it passes (First, Second) to the method at 0x10beaf70; when
// First is 0 it passes a function-local static name, built once from the retail string "s_Off" and
// 2 (constructor at 0x10cd4790), and 0 to virtual slot 12. The class, method, local and parameter
// names are invented; the slot, the string and the bytes are the binary's.

class UnkType_10c3f1b0_Name
{
public:
    UnkType_10c3f1b0_Name(const unsigned short* Text, int Flags);

    int unk_0;
};

class UnkType_10c3f1b0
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
    virtual void VirtualSlot12(UnkType_10c3f1b0_Name Name, int Value);
    void Unk_10beaf70(int First, int Second);
    void Unk_10c3f1b0(int First, int Second);
};

// UnkType_10c3f1b0::Unk_10c3f1b0
void UnkType_10c3f1b0::Unk_10c3f1b0(int First, int Second)
{
    Unk_10beaf70(First, Second);
    static UnkType_10c3f1b0_Name OffName(L"s_Off", 2);
    if ( First == 0 )
    {
        VirtualSlot12(OffName, 0);
    }
}

// File offset 0x33f230, VA 0x10c3f230: it returns 0 when the method at 0x10bea5e0 fails for (First,
// Second); otherwise it passes First to virtual slot 28 of each of the objects at 0x40c, 0x424 and
// 0x428 that is set and returns 1. The class, method, member and parameter names are invented; the
// offsets, the slot and the bytes are the binary's.

class UnkType_10c3f230_Item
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
    virtual void VirtualSlot27();
    virtual void VirtualSlot28(int First);
};

class UnkType_10c3f230
{
public:
    int Unk_10bea5e0(int First, int Second);
    int Unk_10c3f230(int First, int Second);

    unsigned char unk_0[0x40c];
    UnkType_10c3f230_Item* unk_40c;
    unsigned char unk_410[0x14];
    UnkType_10c3f230_Item* unk_424;
    UnkType_10c3f230_Item* unk_428;
};

// UnkType_10c3f230::Unk_10c3f230
int UnkType_10c3f230::Unk_10c3f230(int First, int Second)
{
    if ( Unk_10bea5e0(First, Second) )
    {
        if ( unk_40c != 0 )
        {
            unk_40c->VirtualSlot28(First);
        }
        if ( unk_424 != 0 )
        {
            unk_424->VirtualSlot28(First);
        }
        if ( unk_428 != 0 )
        {
            unk_428->VirtualSlot28(First);
        }
        return 1;
    }
    return 0;
}

// A member function at VA 0x10c41630: when the pointer at 0x454 is not null it calls virtual slot 9
// of its object; it then clears the pointer. The class, method and member names are invented; the
// offsets and the slot are the binary's.

class UnkType_10c41630_Item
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

class UnkType_10c41630
{
public:
    void Unk_10c41630();

private:
    unsigned char unk_000[0x454];
    UnkType_10c41630_Item* unk_454;
};

// UnkType_10c41630::Unk_10c41630
void UnkType_10c41630::Unk_10c41630()
{
    if ( unk_454 )
    {
        unk_454->VirtualSlot9();
    }
    unk_454 = 0;
}

// File offset 0x3416e0, VA 0x10c416e0: a destructor: it installs the vtable at 0x110ff158, calls
// the method at 0x10cd7a30, destroys the arrays at 0x448 (removing its 4-byte elements with the
// method at 0x10c3fea0) and 0x43c (removing its 4-byte elements with the method at 0x10c3fea0) and
// 0x430 (removing its 4-byte elements with the method at 0x10929a90) and 0x410 (removing its
// 0xc-byte elements with the method at 0x10c3fe10), freeing their data through the allocator at
// 0x111c88a0, and ends in the base destructor at 0x10bee4f0. The class, method and member names are
// invented; the offsets and the bytes are the binary's.

class UnkType_10c416e0_Base
{
public:
    virtual ~UnkType_10c416e0_Base();

    unsigned char unk_4[0x40c];
};

class UnkType_10c3fe10
{
public:
    ~UnkType_10c3fe10()
    {
        Unk_10c3fe10(0, unk_4, 0xc);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c3fe10(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10929a90
{
public:
    ~UnkType_10929a90()
    {
        Unk_10929a90(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10929a90(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c3fea0
{
public:
    ~UnkType_10c3fea0()
    {
        Unk_10c3fea0(0, unk_4, 4);
        if ( unk_0 != 0 )
        {
            GUnk_111c88a0->Free(unk_0);
        }
        unk_0 = 0;
        unk_8 = 0;
        unk_4 = 0;
    }

    void Unk_10c3fea0(int Index, int Count, int Size);

    void* unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_10c416e0 : public UnkType_10c416e0_Base
{
public:
    virtual ~UnkType_10c416e0();
    void Unk_10cd7a30();

    UnkType_10c3fe10 unk_410;
    unsigned char unk_41c[0x14];
    UnkType_10929a90 unk_430;
    UnkType_10c3fea0 unk_43c;
    UnkType_10c3fea0 unk_448;
};

// UnkType_10c416e0::~UnkType_10c416e0
UnkType_10c416e0::~UnkType_10c416e0()
{
    Unk_10cd7a30();
}
