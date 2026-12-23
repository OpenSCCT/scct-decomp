// theme_player.cpp -- functions at file offsets 0x7618d0 to 0x762490.

// File offset 0x7618d0, VA 0x110618d0: a constructor: after the base constructor at VA 0x110679f0
// it installs the vtable at VA 0x11176228, sets the words at 0x68 and 0x70 to 1 and 0x38 to
// 0x10000, clears the 0x58-byte block at 0x74 through the stdcall function at VA 0x1103c650, clears
// the words at 0x4, 0x30, 0x34, 0x44, 0x48, 0x4c, 0x58, 0x5c, 0x60, 0x6c and 0x78, and sets the
// word at 0x74 to 1. The class and function names are invented; the offsets and the addresses are
// the binary's.

void __stdcall Unk_1103c650(void* Block, int Value, unsigned int Size);

class UnkType_110618d0_Base
{
public:
    UnkType_110618d0_Base();

    virtual void VirtualSlot0();

    int unk_4;
    unsigned char unk_8[0x30 - 0x8];
};

class UnkType_110618d0 : public UnkType_110618d0_Base
{
public:
    UnkType_110618d0();

    virtual void VirtualSlot0();

    int unk_30;
    int unk_34;
    int unk_38;
    unsigned char unk_3c[0x44 - 0x3c];
    int unk_44;
    int unk_48;
    int unk_4c;
    unsigned char unk_50[0x58 - 0x50];
    int unk_58;
    int unk_5c;
    int unk_60;
    unsigned char unk_64[0x68 - 0x64];
    int unk_68;
    int unk_6c;
    int unk_70;
    int unk_74;
    int unk_78;
};

// UnkType_110618d0::UnkType_110618d0
UnkType_110618d0::UnkType_110618d0()
{
    unk_58 = 0;
    unk_5c = 0;
    unk_60 = 0;
    unk_68 = 1;
    unk_6c = 0;
    unk_70 = 1;
    Unk_1103c650(&unk_74, 0, 0x58);
    unk_78 = 0;
    unk_30 = 0;
    unk_34 = 0;
    unk_4c = 0;
    unk_44 = 0;
    unk_48 = 0;
    unk_4 = 0;
    unk_38 = 0x10000;
    unk_74 = 1;
}

// File offset 0x761a30, VA 0x11061a30: it calls the method at VA 0x1105eef0 on the object at 0x4c
// and the method at VA 0x11067db0 on the object at 0x44, then stores 1 in the word at 0x8 of the
// record at 0x48. The class, method and member names are invented; the offsets and the addresses
// are the binary's.

class UnkType_11061a30_First
{
public:
    void Unk_11067db0();
};

class UnkType_11061a30_Second
{
public:
    void Unk_1105eef0();
};

struct UnkType_11061a30_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_11061a30
{
public:
    void Unk_11061a30();

    unsigned char unk_0[0x44];
    UnkType_11061a30_First* unk_44;
    UnkType_11061a30_Record* unk_48;
    UnkType_11061a30_Second* unk_4c;
};

// UnkType_11061a30::Unk_11061a30
void UnkType_11061a30::Unk_11061a30()
{
    unk_4c->Unk_1105eef0();
    unk_44->Unk_11067db0();
    unk_48->unk_8 = 1;
}

// File offset 0x761a50, VA 0x11061a50: it clears the word at 0x8 of the record at 0x48, then calls
// the method at VA 0x11067df0 on the object at 0x44 and the method at VA 0x1105ef00 on the object
// at 0x4c. The class, method and member names are invented; the offsets and the addresses are the
// binary's.

class UnkType_11061a50_First
{
public:
    void Unk_11067df0();
};

class UnkType_11061a50_Second
{
public:
    void Unk_1105ef00();
};

struct UnkType_11061a50_Record
{
    int unk_0;
    int unk_4;
    int unk_8;
};

class UnkType_11061a50
{
public:
    void Unk_11061a50();

    unsigned char unk_0[0x44];
    UnkType_11061a50_First* unk_44;
    UnkType_11061a50_Record* unk_48;
    UnkType_11061a50_Second* unk_4c;
};

// UnkType_11061a50::Unk_11061a50
void UnkType_11061a50::Unk_11061a50()
{
    unk_48->unk_8 = 0;
    unk_44->Unk_11067df0();
    unk_4c->Unk_1105ef00();
}

// File offset 0x761eb0, VA 0x11061eb0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11061eb0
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
    virtual ~UnkType_11061eb0();
};

// Unk_11061eb0
void Unk_11061eb0(UnkType_11061eb0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x762450, VA 0x11062450: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11062450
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
    virtual ~UnkType_11062450();
};

// Unk_11062450
void Unk_11062450(UnkType_11062450** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x762490, VA 0x11062490: for each of the blocks at 0x3c and 0x44 that is set it
// passes the block and 8 to the stdcall function at VA 0x1103c4d0, clears the block pointer and the
// word at 0x48 or 0x4c. The class, method and member names are invented; the offsets and the
// callee's address are the binary's.

void __stdcall Unk_1103c4d0(void* Block, int Alignment);

class UnkType_11062490
{
public:
    void Unk_11062490();

    unsigned char unk_0[0x3c];
    void* unk_3c;
    int unk_40;
    void* unk_44;
    int unk_48;
    int unk_4c;
};

// UnkType_11062490::Unk_11062490
void UnkType_11062490::Unk_11062490()
{
    if ( unk_3c != 0 )
    {
        Unk_1103c4d0(unk_3c, 8);
        unk_3c = 0;
        unk_48 = 0;
    }
    if ( unk_44 != 0 )
    {
        Unk_1103c4d0(unk_44, 8);
        unk_44 = 0;
        unk_4c = 0;
    }
}
