// station_connection_manager.cpp -- functions at file offsets 0x4db940 to 0x4db9f0.

// File offset 0x4db940, VA 0x10ddb940: the constructor installs the vtable at 0x11146518, builds
// the member at offset 4, whose inline constructor stores the result of its method at 0x10ddb5a0 at
// its offset 4 and clears its offset 8, and clears the int at offset 0x14. The class, method and
// member names are invented; the offset and the bytes are the binary's.

class UnkType_10ddb5a0
{
public:
    int unk_0;
    int unk_4;
    int unk_8;

    UnkType_10ddb5a0()
    {
        unk_4 = Unk_10ddb5a0();
        unk_8 = 0;
    }

    int Unk_10ddb5a0();
};

class UnkType_10ddb940
{
public:
    UnkType_10ddb5a0 unk_4;
    int unk_10;
    int unk_14;

    UnkType_10ddb940();

    virtual void VirtualSlot0();
};

// UnkType_10ddb940::UnkType_10ddb940
UnkType_10ddb940::UnkType_10ddb940()
{
    unk_14 = 0;
}

// File offset 0x4db9d0, VA 0x10ddb9d0: the constructor runs the base constructor at 0x10ddac10 with
// Value, installs the vtable at 0x1114677c and sets the byte at offset 0x28. The class, member and
// parameter names are invented; the offset and the bytes are the binary's.

class UnkType_10ddb9d0_Base
{
public:
    unsigned char unk_4[0x24];

    UnkType_10ddb9d0_Base(int Value);

    virtual void VirtualSlot0();
};

class UnkType_10ddb9d0 : public UnkType_10ddb9d0_Base
{
public:
    bool unk_28;

    UnkType_10ddb9d0(int Value);

    virtual void VirtualSlot0();
};

// UnkType_10ddb9d0::UnkType_10ddb9d0
UnkType_10ddb9d0::UnkType_10ddb9d0(int Value)
    : UnkType_10ddb9d0_Base(Value)
{
    unk_28 = true;
}

// File offset 0x4db9f0, VA 0x10ddb9f0: the destructor calls the method at 0x10ddacc0 and then the
// base destructor at 0x10ddac90. The class names are invented; the offset and the bytes are the
// binary's.

class UnkType_10ddb9f0_Base
{
public:
    virtual ~UnkType_10ddb9f0_Base();
};

class UnkType_10ddb9f0 : public UnkType_10ddb9f0_Base
{
public:
    virtual ~UnkType_10ddb9f0();

    void Unk_10ddacc0();
};

// UnkType_10ddb9f0::~UnkType_10ddb9f0
UnkType_10ddb9f0::~UnkType_10ddb9f0()
{
    Unk_10ddacc0();
}
