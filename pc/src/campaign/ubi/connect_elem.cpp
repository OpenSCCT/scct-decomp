// connect_elem.cpp -- functions at file offsets 0x720140 to 0x7207e0.

// File offset 0x720140, VA 0x11020140: it calls the second virtual method of the embedded objects
// at 0x30, 0x40 and 0x24 and returns true. The class, method and member names are invented; the
// offsets are the binary's.

class UnkType_11020140_Member
{
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();

    int unk_4;
    int unk_8;
};

class UnkType_11020140
{
public:
    bool Unk_11020140();

    unsigned char unk_0[0x24];
    UnkType_11020140_Member unk_24;
    UnkType_11020140_Member unk_30;
    unsigned char unk_3c[0x40 - 0x3c];
    UnkType_11020140_Member unk_40;
};

// UnkType_11020140::Unk_11020140
bool UnkType_11020140::Unk_11020140()
{
    unk_30.VirtualSlot1();
    unk_40.VirtualSlot1();
    unk_24.VirtualSlot1();
    return true;
}

// File offset 0x7207e0, VA 0x110207e0: it writes 2 to the byte it is given and calls the method at
// VA 0x110206b0; when that returns zero it writes 8 instead and calls the method at VA 0x11020710.
// The class, method and parameter names are invented; the offset and the addresses are the
// binary's.

class UnkType_110207e0
{
public:
    int Unk_110206b0();
    void Unk_11020710();
    void Unk_110207e0(unsigned char* State);
};

// UnkType_110207e0::Unk_110207e0
void UnkType_110207e0::Unk_110207e0(unsigned char* State)
{
    *State = 2;
    if ( Unk_110206b0() == 0 )
    {
        *State = 8;
        Unk_11020710();
    }
}
