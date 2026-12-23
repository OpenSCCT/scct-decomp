// track_splitter.cpp -- functions at file offsets 0x7710f0 to 0x7714e0.

// File offset 0x7710f0, VA 0x110710f0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_110710f0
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
    virtual ~UnkType_110710f0();
};

// Unk_110710f0
void Unk_110710f0(UnkType_110710f0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x771110, VA 0x11071110: a constructor: it runs the base constructor at VA
// 0x1105ee30, zeroes the words at 0x20 to 0x2c and installs the vtable at VA 0x11177138. The class
// names are invented; the offsets and the addresses are the binary's.

class UnkType_11071110_Base
{
public:
    UnkType_11071110_Base();
    virtual ~UnkType_11071110_Base();

    unsigned char unk_4[0x20 - 0x4];
};

class UnkType_11071110 : public UnkType_11071110_Base
{
public:
    UnkType_11071110();
    virtual ~UnkType_11071110();

    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
};

// UnkType_11071110::UnkType_11071110
UnkType_11071110::UnkType_11071110()
{
    unk_20 = 0;
    unk_24 = 0;
    unk_28 = 0;
    unk_2c = 0;
}

// File offset 0x7714e0, VA 0x110714e0: it allocates a 0x30-byte object through the allocator at VA
// 0x1105ee10 and constructs it in line (base constructor at VA 0x1105ee30, vtable at VA 0x11177138,
// words 0x20 to 0x2c zeroed); it returns -1 when that fails or when the object's sixth virtual
// method rejects the second argument (deleting the object through its virtual destructor), and
// otherwise stores the object through the first argument and returns 0. The class and function
// names are invented; the offsets and the addresses are the binary's.

class UnkType_110714e0_Base
{
public:
    UnkType_110714e0_Base();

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
    virtual ~UnkType_110714e0_Base();

    unsigned char unk_4[0x20 - 0x4];
};

class UnkType_110714e0 : public UnkType_110714e0_Base
{
public:
    static void* operator new(unsigned int Size);

    UnkType_110714e0()
    {
        unk_20 = 0;
        unk_24 = 0;
        unk_28 = 0;
        unk_2c = 0;
    }

    virtual ~UnkType_110714e0();

    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
};

// Unk_110714e0
int Unk_110714e0(UnkType_110714e0** Object, int Value)
{
    UnkType_110714e0* Created;

    Created = new UnkType_110714e0;
    if ( Created == 0 )
    {
        return -1;
    }
    if ( Created->VirtualSlot5(Value) == 0 )
    {
        delete Created;
        return -1;
    }
    *Object = Created;
    return 0;
}
