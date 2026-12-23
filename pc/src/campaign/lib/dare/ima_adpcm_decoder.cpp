// ima_adpcm_decoder.cpp -- functions at file offsets 0x774810 to 0x774f00.

// File offset 0x774810, VA 0x11074810: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11074810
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
    virtual ~UnkType_11074810();
};

// Unk_11074810
void Unk_11074810(UnkType_11074810** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x774950, VA 0x11074950: it returns -1 when the count at 0xc is set; otherwise it has
// the source object's method at VA 0x1105ef80 copy four words into a local and passes the local to
// the fourth virtual method, returning -1 when that fails and otherwise storing the source at 0x24
// and incrementing the count (returning 0). The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

struct UnkType_11074950_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_11074950_Source
{
public:
    void Unk_1105ef80(UnkType_11074950_Block* Block);
};

class UnkType_11074950
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_11074950_Block* Block);

    int Unk_11074950(UnkType_11074950_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x24 - 0x10];
    UnkType_11074950_Source* unk_24;
};

// UnkType_11074950::Unk_11074950
int UnkType_11074950::Unk_11074950(UnkType_11074950_Source* Source)
{
    UnkType_11074950_Block Block;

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

// File offset 0x774f00, VA 0x11074f00: it allocates a 0x74-byte object through the allocator at VA
// 0x1105ee10 and constructs it with the constructor at VA 0x11074830, and stores the third argument
// at 0x4. It returns -1 when that fails, or when the object's sixth virtual method rejects the
// second argument or its method at VA 0x11074890 fails (deleting the object through its virtual
// destructor); otherwise it stores the object through the first argument and returns 0. The class
// and function names are invented; the offsets and the addresses are the binary's.

class UnkType_11074f00
{
public:
    static void* operator new(unsigned int Size);

    UnkType_11074f00();

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int Value);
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
    virtual ~UnkType_11074f00();

    int Unk_11074890();

    int unk_4;
    unsigned char unk_8[0x74 - 0x8];
};

// Unk_11074f00
int Unk_11074f00(UnkType_11074f00** Object, int Value, int Extra)
{
    UnkType_11074f00* Created;

    Created = new UnkType_11074f00;
    if ( Created == 0 )
    {
        return -1;
    }
    Created->unk_4 = Extra;
    if ( Created->VirtualSlot5(Value) == 0 )
    {
        delete Created;
        return -1;
    }
    if ( Created->Unk_11074890() == 0 )
    {
        delete Created;
        return -1;
    }
    *Object = Created;
    return 0;
}
