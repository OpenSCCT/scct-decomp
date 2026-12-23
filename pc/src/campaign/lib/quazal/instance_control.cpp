// instance_control.cpp -- functions at file offsets 0x498f20 to 0x4bd300.

// Empty one-argument helper at VA 0x10d98f20.

void Unk_10d98f20(int Value)
{
}

// Unk_10d98f30 The function returns zero; matched callers use the result as an instance or
// selection index.

int Unk_10d98f30()
{
    return 0;
}

// Constructor at VA 0x10d98fa0 of a polymorphic class whose vtable is at VA 0x1113df84; passes its
// argument and 0 to the base constructor at VA 0x10d98b40. All names are invented.

class UnkType_10d98b40
{
public:
    UnkType_10d98b40(int Value, int Flags);
    virtual void VirtualSlot0();
};

class UnkType_10d98fa0 : public UnkType_10d98b40
{
public:
    UnkType_10d98fa0(int Value);
    virtual void VirtualSlot0();
};

// UnkType_10d98fa0::UnkType_10d98fa0
UnkType_10d98fa0::UnkType_10d98fa0(int Value) : UnkType_10d98b40(Value, 0)
{
}

// File offset 0x4bd300, VA 0x10dbd300: the constructor runs the base constructor at 0x10d98fa0 with
// 5, installs the vtable at 0x11142724, clears the ints at offsets 0x14 and 0x18 and sets the byte
// at offset 0x1c. The class and member names are invented; the offset and the bytes are the
// binary's.

class UnkType_10dbd300_Base
{
public:
    unsigned char unk_4[0x10];

    UnkType_10dbd300_Base(int Value);

    virtual void VirtualSlot0();
};

class UnkType_10dbd300 : public UnkType_10dbd300_Base
{
public:
    int unk_14;
    int unk_18;
    bool unk_1c;

    UnkType_10dbd300();

    virtual void VirtualSlot0();
};

// UnkType_10dbd300::UnkType_10dbd300
UnkType_10dbd300::UnkType_10dbd300()
    : UnkType_10dbd300_Base(5)
{
    unk_14 = 0;
    unk_18 = 0;
    unk_1c = true;
}
