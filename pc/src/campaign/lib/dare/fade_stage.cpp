// fade_stage.cpp -- functions at file offsets 0x76e6d0 to 0x76e970.

// File offset 0x76e6d0, VA 0x1106e6d0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_1106e6d0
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
    virtual ~UnkType_1106e6d0();
};

// Unk_1106e6d0
void Unk_1106e6d0(UnkType_1106e6d0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x76e6f0, VA 0x1106e6f0: a constructor: it runs the base constructor at VA
// 0x1105ee30, zeroes six words between 0x24 and 0x44 and installs the vtable at VA 0x11176c90. The
// class names are invented; the offsets and the addresses are the binary's.

class UnkType_1106e6f0_Base
{
public:
    UnkType_1106e6f0_Base();
    virtual ~UnkType_1106e6f0_Base();

    unsigned char unk_4[0x24 - 0x4];
};

class UnkType_1106e6f0 : public UnkType_1106e6f0_Base
{
public:
    UnkType_1106e6f0();
    virtual ~UnkType_1106e6f0();

    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    unsigned char unk_38[0x44 - 0x38];
    int unk_44;
};

// UnkType_1106e6f0::UnkType_1106e6f0
UnkType_1106e6f0::UnkType_1106e6f0()
{
    unk_24 = 0;
    unk_34 = 0;
    unk_2c = 0;
    unk_44 = 0;
    unk_30 = 0;
    unk_28 = 0;
}

// File offset 0x76e730, VA 0x1106e730: it returns -1 when the count at 0xc is set; otherwise it has
// the source object's method at VA 0x1105ef80 copy four words into a local and passes the local to
// the fourth virtual method, returning -1 when that fails and otherwise storing the source at 0x24
// and incrementing the count (returning 0). The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

struct UnkType_1106e730_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_1106e730_Source
{
public:
    void Unk_1105ef80(UnkType_1106e730_Block* Block);
};

class UnkType_1106e730
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_1106e730_Block* Block);

    int Unk_1106e730(UnkType_1106e730_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x24 - 0x10];
    UnkType_1106e730_Source* unk_24;
};

// UnkType_1106e730::Unk_1106e730
int UnkType_1106e730::Unk_1106e730(UnkType_1106e730_Source* Source)
{
    UnkType_1106e730_Block Block;

    if ( unk_c != 0 )
    {
        return -1;
    }
    Source->Unk_1105ef80(&Block);
    if ( VirtualSlot3(&Block) == 0 )
    {
        return -1;
    }
    unk_24 = Source;
    unk_c++;
    return 0;
}

// File offset 0x76e970, VA 0x1106e970: With a nonzero first argument it stores the second at 0x3c
// and the first at 0x38, copies the word at 0x30 to 0x44 unless the flag at 0x34 is set, copies
// 0x44 to 0x40, stores the result of the stdcall function at VA 0x1104b270 on the first argument
// and the word at 0x1c at 0x2c, the third argument at 0x30 and sets the flag; with a zero first
// argument it clears the flag and stores the third argument at 0x30. The class, method and member
// names are invented; the offsets and the callee's address are the binary's.

int __stdcall Unk_1104b270(int Value, int Scale);

class UnkType_1106e970
{
public:
    void Unk_1106e970(int First, int Second, int Third);

    unsigned char unk_0[0x1c];
    int unk_1c;
    unsigned char unk_20[0x2c - 0x20];
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
};

// UnkType_1106e970::Unk_1106e970
void UnkType_1106e970::Unk_1106e970(int First, int Second, int Third)
{
    if ( First != 0 )
    {
        unk_3c = Second;
        unk_38 = First;
        if ( unk_34 == 0 )
        {
            unk_44 = unk_30;
        }
        unk_40 = unk_44;
        unk_2c = Unk_1104b270(First, unk_1c);
        unk_30 = Third;
        unk_34 = 1;
    }
    else
    {
        unk_34 = 0;
        unk_30 = Third;
    }
}
