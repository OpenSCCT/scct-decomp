// volume_stage.cpp -- functions at file offsets 0x76dab0 to 0x76dec0.

// File offset 0x76dab0, VA 0x1106dab0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_1106dab0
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
    virtual ~UnkType_1106dab0();
};

// Unk_1106dab0
void Unk_1106dab0(UnkType_1106dab0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x76db20, VA 0x1106db20: it returns -1 when the count at 0xc is set; otherwise it
// fills a 0x10-byte block through the source's method at VA 0x1105ef80 and returns -1 when the
// fourth virtual method rejects the block. It then stores the source at 0x20, increments the count,
// stores the block's word at 0x8, doubled, at 0x58 and returns 0. The class, method and member
// names are invented; the offsets and the addresses are the binary's.

struct UnkType_1106db20_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_1106db20_Source
{
public:
    void Unk_1105ef80(UnkType_1106db20_Block* Block);
};

class UnkType_1106db20
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_1106db20_Block* Block);

    int Unk_1106db20(UnkType_1106db20_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x20 - 0x10];
    UnkType_1106db20_Source* unk_20;
    unsigned char unk_24[0x58 - 0x24];
    int unk_58;
};

// UnkType_1106db20::Unk_1106db20
int UnkType_1106db20::Unk_1106db20(UnkType_1106db20_Source* Source)
{
    UnkType_1106db20_Block Block;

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
    unk_58 = Block.unk_8 * 2;
    return 0;
}

// File offset 0x76dd00, VA 0x1106dd00: when its argument differs from the float at 0x2c it stores
// it there and calls the method at VA 0x1106dc80. The class, method and member names are invented;
// the offsets and the callee's address are the binary's.

class UnkType_1106dd00
{
public:
    void Unk_1106dc80();
    void Unk_1106dd00(float Value);

    unsigned char unk_0[0x2c];
    float unk_2c;
};

// UnkType_1106dd00::Unk_1106dd00
void UnkType_1106dd00::Unk_1106dd00(float Value)
{
    if ( unk_2c != Value )
    {
        unk_2c = Value;
        Unk_1106dc80();
    }
}

// File offset 0x76dd70, VA 0x1106dd70: when the pointer at 0x28 is set it passes it to the stdcall
// function at VA 0x1103c870 (which forwards it to slot 2 of the object at VA 0x111c88a0) and clears
// it. The class, method and member names are invented; the offset and the callee's address are the
// binary's.

void __stdcall Unk_1103c870(void* Pointer);

class UnkType_1106dd70
{
public:
    void Unk_1106dd70();

    unsigned char unk_0[0x28];
    void* unk_28;
};

// UnkType_1106dd70::Unk_1106dd70
void UnkType_1106dd70::Unk_1106dd70()
{
    if ( unk_28 != 0 )
    {
        Unk_1103c870(unk_28);
        unk_28 = 0;
    }
}

// File offset 0x76dec0, VA 0x1106dec0: a destructor: it installs the vtable at VA 0x11176be0,
// releases the pointer at 0x28 through the stdcall function at VA 0x1103c870 (which forwards it to
// slot 2 of the object at VA 0x111c88a0) when it is set, clearing it, and runs the base destructor
// at VA 0x1105eee0. The class names are invented; the offsets and the addresses are the binary's.

class UnkType_1106dec0_Base
{
public:
    virtual ~UnkType_1106dec0_Base();

    unsigned char unk_4[0x28 - 0x4];
};

class UnkType_1106dec0 : public UnkType_1106dec0_Base
{
public:
    virtual ~UnkType_1106dec0();

    void* unk_28;
};

// UnkType_1106dec0::~UnkType_1106dec0
UnkType_1106dec0::~UnkType_1106dec0()
{
    if ( unk_28 != 0 )
    {
        Unk_1103c870(unk_28);
        unk_28 = 0;
    }
}
