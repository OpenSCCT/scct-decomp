// worker_threads.cpp -- functions at file offsets 0x4be5c0 to 0x4bf2c0.

// File offset 0x4be5c0, VA 0x10dbe5c0: it makes the virtual call in slot 1, repeats the virtual
// call in slot 2 until the int at offset 8 is set, and then makes the virtual call in slot 3; the
// argument is unused. The class, method, member and parameter names are invented; the offset and
// the bytes are the binary's.

class UnkType_10dbe5c0
{
public:
    int unk_4;
    int unk_8;

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();

    void Unk_10dbe5c0(int Unused);
};

// UnkType_10dbe5c0::Unk_10dbe5c0
void UnkType_10dbe5c0::Unk_10dbe5c0(int Unused)
{
    VirtualSlot1();
    while ( unk_8 == 0 )
    {
        VirtualSlot2();
    }
    VirtualSlot3();
}

// Thiscall at VA 0x10dbeb50: passes the result of the method at VA 0x10dbfa10 to the method at VA
// 0x10dbeb10, both on the same object. All names are invented.

class UnkType_10dbeb50
{
public:
    int Unk_10dbfa10();
    void Unk_10dbeb10(int Value);
    void Unk_10dbeb50();
};

// UnkType_10dbeb50::Unk_10dbeb50
void UnkType_10dbeb50::Unk_10dbeb50()
{
    Unk_10dbeb10(Unk_10dbfa10());
}

// File offset 0x4bf2c0, VA 0x10dbf2c0: the constructor installs the vtable at 0x11142944, builds
// the member at offset 4 with the constructor at 0x10d8b2d0, clears the ints at offsets 0x10, 0x14
// and 0x18 and stores 2 at offset 8. The class and member names are invented; the offset and the
// bytes are the binary's.

class UnkType_10dbf2c0_Member
{
public:
    int unk_0;

    UnkType_10dbf2c0_Member();
};

class UnkType_10dbf2c0
{
public:
    UnkType_10dbf2c0_Member unk_4;
    int unk_8;
    int unk_c;
    int unk_10;
    int unk_14;
    int unk_18;

    UnkType_10dbf2c0();

    virtual void VirtualSlot0();
};

// UnkType_10dbf2c0::UnkType_10dbf2c0
UnkType_10dbf2c0::UnkType_10dbf2c0()
{
    unk_10 = 0;
    unk_14 = 0;
    unk_18 = 0;
    unk_8 = 2;
}
