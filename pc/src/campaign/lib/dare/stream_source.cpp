// stream_source.cpp -- functions at file offsets 0x76f4e0 to 0x76f700.

// The function at file offset 0x76f4e0 (VA 0x1106f4e0) returns 1. The matched caller at 0x11064f90
// calls it directly and tests its integer result. The symbol name below follows that caller's
// inferred binding; the original name is not recovered.

int Unk_1106f4e0(void)
{
    return 1;
}

// File offset 0x76f500, VA 0x1106f500: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_1106f500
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
    virtual ~UnkType_1106f500();
};

// Unk_1106f500
void Unk_1106f500(UnkType_1106f500** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x76f520, VA 0x1106f520: a constructor: it runs the base constructor at VA
// 0x11064ff0, zeroes the words at 0x24 and 0x40, installs the vtable at VA 0x11176e40 and stores
// the address of the function at VA 0x1106f500 at 0x20. The class names are invented; the offsets
// and the addresses are the binary's.

void Unk_1106f500(void* Object);

class UnkType_1106f520_Base
{
public:
    UnkType_1106f520_Base();
    virtual ~UnkType_1106f520_Base();

    unsigned char unk_4[0x20 - 0x4];
    void (*unk_20)(void* Object);
};

class UnkType_1106f520 : public UnkType_1106f520_Base
{
public:
    UnkType_1106f520();
    virtual ~UnkType_1106f520();

    int unk_24;
    unsigned char unk_28[0x40 - 0x28];
    int unk_40;
};

// UnkType_1106f520::UnkType_1106f520
UnkType_1106f520::UnkType_1106f520()
{
    unk_24 = 0;
    unk_40 = 0;
    unk_20 = Unk_1106f500;
}

// File offset 0x76f570, VA 0x1106f570: it calls its own sixteenth virtual method, copies the
// 0x18-byte block of its first argument to 0x28, sets the word at 0x10 to 2, clears the words at
// 0x24 and 0x40, stores at 0x44 the result of the stdcall function at VA 0x1104b270 on 0x8000 and
// the block's word at 0xc, and returns 1. The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

int __stdcall Unk_1104b270(int Value, int Scale);

struct UnkType_1106f570_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
};

class UnkType_1106f570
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

    int Unk_1106f570(UnkType_1106f570_Block* Block, int Unused);

    unsigned char unk_4[0x10 - 0x4];
    int unk_10;
    unsigned char unk_14[0x24 - 0x14];
    int unk_24;
    UnkType_1106f570_Block unk_28;
    int unk_40;
    int unk_44;
};

// UnkType_1106f570::Unk_1106f570
int UnkType_1106f570::Unk_1106f570(UnkType_1106f570_Block* Block, int Unused)
{
    VirtualSlot15();
    unk_28 = *Block;
    unk_10 = 2;
    unk_24 = 0;
    unk_40 = 0;
    unk_44 = Unk_1104b270(0x8000, Block->unk_c);
    return 1;
}

// File offset 0x76f700, VA 0x1106f700: it allocates a 0x48-byte object through the allocator at VA
// 0x1105ee10 and constructs it (the base constructor at VA 0x11064ff0, the vtable at VA 0x11176e40,
// the words at 0x24 and 0x40 cleared and the function at VA 0x1106f500 stored at 0x20), and stores
// the third argument at 0x4. It returns -1 when that fails or when the object's nineteenth virtual
// method rejects the second and third arguments (deleting the object through its virtual
// destructor), and otherwise stores the object through the first argument and returns 0. The class
// and function names are invented; the offsets and the addresses are the binary's.

class UnkType_1106f700_Base
{
public:
    static void* operator new(unsigned int Size);

    UnkType_1106f700_Base();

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
    virtual ~UnkType_1106f700_Base();
    virtual void VirtualSlot17();
    virtual int VirtualSlot18(int Value, int Extra);

    int unk_4;
    unsigned char unk_8[0x20 - 0x8];
    void (*unk_20)(void* Object);
    int unk_24;
};

class UnkType_1106f700 : public UnkType_1106f700_Base
{
public:
    UnkType_1106f700()
    {
        unk_24 = 0;
        unk_20 = Unk_1106f500;
        unk_40 = 0;
    }

    virtual ~UnkType_1106f700();
    virtual int VirtualSlot18(int Value, int Extra);

    unsigned char unk_28[0x40 - 0x28];
    int unk_40;
    int unk_44;
};

// Unk_1106f700
int Unk_1106f700(UnkType_1106f700** Object, int Value, int Extra)
{
    UnkType_1106f700* Created;

    Created = new UnkType_1106f700;
    if ( Created == 0 )
    {
        return -1;
    }
    Created->unk_4 = Extra;
    if ( Created->VirtualSlot18(Value, Extra) == 0 )
    {
        delete Created;
        return -1;
    }
    *Object = Created;
    return 0;
}
