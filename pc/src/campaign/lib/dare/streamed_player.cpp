// streamed_player.cpp -- functions at file offsets 0x762f70 to 0x7634d0.

// File offset 0x762f70, VA 0x11062f70: when the record is set, has an object at 0x74 and its word
// at 0x88 is clear, it passes the address of the record's member at 0x5c and 0 to that object's
// seventeenth virtual method and sets the word at 0x88 to 1. The type and function names are
// invented; the offsets are the binary's.

class UnkType_11062f70_Object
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
    virtual void VirtualSlot16(void* Data, int Flags);
};

struct UnkType_11062f70
{
    unsigned char unk_0[0x5c];
    int unk_5c;
    unsigned char unk_60[0x74 - 0x60];
    UnkType_11062f70_Object* unk_74;
    unsigned char unk_78[0x88 - 0x78];
    int unk_88;
};

// Unk_11062f70
void __stdcall Unk_11062f70(UnkType_11062f70* Record)
{
    if ( Record != 0 && Record->unk_74 != 0 && Record->unk_88 == 0 )
    {
        Record->unk_74->VirtualSlot16(&Record->unk_5c, 0);
        Record->unk_88 = 1;
    }
}

// File offset 0x763030, VA 0x11063030: it copies into the block it is given the 0x18-byte block
// that the static method at VA 0x110570f0 of the object returned by the function at VA 0x11056900
// finds for the record. When the record's kind at 0x4 is 1 it then stores the differences of the
// words at 0x48 and 0x24 and at 0x4c and 0x28 at 0x10 and 0x14, and adds the word at 0x24 to the
// word at 0x8 when the record's word at 0x38 is set, to the word at 0x4 otherwise. The type and
// function names are invented; the offsets and the addresses are the binary's.

struct UnkType_11063030_Block
{
    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
};

struct UnkType_11063030_Record
{
    int unk_0;
    int unk_4;
    unsigned char unk_8[0x24 - 0x8];
    int unk_24;
    int unk_28;
    unsigned char unk_2c[0x38 - 0x2c];
    int unk_38;
    unsigned char unk_3c[0x48 - 0x3c];
    int unk_48;
    int unk_4c;
};

class UnkType_11063030_Source
{
public:
    static UnkType_11063030_Block* Unk_110570f0(UnkType_11063030_Record* Record);
};

UnkType_11063030_Source* Unk_11056900();

// Unk_11063030
void Unk_11063030(UnkType_11063030_Block* Block, UnkType_11063030_Record* Record)
{
    *Block = *Unk_11056900()->Unk_110570f0(Record);
    if ( Record->unk_4 == 1 )
    {
        Block->unk_10 = Record->unk_48 - Record->unk_24;
        Block->unk_14 = Record->unk_4c - Record->unk_28;
        if ( Record->unk_38 != 0 )
        {
            Block->unk_8 += Record->unk_24;
        }
        else
        {
            Block->unk_4 += Record->unk_24;
        }
    }
}

// File offset 0x763130, VA 0x11063130: a constructor: after the base constructor at VA 0x110679f0
// it installs the vtable at VA 0x11176380, sets the word at 0x7c to -1, clears the words at 0x4 and
// from 0x74 to 0x88 and the 0xdc-byte block at 0x8c, then sets the byte at 0x94 to 0x40, the word
// at 0xb0 to 1 and the word at 0x8c to 0x10000. The class names are invented; the offsets and the
// addresses are the binary's.

extern "C" void* __cdecl memset(void* Block, int Value, unsigned int Size);

class UnkType_11063130_Base
{
public:
    UnkType_11063130_Base();

    virtual void VirtualSlot0();

    int unk_4;
    unsigned char unk_8[0x74 - 0x8];
};

class UnkType_11063130 : public UnkType_11063130_Base
{
public:
    UnkType_11063130();

    virtual void VirtualSlot0();

    int unk_74;
    int unk_78;
    int unk_7c;
    int unk_80;
    int unk_84;
    int unk_88;
    int unk_8c;
    int unk_90;
    unsigned char unk_94;
    unsigned char unk_95[0xb0 - 0x95];
    int unk_b0;
    unsigned char unk_b4[0x168 - 0xb4];
};

// UnkType_11063130::UnkType_11063130
UnkType_11063130::UnkType_11063130()
{
    unk_80 = 0;
    unk_84 = 0;
    unk_7c = -1;
    unk_78 = 0;
    unk_88 = 0;
    unk_74 = 0;
    unk_4 = 0;
    memset(&unk_8c, 0, 0xdc);
    unk_94 = 0x40;
    unk_90 = 0;
    unk_b0 = 1;
    unk_8c = 0x10000;
}

// File offset 0x763360, VA 0x11063360: it calls the fourth virtual method of the object at 0x74 and
// the method at VA 0x1105ef00 on the object at 0x78, each only when its pointer is set. The class,
// method and member names are invented; the offsets and the callee's address are the binary's.

class UnkType_11063360_First
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
};

class UnkType_11063360_Second
{
public:
    void Unk_1105ef00();
};

class UnkType_11063360
{
public:
    void Unk_11063360();

    unsigned char unk_0[0x74];
    UnkType_11063360_First* unk_74;
    UnkType_11063360_Second* unk_78;
};

// UnkType_11063360::Unk_11063360
void UnkType_11063360::Unk_11063360()
{
    if ( unk_74 != 0 )
    {
        unk_74->VirtualSlot3();
    }
    if ( unk_78 != 0 )
    {
        unk_78->Unk_1105ef00();
    }
}

// File offset 0x7634d0, VA 0x110634d0: it destroys the object its argument points to: the members
// at 0x74 and 0x78 that are set are released through the functions at VA 0x11062f30 and VA
// 0x11068e40 and cleared, the object is deleted (its destructor installs the vtable at VA
// 0x11176380, its operator delete is the function at VA 0x11067a10) and the pointer is cleared. The
// class and function names are invented; the offsets and the addresses are the binary's.

void Unk_11062f30(void** Member);

void Unk_11068e40(void** Member);

class UnkType_110634d0
{
public:
    static void operator delete(void* Object);

    ~UnkType_110634d0()
    {
    }

    virtual void VirtualSlot0();

    unsigned char unk_4[0x74 - 0x4];
    void* unk_74;
    void* unk_78;
};

// Unk_110634d0
void Unk_110634d0(UnkType_110634d0** Object)
{
    UnkType_110634d0* Current;

    Current = *Object;
    if ( Current != 0 )
    {
        if ( Current->unk_74 != 0 )
        {
            Unk_11062f30(&Current->unk_74);
            Current->unk_74 = 0;
        }
        if ( Current->unk_78 != 0 )
        {
            Unk_11068e40(&Current->unk_78);
            Current->unk_78 = 0;
        }
        delete *Object;
        *Object = 0;
    }
}
