// source_reader.cpp -- functions at file offsets 0x76e050 to 0x76e490.

// File offset 0x76e050, VA 0x1106e050: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_1106e050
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
    virtual ~UnkType_1106e050();
};

// Unk_1106e050
void Unk_1106e050(UnkType_1106e050** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x76e210, VA 0x1106e210: it fills the first 0xdc bytes of the record with zero
// through the stdcall function at VA 0x1103c650, stores its second argument at 0x4 and its third at
// 0x0, the byte 0x40 at 0x8 and 1 at 0x24. The type and function names are invented; the offsets
// and the callee's address are the binary's.

struct UnkType_1106e210
{
    int unk_0;
    int unk_4;
    unsigned char unk_8;
    unsigned char unk_9[0x24 - 0x9];
    int unk_24;
};

void __stdcall Unk_1103c650(void* Block, int Value, int Size);

// Unk_1106e210
void __stdcall Unk_1106e210(UnkType_1106e210* Record, int Second, int Third)
{
    Unk_1103c650(Record, 0, 0xdc);
    Record->unk_4 = Second;
    Record->unk_0 = Third;
    Record->unk_8 = 0x40;
    Record->unk_24 = 1;
}

// File offset 0x76e490, VA 0x1106e490: a destructor: it installs the vtable at VA 0x11176c38,
// passes the address of the pointer at 0x2c to the function at VA 0x110634d0 when that pointer is
// set, and runs the base destructor at VA 0x1105eee0. The class names are invented; the offsets and
// the addresses are the binary's.

void Unk_110634d0(void** Object);

class UnkType_1106e490_Base
{
public:
    virtual ~UnkType_1106e490_Base();

    unsigned char unk_4[0x2c - 0x4];
};

class UnkType_1106e490 : public UnkType_1106e490_Base
{
public:
    virtual ~UnkType_1106e490();

    void* unk_2c;
};

// UnkType_1106e490::~UnkType_1106e490
UnkType_1106e490::~UnkType_1106e490()
{
    if ( unk_2c != 0 )
    {
        Unk_110634d0(&unk_2c);
    }
}
