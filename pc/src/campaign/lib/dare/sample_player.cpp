// sample_player.cpp -- functions at file offsets 0x764550 to 0x764f90.

// File offset 0x764550, VA 0x11064550: a constructor: after the base constructor at VA 0x110679f0
// it installs the vtable at VA 0x11176468, sets the word at 0x4c to -1, clears the words at 0x4 and
// from 0x48 to 0x6c and the 0xdc-byte block at 0x78, then sets the byte at 0x80 to 0x40, the word
// at 0x9c to 1 and the word at 0x78 to 0x10000. The class names are invented; the offsets and the
// addresses are the binary's.

extern "C" void* __cdecl memset(void* Block, int Value, unsigned int Size);

class UnkType_11064550_Base
{
public:
    UnkType_11064550_Base();

    virtual void VirtualSlot0();

    int unk_4;
    unsigned char unk_8[0x48 - 0x8];
};

class UnkType_11064550 : public UnkType_11064550_Base
{
public:
    UnkType_11064550();

    virtual void VirtualSlot0();

    int unk_48;
    int unk_4c;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
    int unk_64;
    int unk_68;
    int unk_6c;
    unsigned char unk_70[0x78 - 0x70];
    int unk_78;
    int unk_7c;
    unsigned char unk_80;
    unsigned char unk_81[0x9c - 0x81];
    int unk_9c;
    unsigned char unk_a0[0x154 - 0xa0];
};

// UnkType_11064550::UnkType_11064550
UnkType_11064550::UnkType_11064550()
{
    unk_6c = 0;
    unk_48 = 0;
    unk_50 = 0;
    unk_54 = 0;
    unk_4c = -1;
    unk_5c = 0;
    unk_58 = 0;
    unk_60 = 0;
    unk_64 = 0;
    unk_68 = 0;
    unk_4 = 0;
    memset(&unk_78, 0, 0xdc);
    unk_80 = 0x40;
    unk_7c = 0;
    unk_9c = 1;
    unk_78 = 0x10000;
}

// File offset 0x764ae0, VA 0x11064ae0: it calls the third virtual method of the object at 0x50 and
// the method at VA 0x1105eef0 on the object at 0x48, each only when its pointer is set. The class,
// method and member names are invented; the offsets and the callee's address are the binary's.

class UnkType_11064ae0_First
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
};

class UnkType_11064ae0_Second
{
public:
    void Unk_1105eef0();
};

class UnkType_11064ae0
{
public:
    void Unk_11064ae0();

    unsigned char unk_0[0x48];
    UnkType_11064ae0_Second* unk_48;
    int unk_4c;
    UnkType_11064ae0_First* unk_50;
};

// UnkType_11064ae0::Unk_11064ae0
void UnkType_11064ae0::Unk_11064ae0()
{
    if ( unk_50 != 0 )
    {
        unk_50->VirtualSlot2();
    }
    if ( unk_48 != 0 )
    {
        unk_48->Unk_1105eef0();
    }
}

// File offset 0x764b00, VA 0x11064b00: it calls the fourth virtual method of the object at 0x50 and
// the method at VA 0x1105ef00 on the object at 0x48, each only when its pointer is set. The class,
// method and member names are invented; the offsets and the callee's address are the binary's.

class UnkType_11064b00_First
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
};

class UnkType_11064b00_Second
{
public:
    void Unk_1105ef00();
};

class UnkType_11064b00
{
public:
    void Unk_11064b00();

    unsigned char unk_0[0x48];
    UnkType_11064b00_Second* unk_48;
    int unk_4c;
    UnkType_11064b00_First* unk_50;
};

// UnkType_11064b00::Unk_11064b00
void UnkType_11064b00::Unk_11064b00()
{
    if ( unk_50 != 0 )
    {
        unk_50->VirtualSlot3();
    }
    if ( unk_48 != 0 )
    {
        unk_48->Unk_1105ef00();
    }
}

// File offset 0x764f90, VA 0x11064f90: it returns whether both the function at VA 0x1106f4e0 and
// then the function at VA 0x1106ee00 return non-zero. The function names are invented; the offset
// and the addresses are the binary's.

int Unk_1106f4e0();

int Unk_1106ee00();

// Unk_11064f90
int Unk_11064f90()
{
    int Result;

    Result = Unk_1106f4e0();
    if ( Result != 0 )
    {
        Result = Unk_1106ee00() != 0;
    }
    return Result;
}
