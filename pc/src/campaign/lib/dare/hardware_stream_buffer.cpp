// hardware_stream_buffer.cpp -- functions at file offsets 0x7653e0 to 0x765c90.

// File offset 0x7653e0, VA 0x110653e0: a constructor taking three values: it stores the second at
// 0x0, the first at 0x24 and the third at 0x4, and zeroes the words from 0x8 to 0x20. The class,
// constructor parameter and member names are invented; the offset and the bytes are the binary's.

class UnkType_110653e0
{
public:
    UnkType_110653e0(int First, int Second, int Third);

    int unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
};

// UnkType_110653e0::UnkType_110653e0
UnkType_110653e0::UnkType_110653e0(int First, int Second, int Third)
{
    unk_0 = Second;
    unk_4 = Third;
    unk_24 = First;
    unk_20 = 0;
    unk_8 = 0;
    unk_c = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0;
    unk_1c = 0;
}

// File offset 0x765c10, VA 0x11065c10: for each of the objects at 0x38 and 0x3c that is set it
// releases the interfaces at 0x18 and 0x14 that are set (the third method of a COM-style
// interface), deletes the object through its virtual destructor and clears the member. The class
// and member names are invented; the offsets and the addresses are the binary's.

class UnkType_11065c10_Interface
{
public:
    virtual long __stdcall VirtualSlot0();
    virtual unsigned long __stdcall VirtualSlot1();
    virtual unsigned long __stdcall VirtualSlot2();
};

class UnkType_11065c10_Object
{
public:
    virtual ~UnkType_11065c10_Object();

    unsigned char unk_4[0x14 - 0x4];
    UnkType_11065c10_Interface* unk_14;
    UnkType_11065c10_Interface* unk_18;
};

class UnkType_11065c10
{
public:
    void Unk_11065c10();

    unsigned char unk_0[0x38];
    UnkType_11065c10_Object* unk_38;
    UnkType_11065c10_Object* unk_3c;
};

// UnkType_11065c10::Unk_11065c10
void UnkType_11065c10::Unk_11065c10()
{
    UnkType_11065c10_Interface* Interface;

    if ( unk_38 != 0 )
    {
        Interface = unk_38->unk_18;
        if ( Interface != 0 )
        {
            Interface->VirtualSlot2();
        }
        Interface = unk_38->unk_14;
        if ( Interface != 0 )
        {
            Interface->VirtualSlot2();
        }
        delete unk_38;
        unk_38 = 0;
    }
    if ( unk_3c != 0 )
    {
        Interface = unk_3c->unk_18;
        if ( Interface != 0 )
        {
            Interface->VirtualSlot2();
        }
        Interface = unk_3c->unk_14;
        if ( Interface != 0 )
        {
            Interface->VirtualSlot2();
        }
        delete unk_3c;
        unk_3c = 0;
    }
}

// File offset 0x765c90, VA 0x11065c90: when the word at 0x54 is 7 it copies the words at 0x38 and
// 0x3c out through its two arguments, and otherwise stores zero through both. The class, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_11065c90
{
public:
    void Unk_11065c90(int* First, int* Second);

    unsigned char unk_0[0x38];
    int unk_38;
    int unk_3c;
    unsigned char unk_40[0x54 - 0x40];
    int unk_54;
};

// UnkType_11065c90::Unk_11065c90
void UnkType_11065c90::Unk_11065c90(int* First, int* Second)
{
    if ( unk_54 == 7 )
    {
        *First = unk_38;
        *Second = unk_3c;
    }
    else
    {
        *First = 0;
        *Second = 0;
    }
}
