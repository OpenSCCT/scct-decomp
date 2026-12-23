// data_disk_decoder.cpp -- functions at file offsets 0x775770 to 0x7776f0.

// File offset 0x775770, VA 0x11075770: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11075770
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
    virtual ~UnkType_11075770();
};

// Unk_11075770
void Unk_11075770(UnkType_11075770** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x775850, VA 0x11075850: a destructor: it installs the vtable at VA 0x11177708,
// releases the buffers at 0x68, 0x70, 0x74, 0x7c, 0x88, 0x54 and 0x58 that are set through the
// stdcall function at VA 0x1103c870 and runs the base destructor at VA 0x1106f8d0. The class names
// are invented; the offsets and the addresses are the binary's.

void __stdcall Unk_1103c870(void* Pointer);

class UnkType_11075850_Base
{
public:
    virtual ~UnkType_11075850_Base();

    unsigned char unk_4[0x54 - 0x4];
};

class UnkType_11075850 : public UnkType_11075850_Base
{
public:
    virtual ~UnkType_11075850();

    void* unk_54;
    void* unk_58;
    unsigned char unk_5c[0x68 - 0x5c];
    void* unk_68;
    unsigned char unk_6c[0x70 - 0x6c];
    void* unk_70;
    void* unk_74;
    unsigned char unk_78[0x7c - 0x78];
    void* unk_7c;
    unsigned char unk_80[0x88 - 0x80];
    void* unk_88;
};

// UnkType_11075850::~UnkType_11075850
UnkType_11075850::~UnkType_11075850()
{
    if ( unk_68 != 0 )
    {
        Unk_1103c870(unk_68);
    }
    if ( unk_70 != 0 )
    {
        Unk_1103c870(unk_70);
    }
    if ( unk_74 != 0 )
    {
        Unk_1103c870(unk_74);
    }
    if ( unk_7c != 0 )
    {
        Unk_1103c870(unk_7c);
    }
    if ( unk_88 != 0 )
    {
        Unk_1103c870(unk_88);
    }
    if ( unk_54 != 0 )
    {
        Unk_1103c870(unk_54);
    }
    if ( unk_58 != 0 )
    {
        Unk_1103c870(unk_58);
    }
}

// File offset 0x775910, VA 0x11075910: it returns -1 when the count at 0xc is set; otherwise it has
// the source object's method at VA 0x1105ef80 copy four words into a local and passes the local to
// the fourth virtual method, returning -1 when that fails and otherwise storing the source at 0x5c
// and incrementing the count (returning 0). The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

struct UnkType_11075910_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_11075910_Source
{
public:
    void Unk_1105ef80(UnkType_11075910_Block* Block);
};

class UnkType_11075910
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_11075910_Block* Block);

    int Unk_11075910(UnkType_11075910_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x5c - 0x10];
    UnkType_11075910_Source* unk_5c;
};

// UnkType_11075910::Unk_11075910
int UnkType_11075910::Unk_11075910(UnkType_11075910_Source* Source)
{
    UnkType_11075910_Block Block;

    if ( unk_c != 0 )
    {
        return -1;
    }
    Source->Unk_1105ef80(&Block);
    if ( VirtualSlot3(&Block) == 0 )
    {
        return -1;
    }
    unk_5c = Source;
    unk_c++;
    return 0;
}

// File offset 0x775be0, VA 0x11075be0: it calls the eighth virtual method of the object at 0x5c
// with 0, sets the word at 0xd4 to 1, stores the result of the stdcall function at VA 0x1104b270 on
// its argument and the word at 0x1c at 0xd8 and 0xd0, and zeroes the words at 0x90, 0x6c and 0xdc.
// The class, method and member names are invented; the offsets and the callee's address are the
// binary's.

int __stdcall Unk_1104b270(int Value, int Scale);

class UnkType_11075be0_Object
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7(int Value);
};

class UnkType_11075be0
{
public:
    void Unk_11075be0(int Value);

    unsigned char unk_0[0x1c];
    int unk_1c;
    unsigned char unk_20[0x5c - 0x20];
    UnkType_11075be0_Object* unk_5c;
    unsigned char unk_60[0x6c - 0x60];
    int unk_6c;
    unsigned char unk_70[0x90 - 0x70];
    int unk_90;
    unsigned char unk_94[0xd0 - 0x94];
    int unk_d0;
    int unk_d4;
    int unk_d8;
    int unk_dc;
};

// UnkType_11075be0::Unk_11075be0
void UnkType_11075be0::Unk_11075be0(int Value)
{
    int Scaled;

    unk_5c->VirtualSlot7(0);
    unk_d4 = 1;
    Scaled = Unk_1104b270(Value, unk_1c);
    unk_d8 = Scaled;
    unk_90 = 0;
    unk_6c = 0;
    unk_d0 = Scaled;
    unk_dc = 0;
}

// File offset 0x7776f0, VA 0x110776f0: it allocates a 0xe0-byte object through the allocator at VA
// 0x1105ee10 and constructs it with the constructor at VA 0x11075790, stores the third argument at
// 0x4 and a 0x68-byte block from the stdcall function at VA 0x1103c830 at 0x88; it returns -1 when
// any of that fails or when the object's sixth virtual method rejects the second argument (deleting
// the object through its virtual destructor), and otherwise stores the object through the first
// argument and returns 0. The class and function names are invented; the offsets and the addresses
// are the binary's.

void* __stdcall Unk_1103c830(int Size);

class UnkType_110776f0
{
public:
    static void* operator new(unsigned int Size);

    UnkType_110776f0();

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
    virtual ~UnkType_110776f0();

    int unk_4;
    unsigned char unk_8[0x88 - 0x8];
    void* unk_88;
    unsigned char unk_8c[0xe0 - 0x8c];
};

// Unk_110776f0
int Unk_110776f0(UnkType_110776f0** Object, int Value, int Extra)
{
    UnkType_110776f0* Created;

    Created = new UnkType_110776f0;
    if ( Created == 0 )
    {
        return -1;
    }
    Created->unk_4 = Extra;
    Created->unk_88 = Unk_1103c830(0x68);
    if ( Created->unk_88 == 0 )
    {
        delete Created;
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
