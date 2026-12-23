// pcm_decoder.cpp -- functions at file offsets 0x774fb0 to 0x775210.

// File offset 0x774fb0, VA 0x11074fb0: Given a pointer to an object pointer, it deletes the object
// through its virtual destructor (vtable slot 16, called with the deleting flag 1) when the pointer
// is set, and clears the pointer. It has no this pointer. The class and function names are
// invented; the offset and the slot are the binary's.

class UnkType_11074fb0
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
    virtual ~UnkType_11074fb0();
};

// Unk_11074fb0
void Unk_11074fb0(UnkType_11074fb0** Object)
{
    if ( *Object != 0 )
    {
        delete *Object;
        *Object = 0;
    }
}

// File offset 0x775040, VA 0x11075040: it returns -1 when the count at 0xc is set; otherwise it has
// the source object's method at VA 0x1105ef80 copy four words into a local and passes the local to
// the fourth virtual method, returning -1 when that fails and otherwise storing the source at 0x24
// and incrementing the count (returning 0). The class, method and member names are invented; the
// offsets and the callee's address are the binary's.

struct UnkType_11075040_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
};

class UnkType_11075040_Source
{
public:
    void Unk_1105ef80(UnkType_11075040_Block* Block);
};

class UnkType_11075040
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual int VirtualSlot3(UnkType_11075040_Block* Block);

    int Unk_11075040(UnkType_11075040_Source* Source);

    int unk_4;
    int unk_8;
    int unk_c;
    unsigned char unk_10[0x24 - 0x10];
    UnkType_11075040_Source* unk_24;
};

// UnkType_11075040::Unk_11075040
int UnkType_11075040::Unk_11075040(UnkType_11075040_Source* Source)
{
    UnkType_11075040_Block Block;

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

// File offset 0x775160, VA 0x11075160: it returns 0xfffe0000 when the word at 0x8 is 2; otherwise
// it calls the ninth virtual method of the object at 0x24 and, when that is not negative, shifts it
// right by the word at 0x30 and passes it with the word at 0x1c to the stdcall function at VA
// 0x1104b1f0, returning the result. The class, method and member names are invented; the offsets
// and the callee's address are the binary's.

int __stdcall Unk_1104b1f0(int Value, int Divisor);

class UnkType_11075160_Object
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
    virtual int VirtualSlot8();
};

class UnkType_11075160
{
public:
    int Unk_11075160();

    int unk_0;
    int unk_4;
    int unk_8;
    unsigned char unk_c[0x1c - 0xc];
    int unk_1c;
    int unk_20;
    UnkType_11075160_Object* unk_24;
    unsigned char unk_28[0x30 - 0x28];
    int unk_30;
};

// UnkType_11075160::Unk_11075160
int UnkType_11075160::Unk_11075160()
{
    int Result;
    int Shifted;

    if ( unk_8 == 2 )
    {
        return 0xfffe0000;
    }
    Result = unk_24->VirtualSlot8();
    if ( Result >= 0 )
    {
        Shifted = Result >> unk_30;
        Result = Unk_1104b1f0(Shifted, unk_1c);
    }
    return Result;
}

// File offset 0x775210, VA 0x11075210: it allocates a 0x34-byte object through the allocator at VA
// 0x1105ee10 and constructs it (the base constructor at VA 0x1106f8b0, the vtable at VA 0x11177500,
// the words from 0x24 to 0x30 cleared and the function at VA 0x11074fb0 stored at 0x20), and stores
// the third argument at 0x4. It returns -1 when that fails or when the object's sixth virtual
// method rejects the second argument (deleting the object through its virtual destructor), and
// otherwise stores the object through the first argument and returns 0. The class and function
// names are invented; the offsets and the addresses are the binary's.

void Unk_11074fb0(void* Object);

class UnkType_11075210_Base
{
public:
    static void* operator new(unsigned int Size);

    UnkType_11075210_Base();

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
    virtual ~UnkType_11075210_Base();

    int unk_4;
    unsigned char unk_8[0x20 - 0x8];
    void (*unk_20)(void* Object);
};

class UnkType_11075210 : public UnkType_11075210_Base
{
public:
    UnkType_11075210()
    {
        unk_24 = 0;
        unk_30 = 0;
        unk_28 = 0;
        unk_2c = 0;
        unk_20 = Unk_11074fb0;
    }

    virtual int VirtualSlot5(int Value);
    virtual ~UnkType_11075210();

    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
};

// Unk_11075210
int Unk_11075210(UnkType_11075210** Object, int Value, int Extra)
{
    UnkType_11075210* Created;

    Created = new UnkType_11075210;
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
    *Object = Created;
    return 0;
}
