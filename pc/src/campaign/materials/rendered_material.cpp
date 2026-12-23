// rendered_material.cpp -- functions at file offsets 0x6a1e0 to 0x6be00.

// File offset 0x6a1e0, VA 0x1096a1e0: it stores 1 through its second argument when bit 2 of the
// flag byte at offset 0x6c is set, and through its third argument when bit 1 is set. Its first and
// last three arguments are not used. It returns this object. The class, method and parameter names
// are invented; the offset and the bytes are the binary's.

class UnkType_1096a1e0
{
public:
    const UnkType_1096a1e0 *UnkSetOutputs(int First, int *Second, int *Third, int Fourth, int Fifth,
                                          int Sixth) const;

private:
    unsigned char unk_00[0x6c];     // not read by this function
    unsigned char unk_6c;           // flag byte, bits 1 and 2 tested
};

// UnkType_1096a1e0::UnkSetOutputs
const UnkType_1096a1e0 *UnkType_1096a1e0::UnkSetOutputs(int First, int *Second, int *Third,
                                                        int Fourth, int Fifth, int Sixth) const
{
    if ( ( unk_6c & 2 ) != 0 )
    {
        *Second = 1;
    }
    if ( ( unk_6c & 1 ) != 0 )
    {
        *Third = 1;
    }
    return this;
}

// Destructor at VA 0x1096a850 of a class whose vtable is at VA 0x110bf398: calls the method at VA
// 0x10cd7a30, then runs the destructor of the base class whose vtable is at VA 0x110bf2a8, each of
// which calls that method again, before the base destructor at VA 0x10cdc460. The class and method
// names are invented; the addresses are the binary's.

class UnkType_1096a850_Base
{
public:
    virtual ~UnkType_1096a850_Base();
    void Unk_10cd7a30();
};

class UnkType_110bf2a8 : public UnkType_1096a850_Base
{
public:
    virtual ~UnkType_110bf2a8()
    {
        Unk_10cd7a30();
    }
};

class UnkType_1096a850 : public UnkType_110bf2a8
{
public:
    virtual ~UnkType_1096a850();
};

// UnkType_1096a850::~UnkType_1096a850
UnkType_1096a850::~UnkType_1096a850()
{
    Unk_10cd7a30();
}

// Constructor at VA 0x1096bde0 of a class whose vtable is at VA 0x110bf470: runs the base
// constructor at VA 0x10cd7930, clears the value at 0x64 and sets the one at 0x68 to -1. The class
// and member names are invented; the offsets, the constants and the addresses are the binary's.

class UnkType_1096bde0_Base
{
public:
    UnkType_1096bde0_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x60];
};

class UnkType_1096bde0 : public UnkType_1096bde0_Base
{
public:
    UnkType_1096bde0();
    virtual void VirtualSlot0();

private:
    int unk_64;
    int unk_68;
};

// UnkType_1096bde0::UnkType_1096bde0
UnkType_1096bde0::UnkType_1096bde0()
: unk_64(0)
, unk_68(-1)
{
}

// Constructor at VA 0x1096be00 of a class whose vtable is at VA 0x110c06c0: runs the inline
// constructor of its base class, which runs the base constructor at VA 0x10cd7930, clears the value
// at 0x64 and sets the one at 0x68 to -1. The class and member names are invented; the offsets, the
// constants and the addresses are the binary's.

class UnkType_1096be00_Base
{
public:
    UnkType_1096be00_Base();
    virtual void VirtualSlot0();

private:
    unsigned char unk_04[0x60];
};

class UnkType_110bf470 : public UnkType_1096be00_Base
{
public:
    UnkType_110bf470()
    : unk_64(0)
    , unk_68(-1)
    {
    }

    virtual void VirtualSlot0();

private:
    int unk_64;
    int unk_68;
};

class UnkType_1096be00 : public UnkType_110bf470
{
public:
    UnkType_1096be00();
    virtual void VirtualSlot0();
};

// UnkType_1096be00::UnkType_1096be00
UnkType_1096be00::UnkType_1096be00()
{
}
