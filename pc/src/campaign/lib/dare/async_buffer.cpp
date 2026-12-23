// async_buffer.cpp -- functions at file offsets 0x75f360 to 0x760a80.

// File offset 0x75f360, VA 0x1105f360: a constructor: it runs the base constructor at VA
// 0x11060a10, zeroes the words at 0x58, 0x5c, 0x54 and 0x60 and installs the vtable at VA
// 0x11175b2c. The class names are invented; the offsets and the addresses are the binary's.

class UnkType_1105f360_Base
{
public:
    UnkType_1105f360_Base();
    virtual ~UnkType_1105f360_Base();

    unsigned char unk_4[0x54 - 0x4];
};

class UnkType_1105f360 : public UnkType_1105f360_Base
{
public:
    UnkType_1105f360();
    virtual ~UnkType_1105f360();

    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
};

// UnkType_1105f360::UnkType_1105f360
UnkType_1105f360::UnkType_1105f360()
{
    unk_58 = 0;
    unk_5c = 0;
    unk_54 = 0;
    unk_60 = 0;
}

// File offset 0x75fb80, VA 0x1105fb80: when the pointer at 0x0 is set it passes it to the function
// at VA 0x109014a0 (which forwards it to slot 2 of the object at VA 0x111c88a0) and clears it; it
// then zeroes the words at 0x14, 0x4, 0x8 and 0xc. The class, method and member names are invented;
// the offsets and the callee's address are the binary's.

void Unk_109014a0(void* Pointer);

class UnkType_1105fb80
{
public:
    void Unk_1105fb80();

    void* unk_0;
    int unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
};

// UnkType_1105fb80::Unk_1105fb80
void UnkType_1105fb80::Unk_1105fb80()
{
    if ( unk_0 != 0 )
    {
        Unk_109014a0(unk_0);
        unk_0 = 0;
    }
    unk_14 = 0;
    unk_4 = 0;
    unk_8 = 0;
    unk_c = 0;
}

// File offset 0x75fca0, VA 0x1105fca0: when the count at 0x1c is below the word at 0x5c of the
// record at 0x8 it allocates a 0x18-byte object through the allocator at VA 0x10901480 and
// constructs it with the words at 0x14 and 0x8 and 1 through the constructor at VA 0x110607d0,
// storing it at 0x0; the state at 0x18 becomes 3 when that fails, and otherwise 2 followed by the
// method at VA 0x1105fc20. With no room the state becomes 4. The class, method and member names are
// invented; the offsets and the addresses are the binary's.

struct UnkType_1105fca0_Record
{
    unsigned char unk_0[0x5c];
    unsigned int unk_5c;
};

class UnkType_1105fca0_Child
{
public:
    static void* operator new(unsigned int Size);

    UnkType_1105fca0_Child(int First, UnkType_1105fca0_Record* Second, int Third);

    unsigned char unk_0[0x18];
};

class UnkType_1105fca0
{
public:
    void Unk_1105fc20();
    void Unk_1105fca0();

    UnkType_1105fca0_Child* unk_0;
    int unk_4;
    UnkType_1105fca0_Record* unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;
    unsigned int unk_1c;
};

// UnkType_1105fca0::Unk_1105fca0
void UnkType_1105fca0::Unk_1105fca0()
{
    if ( unk_1c < unk_8->unk_5c )
    {
        unk_0 = new UnkType_1105fca0_Child(unk_14, unk_8, 1);
        if ( unk_0 == 0 )
        {
            unk_18 = 3;
            return;
        }
        unk_18 = 2;
        Unk_1105fc20();
    }
    else
    {
        unk_18 = 4;
    }
}

// File offset 0x7607d0, VA 0x110607d0: a constructor: it clears the word at 0x0, stores its
// arguments at 0xc, 0x8 and 0x10, allocates a 0x60-byte object through the allocator at VA
// 0x10901480 and constructs it with the first two arguments through the constructor at VA
// 0x110658c0, storing it at 0x4, and stores 0 at 0x14 when that succeeded and 2 otherwise. The
// class names are invented; the offsets and the addresses are the binary's.

class UnkType_110607d0_Child
{
public:
    static void* operator new(unsigned int Size);

    UnkType_110607d0_Child(int First, int Second);

    unsigned char unk_0[0x60];
};

class UnkType_110607d0
{
public:
    UnkType_110607d0(int First, int Second, int Third);

    int unk_0;
    UnkType_110607d0_Child* unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
};

// UnkType_110607d0::UnkType_110607d0
UnkType_110607d0::UnkType_110607d0(int First, int Second, int Third)
{
    unk_0 = 0;
    unk_c = First;
    unk_8 = Second;
    unk_10 = Third;
    unk_4 = new UnkType_110607d0_Child(First, Second);
    unk_14 = unk_4 != 0 ? 0 : 2;
}

// File offset 0x7608b0, VA 0x110608b0: when the pointer at 0x4 is set it passes it to the function
// at VA 0x109014a0 (which forwards it to slot 2 of the object at VA 0x111c88a0) and clears it. The
// class, method and member names are invented; the offsets and the callee's address are the
// binary's.

class UnkType_110608b0
{
public:
    void Unk_110608b0();

    int unk_0;
    void* unk_4;
};

// UnkType_110608b0::Unk_110608b0
void UnkType_110608b0::Unk_110608b0()
{
    if ( unk_4 != 0 )
    {
        Unk_109014a0(unk_4);
        unk_4 = 0;
    }
}

// File offset 0x760a80, VA 0x11060a80: a destructor: it installs the vtable at VA 0x1117614c and,
// when the object at 0x4 is set, deletes it through its virtual destructor and clears the pointer.
// The class names are invented; the offsets and the vtable's address are the binary's.

class UnkType_11060a80_Object
{
public:
    virtual ~UnkType_11060a80_Object();
};

class UnkType_11060a80
{
public:
    virtual ~UnkType_11060a80();

    UnkType_11060a80_Object* unk_4;
};

// UnkType_11060a80::~UnkType_11060a80
UnkType_11060a80::~UnkType_11060a80()
{
    if ( unk_4 != 0 )
    {
        delete unk_4;
        unk_4 = 0;
    }
}
