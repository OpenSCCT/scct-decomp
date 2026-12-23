// mix_input.cpp -- functions at file offsets 0x772380 to 0x772b90.

// File offset 0x772380, VA 0x11072380: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11072380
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
    virtual ~UnkType_11072380();
};

// Unk_11072380
void Unk_11072380(UnkType_11072380** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x7723f0, VA 0x110723f0: it returns -1 when the count at 0xc is set; otherwise it
// fills a 0x10-byte block through the source's method at VA 0x1105ef80 and returns -1 when the
// fourth virtual method rejects the block. It then stores the source at 0x20, increments the count,
// stores the block's word at 0x8, doubled, at 0x44 and returns 0. The class, method and member
// names are invented; the offsets and the addresses are the binary's.

struct UnkType_110723f0_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_110723f0_Source
{
public:
    void Unk_1105ef80(UnkType_110723f0_Block* Block);
};

class UnkType_110723f0
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_110723f0_Block* Block);

    int Unk_110723f0(UnkType_110723f0_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x20 - 0x10];
    UnkType_110723f0_Source* unk_20;
    unsigned char unk_24[0x44 - 0x24];
    int unk_44;
};

// UnkType_110723f0::Unk_110723f0
int UnkType_110723f0::Unk_110723f0(UnkType_110723f0_Source* Source)
{
    UnkType_110723f0_Block Block;

    if ( unk_c != 0 )
    {
        return -1;
    }
    Source->Unk_1105ef80(&Block);
    if ( VirtualSlot3(&Block) == 0 )
    {
        return -1;
    }
    unk_20 = Source;
    unk_c++;
    unk_44 = Block.unk_8 * 2;
    return 0;
}

// File offset 0x7728f0, VA 0x110728f0: it calls the method at VA 0x110728a0 when the word its third
// argument points to is set, or when the method at VA 0x110727a0 returns zero for the first two
// arguments. The class, method and parameter names are invented; the offset and the addresses are
// the binary's.

class UnkType_110728f0
{
public:
    int Unk_110727a0(int First, int Second);
    void Unk_110728a0();
    void Unk_110728f0(int First, int Second, int* Third);
};

// UnkType_110728f0::Unk_110728f0
void UnkType_110728f0::Unk_110728f0(int First, int Second, int* Third)
{
    if ( *Third != 0 || Unk_110727a0(First, Second) == 0 )
    {
        Unk_110728a0();
    }
}

// File offset 0x772b90, VA 0x11072b90: it stores its first argument at 0x50 and, when its second
// differs from the word at 0x28, stores that at 0x28 and calls the method at VA 0x11072550. The
// class, method and member names are invented; the offsets and the callee's address are the
// binary's.

class UnkType_11072b90
{
public:
    void Unk_11072550();
    void Unk_11072b90(int First, int Second);

    unsigned char unk_0[0x28];
    int unk_28;
    unsigned char unk_2c[0x50 - 0x2c];
    int unk_50;
};

// UnkType_11072b90::Unk_11072b90
void UnkType_11072b90::Unk_11072b90(int First, int Second)
{
    unk_50 = First;
    if ( unk_28 != Second )
    {
        unk_28 = Second;
        Unk_11072550();
    }
}
