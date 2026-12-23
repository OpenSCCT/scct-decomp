// track_buffers.cpp -- functions at file offsets 0x771590 to 0x772130.

// File offset 0x771590, VA 0x11071590: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11071590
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
    virtual ~UnkType_11071590();
};

// Unk_11071590
void Unk_11071590(UnkType_11071590** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x771710, VA 0x11071710: a constructor: it runs the base constructor at VA
// 0x1105ee30, zeroes the words at 0x20 to 0x38 and installs the vtable at VA 0x11177180. The class
// names are invented; the offsets and the addresses are the binary's.

class UnkType_11071710_Base
{
public:
    UnkType_11071710_Base();
    virtual ~UnkType_11071710_Base();

    unsigned char unk_4[0x20 - 0x4];
};

class UnkType_11071710 : public UnkType_11071710_Base
{
public:
    UnkType_11071710();
    virtual ~UnkType_11071710();

    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
};

// UnkType_11071710::UnkType_11071710
UnkType_11071710::UnkType_11071710()
{
    unk_20 = 0;
    unk_2c = 0;
    unk_30 = 0;
    unk_34 = 0;
    unk_38 = 0;
    unk_24 = 0;
    unk_28 = 0;
}

// File offset 0x771790, VA 0x11071790: it returns -1 when the count at 0xc is set; otherwise it
// fills a 0x10-byte block through the source's method at VA 0x1105ef80 and returns -1 when the
// fourth virtual method rejects the block. It then stores the source at 0x20, increments the count,
// stores the block's word at 0x8, doubled, at 0x34 and returns 0. The class, method and member
// names are invented; the offsets and the addresses are the binary's.

struct UnkType_11071790_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_11071790_Source
{
public:
    void Unk_1105ef80(UnkType_11071790_Block* Block);
};

class UnkType_11071790
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_11071790_Block* Block);

    int Unk_11071790(UnkType_11071790_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x20 - 0x10];
    UnkType_11071790_Source* unk_20;
    unsigned char unk_24[0x34 - 0x24];
    int unk_34;
};

// UnkType_11071790::Unk_11071790
int UnkType_11071790::Unk_11071790(UnkType_11071790_Source* Source)
{
    UnkType_11071790_Block Block;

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
    unk_34 = Block.unk_8 * 2;
    return 0;
}

// File offset 0x7719e0, VA 0x110719e0: it grows its buffers for a count: when the capacity at 0x30
// is below the count times the stride at 0x34 it stores that size there and reallocates the buffer
// at 0x28 to it, and reallocates the buffer at 0x2c to the count's words (through the stdcall
// functions at VA 0x1103c850, or VA 0x1103c830 for a buffer not yet allocated). It then stores the
// count at 0x24. The class, method and member names are invented; the offsets and the addresses are
// the binary's.

void* __stdcall Unk_1103c830(unsigned int Size);

void* __stdcall Unk_1103c850(void* Pointer, unsigned int Size);

class UnkType_110719e0
{
public:
    void Unk_110719e0(unsigned int* Count);

    unsigned char unk_0[0x24];
    unsigned int unk_24;
    void* unk_28;
    int* unk_2c;
    unsigned int unk_30;
    unsigned int unk_34;
};

// UnkType_110719e0::Unk_110719e0
void UnkType_110719e0::Unk_110719e0(unsigned int* Count)
{
    unsigned int Size;

    Size = unk_34 * *Count;
    if ( unk_30 < Size )
    {
        unk_30 = Size;
        if ( unk_28 != 0 )
        {
            unk_28 = Unk_1103c850(unk_28, Size);
        }
        else
        {
            unk_28 = Unk_1103c830(Size);
        }
        if ( unk_2c != 0 )
        {
            unk_2c = (int*)Unk_1103c850(unk_2c, *Count * sizeof(int));
        }
        else
        {
            unk_2c = (int*)Unk_1103c830(*Count * sizeof(int));
        }
    }
    unk_24 = *Count;
}

// File offset 0x772130, VA 0x11072130: it allocates a 0x3c-byte object through the allocator at VA
// 0x1105ee10 and constructs it (the base constructor at VA 0x1105ee30, the vtable at VA 0x11177180,
// the words from 0x20 to 0x38 cleared); it returns -1 when that fails or when the object's sixth
// virtual method rejects the second argument (deleting the object through its virtual destructor),
// and otherwise stores the object through the first argument and returns 0. The class and function
// names are invented; the offsets and the addresses are the binary's.

class UnkType_11072130_Base
{
public:
    static void* operator new(unsigned int Size);

    UnkType_11072130_Base();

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
    virtual ~UnkType_11072130_Base();

    unsigned char unk_4[0x20 - 0x4];
};

class UnkType_11072130 : public UnkType_11072130_Base
{
public:
    UnkType_11072130()
    {
        unk_20 = 0;
        unk_2c = 0;
        unk_30 = 0;
        unk_34 = 0;
        unk_38 = 0;
        unk_24 = 0;
        unk_28 = 0;
    }

    virtual int VirtualSlot5(int Value);
    virtual ~UnkType_11072130();

    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
};

// Unk_11072130
int Unk_11072130(UnkType_11072130** Object, int Value)
{
    UnkType_11072130* Created;

    Created = new UnkType_11072130;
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
