// component_group.cpp -- functions at file offsets 0x4c2780 to 0x4c3060.

// File offset 0x4c2780, VA 0x10dc2780: it reduces a flag word to one representative flag: 0x80 or
// 0x100 when set, 1 or 0x40 when the word is exactly that, 4 when no bit outside 0xc is set, 2 when
// none outside 0xf is, 0x10 when none outside 0x7c is, otherwise 0x100. It has no this pointer. The
// function and parameter names are invented; the bytes are the binary's.

// Unk_10dc2780
int Unk_10dc2780(int Flags)
{
    if ( Flags & 0x80 )
    {
        return 0x80;
    }
    if ( Flags & 0x100 )
    {
        return 0x100;
    }
    if ( Flags == 1 )
    {
        return 1;
    }
    if ( Flags == 0x40 )
    {
        return 0x40;
    }
    if ( ( Flags | 0xc ) == 0xc )
    {
        return 4;
    }
    if ( ( Flags | 0xf ) == 0xf )
    {
        return 2;
    }
    return ( Flags | 0x7c ) == 0x7c ? 0x10 : 0x100;
}

// File offset 0x4c2c00, VA 0x10dc2c00: it walks the circular list whose head node is at offset
// 0x1c, makes the virtual call in slot 16 on the object each node holds and returns the results
// combined with bitwise or. The class, structure and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10dc2c00_Item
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
    virtual int VirtualSlot16();
};

struct UnkType_10dc2c00_Node
{
    UnkType_10dc2c00_Node* unk_0;
    UnkType_10dc2c00_Node* unk_4;
    UnkType_10dc2c00_Item* unk_8;
};

class UnkType_10dc2c00
{
public:
    unsigned char unk_0[0x1c];
    UnkType_10dc2c00_Node* unk_1c;

    int Unk_10dc2c00();
};

// UnkType_10dc2c00::Unk_10dc2c00
int UnkType_10dc2c00::Unk_10dc2c00()
{
    int Result = 0;
    UnkType_10dc2c00_Node* Node;

    for ( Node = unk_1c->unk_0; Node != unk_1c; Node = Node->unk_0 )
    {
        Result |= Node->unk_8->VirtualSlot16();
    }
    return Result;
}

// File offset 0x4c2ca0, VA 0x10dc2ca0: it makes the virtual call in slot 17 and returns whether the
// method at 0x10dc2c30 then returns 4. The class and method names are invented; the offset and the
// bytes are the binary's.

class UnkType_10dc2ca0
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
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();

    int Unk_10dc2c30();
    int Unk_10dc2ca0();
};

// UnkType_10dc2ca0::Unk_10dc2ca0
int UnkType_10dc2ca0::Unk_10dc2ca0()
{
    VirtualSlot17();
    return Unk_10dc2c30() == 4;
}

// File offset 0x4c2cc0, VA 0x10dc2cc0: it makes the virtual call in slot 17 and returns whether the
// method at 0x10dc2c30 then returns 4; the same bytes as 0x4c2ca0. The class and method names are
// invented; the offset and the bytes are the binary's.

class UnkType_10dc2cc0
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
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();

    int Unk_10dc2c30();
    int Unk_10dc2cc0();
};

// UnkType_10dc2cc0::Unk_10dc2cc0
int UnkType_10dc2cc0::Unk_10dc2cc0()
{
    VirtualSlot17();
    return Unk_10dc2c30() == 4;
}

// File offset 0x4c2ce0, VA 0x10dc2ce0: it makes the virtual call in slot 17 and returns whether the
// method at 0x10dc2c30 then returns 0x40. The class and method names are invented; the offset and
// the bytes are the binary's.

class UnkType_10dc2ce0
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
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();

    int Unk_10dc2c30();
    int Unk_10dc2ce0();
};

// UnkType_10dc2ce0::Unk_10dc2ce0
int UnkType_10dc2ce0::Unk_10dc2ce0()
{
    VirtualSlot17();
    return Unk_10dc2c30() == 0x40;
}

// File offset 0x4c2d00, VA 0x10dc2d00: it makes the virtual call in slot 17 and returns whether the
// method at 0x10dc2c30 then returns 0x40; the same bytes as 0x4c2ce0. The class and method names
// are invented; the offset and the bytes are the binary's.

class UnkType_10dc2d00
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
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();

    int Unk_10dc2c30();
    int Unk_10dc2d00();
};

// UnkType_10dc2d00::Unk_10dc2d00
int UnkType_10dc2d00::Unk_10dc2d00()
{
    VirtualSlot17();
    return Unk_10dc2c30() == 0x40;
}

// File offset 0x4c2ff0, VA 0x10dc2ff0: While the count at offset 0x20 is non-zero it passes the
// object held by the first node of the list headed at offset 0x1c to the method at 0x10dc2f80; then
// it returns true. The class, structure, method and member names are invented; the offset and the
// bytes are the binary's.

struct UnkType_10dc2ff0_Node
{
    UnkType_10dc2ff0_Node* unk_0;
    UnkType_10dc2ff0_Node* unk_4;
    void* unk_8;
};

class UnkType_10dc2ff0
{
public:
    unsigned char unk_0[0x1c];
    UnkType_10dc2ff0_Node* unk_1c;
    int unk_20;

    void Unk_10dc2f80(void* Item);
    bool Unk_10dc2ff0();
};

// UnkType_10dc2ff0::Unk_10dc2ff0
bool UnkType_10dc2ff0::Unk_10dc2ff0()
{
    while ( unk_20 != 0 )
    {
        Unk_10dc2f80(unk_1c->unk_0->unk_8);
    }
    return true;
}

// File offset 0x4c3060, VA 0x10dc3060: the virtual destructor passes the object held by the first
// node of the list at offset 0x18 to the method at 0x10dc2f80 until the list is empty; the inline
// destructor of the list then calls its method at 0x10dc28b0 and frees its head node. The base
// destructor at 0x10dadea0 runs last. The class, function, method and member names are invented;
// the offset and the bytes are the binary's.

void* Unk_10d8b460(void* Block, int Kind);

void Unk_10d8b550(void* Block);

struct UnkType_10dc3060_Node
{
    UnkType_10dc3060_Node* unk_0;
    UnkType_10dc3060_Node* unk_4;
    void* unk_8;
};

class UnkType_10dc28b0
{
public:
    int unk_0;
    UnkType_10dc3060_Node* unk_4;
    int unk_8;

    ~UnkType_10dc28b0()
    {
        Unk_10dc28b0();
        Unk_10d8b550(Unk_10d8b460(unk_4, 7));
        unk_4 = 0;
    }

    void Unk_10dc28b0();
};

class UnkType_10dc3060_Base
{
public:
    unsigned char unk_4[0x14];

    virtual ~UnkType_10dc3060_Base();
};

class UnkType_10dc3060 : public UnkType_10dc3060_Base
{
public:
    UnkType_10dc28b0 unk_18;

    virtual ~UnkType_10dc3060();

    void Unk_10dc2f80(void* Item);
};

// UnkType_10dc3060::~UnkType_10dc3060
UnkType_10dc3060::~UnkType_10dc3060()
{
    while ( unk_18.unk_8 != 0 )
    {
        Unk_10dc2f80(unk_18.unk_4->unk_0->unk_8);
    }
}
